/* Sprite slots (types/SpriteSlot.h), 0x800D6568..0x800D748C: an item or
 * effect model with its animation, scale and draw flags. */
#include "game/types/size_t.h"
#include "game/MathLib.h"
#include "game/types/clNormal3D.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/SpriteSlotAnim.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/ItemModelTables.h"
#include "game/Item.h"
#include "game/ItemObjectPool.h"

void SpriteSlot::SetScale(float scale) {
    if (this->object == 0) {
        return;
    }
    this->speed = scale;
}

/* SpriteSlot::SetAnimFrameAndApplyScale (0x800D657C): select an animation of
 * a sprite slot, clamp the requested frame to the animation's end, and push
 * the resulting frame to the model. The same body is inlined into
 * SpriteSlot::TickAnim (further down). */

void SpriteSlot::SetAnimFrameAndApplyScale(signed char anim, float frame) {
    SpriteSlot_SetAnimFrame(this, anim, frame);
}

/* ---- JointByName ---- */
/*
 * JointByName matrix getters (GitHub claim issue #13)
 *
 * JointByName_GetLocalMatrix4x3      @ 0x800D6670 (size 0xB8)
 * JointByName_GetMatrix4x4Transposed @ 0x800D6728 (size 0xB8)
 * JointByName_GetWorldPosition       @ 0x800D67E0 (size 0xF4)
 *
 * Three adjacent single-fn reversed-extab groups merged into one TU
 * (extab 0x8000B204..0x8000B21C, extabindex 0x80023894..0x800238B8,
 * .text 0x800D6670..0x800D68D4). Built with CW 1.3.2 +
 * `#pragma exceptions on` so all three extab/extabindex pairs are
 * auto-emitted in fn definition order.
 *
 * Each function resolves an HSD_JObj joint by name from the holder's
 * model (+0x4), lazily refreshes the joint matrix when the dirty flag
 * is set (inlined HSD_JObjGetMtx pattern, assert lines 0x47C / 0x25D
 * shared with the sysdolphin jobj.h helpers), then reads the joint's
 * 3x4 world matrix at +0x44.
 */

#include "game/types/MtxTypes.h"

#include "sysdolphin/baselib/debug.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"

#include "game/JObjInline.h"

void JointByName_GetLocalMatrix4x3(Mtx dst, SpriteSlot *holder, const char *name) {
    HSD_JObj *jobj;
    float(*mtx)[4];

    if (holder != 0) {
        jobj = holder->object->ResolveJointByName(name);
        if (jobj != 0) {
            mtx = HSD_JObjGetMtxPtr(jobj);
            if (mtx != 0) {
                PSMTXCopy(mtx, dst);
            }
        }
    }
}

void JointByName_GetMatrix4x4Transposed(float dst[4][4], SpriteSlot *holder, const char *name) {
    HSD_JObj *jobj;
    float(*mtx)[4];

    if (holder != 0) {
        jobj = holder->object->ResolveJointByName(name);
        if (jobj != 0) {
            mtx = HSD_JObjGetMtxPtr(jobj);
            if (mtx != 0) {
                Mtx_TransposeToMtx44(dst, mtx);
            }
        }
    }
}

int JointByName_GetWorldPosition(Vec *out, SpriteSlot *holder, const char *name) {
    HSD_JObj *jobj;
    struct clNormal3D *model;
    float(*mtx)[4];

    if (holder == 0) {
        return 0;
    }
    model = holder->object;
    if (model == 0) {
        return 0;
    }
    jobj = model->ResolveJointByName(name);
    if (jobj == 0) {
        return 0;
    }
    mtx = HSD_JObjGetMtxPtr(jobj);
    if (mtx == 0) {
        return 0;
    }
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
    return 1;
}

/* SpriteSlot::BuildJoint12EulerTransform (0x800D68D4): build the world matrix
 * of an attachment from driver joint 12: rotate by an Euler triple (Y, Z, X),
 * translate by an offset scaled by 1/KartDriver::GetConst1p5, compose with the
 * joint matrix, then apply a uniform scale. */

struct KartDriver;
#include "game/KartItem.h"
#include "game/types/teSingleton.h"
class clDrawManager;

void SpriteSlot::BuildJoint12EulerTransform(struct KartDriver *driver, Vec offset, Vec euler, float scale)
{
    float joint[4][4];
    float m[4][4];
    Vec t;

    scale = scale / driver->GetConst1p5();
    driver->GetJointMatrixTransposed(12, joint);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(euler.y, m, m);
    Matrix4_PreMultiplyRotZ(euler.z, m, m);
    Matrix4_PreMultiplyRotX(euler.x, m, m);
    Vec3_Scale(scale, &t, &offset);
    Mtx44_Translate(m, m, t);
    Matrix4_Multiply(joint, m, joint);
    Mtx_TransposeFromMtx44(this->matrix, joint);
    PSMTXScale(m, scale, scale, scale);
    PSMTXConcat(this->matrix, m, this->matrix);
}

/* Reseed through the same animation setter used by SpriteSlot::TickAnim. */

void SpriteSlot::SetMatrixSourceEnabled_WithReseed(signed char enabled) {
    if (enabled) {
        this->object->BindMatrixSource(this->matrix, 0);
    } else {
        this->object->ClearAnimBinding();
    }
    SpriteSlot_SetAnimFrame(this, this->anim, this->frame);
}

void SpriteSlot::SetTranslateDxDy(float dx, float dy) {
    if (this == 0) {
        return;
    }
    this->translate_dx = dx;
    this->translate_dy = dy;
}

/* Scale a named joint of the slot's object. */

void SpriteSlot::SetJointScaleByName(const char *name, float x, float y, float z) {
    HSD_JObj *jobj;

    if (this != 0) {
        jobj = this->object->ResolveJointByName(name);
        if (jobj != 0) {
            JObj_SetScale(this->object, jobj, x, y, z);
        }
    }
}

/* Show or hide a named joint of the slot's object. */

void SpriteSlot::SetJointVisibilityByName(const char *name, int flag, signed char hide) {
    HSD_JObj *jobj;

    if (this != 0) {
        jobj = this->object->ResolveJointByName(name);
        if (jobj != 0) {
            if (hide) {
                this->object->HideJObj(jobj, flag);
            } else {
                this->object->ShowJObj(jobj, flag);
            }
        }
    }
}

/* Sprite-slot vector setters pass their vectors by value. */

static inline void position_xyz__SpriteSlot_SetTransform(struct clNormal3D *joint, float x, float y,
                                                         float z) {
    if (joint) {
        joint->SetJObjPositionXYZ(x, y, z);
    }
}

static inline void set_position__SpriteSlot_SetTransform(SpriteSlot *slot, Vec v) {
    position_xyz__SpriteSlot_SetTransform(slot->object, v.x, v.y, v.z);
}

static inline void rotation_xyz__SpriteSlot_SetTransform(struct clNormal3D *joint, float x, float y,
                                                         float z) {
    if (joint) {
        joint->SetRotationQuat(x, y, z);
    }
}

static inline void set_rotation__SpriteSlot_SetTransform(SpriteSlot *slot, Vec v) {
    rotation_xyz__SpriteSlot_SetTransform(slot->object, v.x, v.y, v.z);
}

void SpriteSlot::SetTransform(Vec position, Vec rotation, float scale) {
    set_position__SpriteSlot_SetTransform(this, position);
    set_rotation__SpriteSlot_SetTransform(this, rotation);
    if (this->object) {
        this->object->SetJObjScaleXYZ(scale, scale, scale);
    }
}

void SpriteSlot::SetScaleUniform(float scale) {
    if (this->object != 0) {
        this->object->SetJObjScaleXYZ(scale, scale, scale);
    }
}

void SpriteSlot::SetScaleXYZ(float x, float y, float z)
{
    if (this->object != 0) {
        this->object->SetJObjScaleXYZ(x, y, z);
    }
}

static inline void ApplyRotationQuat(struct clNormal3D *object, float x, float y, float z) {
    if (object != 0) {
        object->SetRotationQuat(x, y, z);
    }
}

void SpriteSlot::SetRotationQuatFromVec(Vec v)
{
    ApplyRotationQuat(this->object, v.x, v.y, v.z);
}

void SpriteSlot::SetRotationQuat(float x, float y, float z) {
    ApplyRotationQuat(this->object, x, y, z);
}

static inline void ApplyPosition(struct clNormal3D *object, float x, float y, float z) {
    if (object != 0) {
        object->SetJObjPositionXYZ(x, y, z);
    }
}

void SpriteSlot::SetPositionFromVec(Vec v) {
    ApplyPosition(this->object, v.x, v.y, v.z);
}

/* Destroy a sprite slot's object. */

void SpriteSlot::Destroy() {
    if (this->object != 0) {
        delete this->object;
        this->object = 0;
    }
}

/* Apply a visible sprite slot's colour and UV offset, then queue its
 * object for sorted drawing. Flag bits: 1 = no depth bias, 2 = hidden. */

extern void SpriteSlot_Render(void *object);
#include "game/clDrawManager.h"

void SpriteSlot::RegisterDraw() {
    Vec pos;
    struct clNormal3D *object;

    if (this->object == 0 || !this->animated || (this->flags & 2)) {
        return;
    }
    if (this->alpha <= 0.0f) {
        return;
    }
    this->object->SetColorRGBA(0, this->r, this->g, this->b, this->alpha);
    this->object->TranslateAndMul(this->translate_dx, this->translate_dy, 0);
    object = this->object;
    object->GetJObjPositionVec(&pos);
    if (!(this->flags & 1)) {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange(SpriteSlot_Render, object, pos.x, pos.y, pos.z, 0.0f);
    } else {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias(SpriteSlot_Render, object, pos.x, pos.y, pos.z, 0.0f);
    }
}

struct clNormal3D;

void SpriteSlot_Render(void *object) {
    ((struct clNormal3D *)object)->RenderJObjTree(7);
}

/* Advance a sprite slot through its model animation and apply the frame. */

static inline void SpriteSlot_UpdateAnim__SpriteSlot_TickAnim(SpriteSlot *slot) {
    SpriteAnimEntry *e;
    float len;

    if (slot->object == 0) {
        return;
    }
    e = SpriteSlot_GetAnim(slot);
    switch (slot->state) {
    case SPRITE_ANIM_PLAYING:
        slot->frame += slot->speed;
        len = e->end - e->start;
        if (slot->frame < 0.0f) {
            if (e->loop == 0) {
                slot->frame += len;
            } else {
                slot->frame = 0.0f;
            }
        }
        if (len <= slot->frame) {
            slot->frame = len;
            if (e->loop == 0) {
                slot->state = SPRITE_ANIM_WRAP;
            } else {
                slot->state = SPRITE_ANIM_DONE;
            }
        }
        break;
    case SPRITE_ANIM_WRAP:
        SpriteSlot_SetAnimFrame(slot, slot->anim, 0.0f);
        break;
    }
    if (slot->animated) {
        slot->object->StartAnim(e->start + slot->frame, 0.0f, e->start + slot->frame);
        slot->object->Exec();
    }
}

void SpriteSlot::TickAnim() {
    if (this->object == 0) {
        return;
    }
    SpriteSlot_UpdateAnim__SpriteSlot_TickAnim(this);
    if (this->animated) {
        this->object->DriveAnimMatrix();
    }
}

/* Initialize the sprite slot and start the first model animation. */

#include "game/types/operator_new.h"

extern "C" {

static inline float SpriteSlot_GetRowFrame(SpriteSlot *slot) {
    const SpriteAnimEntry *anim = &g_itemDescriptorTable[slot->cls].anims[slot->anim];
    return anim->start + slot->frame;
}

/* Selects an animation row and a frame offset inside it. Both initialisers
 * inline this with offset 0.0f; the addition survives, which a literal written
 * in place would not. */
static inline void SpriteSlot_SelectRow(SpriteSlot *self, int row, float offset) {
    float frame;
    self->anim = row;
    frame = offset + g_itemDescriptorTable[self->cls].anims[self->anim].start;
    if (g_itemDescriptorTable[self->cls].anims[self->anim].end < frame) {
        frame = g_itemDescriptorTable[self->cls].anims[self->anim].end;
    }
    self->state = SPRITE_ANIM_PLAYING;
    self->frame = frame - g_itemDescriptorTable[self->cls].anims[self->anim].start;
}

void SpriteSlot::InitLoop(unsigned char modelIndex) {
    this->flags = 0;
    this->mode = 0;
    this->cls = modelIndex;
    this->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    this->object->SetJObjFlagsAll(0x800);
    this->object->SetAnimSpeed(0.0f);
    this->speed = 1.0f;
    this->animated = 1;
    this->alpha = 1.0f;
    Vec3_Set((Vec *)&this->r, 1.0f, 1.0f, 1.0f);
    if (this->object != 0) {
        SpriteSlot_SelectRow(this, 0, 0.0f);
        float scaleFrame = SpriteSlot_GetRowFrame(this);
        this->object->SetAnimLoop(scaleFrame, 0, 1.0f, 0.0f, 0.0f);
        this->object->SetAnimSpeed(0.0f);
    }
}
}

/* Initialize the sprite slot and start the first model animation. */


extern "C" {

void SpriteSlot::InitNonLoop(unsigned char modelIndex) {
    this->flags = 0;
    this->mode = 1;
    this->cls = modelIndex;
    this->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    this->object->SetAnimSpeed(0.0f);
    this->speed = 1.0f;
    this->animated = 1;
    this->alpha = 1.0f;
    Vec3_Set((Vec *)&this->r, 1.0f, 1.0f, 1.0f);
    if (this->object != 0) {
        SpriteSlot_SelectRow(this, 0, 0.0f);
        float scaleFrame = SpriteSlot_GetRowFrame(this);
        this->object->SetAnimLoop(scaleFrame, 0, 1.0f, 0.0f, 0.0f);
        this->object->SetAnimSpeed(0.0f);
    }
}
}

