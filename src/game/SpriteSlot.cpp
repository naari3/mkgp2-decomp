/* Sprite slots (types/SpriteSlot.h), 0x800D6568..0x800D748C: an item or
 * effect model with its animation, scale and draw flags. */
#include "game/types/size_t.h"
#include "game/GameIds.h"
#include "game/MathLib.h"
#include "game/types/clNormal3D.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemModelTables.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/ItemObjectPool.h"
#include "game/types/MtxTypes.h"
#include "sysdolphin/baselib/debug.h"
#include "game/clNormal3D.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/types/mtx_fns.h"
#include "game/JObjInline.h"
#include "game/KartItem.h"
#include "game/types/teSingleton.h"
#include "game/clDrawManager.h"
#include "game/types/operator_new.h"
#include "game/MtxTranslationInline.h"

/* The animation row the slot plays. */
inline SpriteAnimEntry *SpriteSlot::GetAnim() {
    return &g_itemDescriptorTable[modelIndex].anims[anim];
}

/* The slot's frame, counted from the start of the model's animation. */
inline float SpriteSlot::GetFrame() {
    SpriteAnimEntry *e = GetAnim();
    return e->start + frame;
}

/* Initialize the sprite slot with model modelIndex (g_itemDescriptorTable)
 * and start its first animation. */
void SpriteSlot::Init(unsigned char modelIndex) {
    this->flags = 0;
    this->mode = 1;
    this->modelIndex = modelIndex;
    this->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    ClearAnimSpeed();
    this->speed = 1.0f;
    this->animated = 1;
    this->alpha = 1.0f;
    Vec3_Set((Vec *)&this->r, 1.0f, 1.0f, 1.0f);
    SetAnim(0, 0.0f);
}

/* Init, with every joint of the model a billboard (JOBJ_RBILLBOARD):
 * fireball_mario.dat, it_g_00_shield.dat, smoke_poly.dat and a few more. */
void SpriteSlot::InitBillboard(unsigned char modelIndex) {
    this->flags = 0;
    this->mode = 0;
    this->modelIndex = modelIndex;
    this->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    this->object->SetJObjFlagsAll(JOBJ_RBILLBOARD);
    ClearAnimSpeed();
    this->speed = 1.0f;
    this->animated = 1;
    this->alpha = 1.0f;
    Vec3_Set((Vec *)&this->r, 1.0f, 1.0f, 1.0f);
    SetAnim(0, 0.0f);
}

/* Advance the frame through the animation row and show it. ASSUMED as a
 * function of its own: TickAnim tests the object twice. */
void SpriteSlot::AdvanceFrame() {
    SpriteAnimEntry *e;
    float len;

    if (this->object == 0) {
        return;
    }
    e = GetAnim();
    switch (this->state) {
    case SPRITE_ANIM_PLAYING:
        this->frame += this->speed;
        len = e->end - e->start;
        if (this->frame < 0.0f) {
            if (e->once == 0) {
                this->frame += len;
            } else {
                this->frame = 0.0f;
            }
        }
        if (len <= this->frame) {
            this->frame = len;
            if (e->once == 0) {
                this->state = SPRITE_ANIM_WRAP;
            } else {
                this->state = SPRITE_ANIM_DONE;
            }
        }
        break;
    case SPRITE_ANIM_WRAP:
        SetAnim(this->anim, 0.0f);
        break;
    }
    if (this->animated) {
        this->object->StartAnim(e->start + this->frame, 0.0f, e->start + this->frame);
        this->object->Exec();
    }
}

void SpriteSlot::TickAnim() {
    if (this->object == 0) {
        return;
    }
    AdvanceFrame();
    if (this->animated) {
        this->object->DriveAnimMatrix();
    }
}

void SpriteSlot_Render(void *object) {
    ((struct clNormal3D *)object)->RenderJObjTree(7);
}

/* Apply a visible sprite slot's colour and UV offset, then queue its
 * object for sorted drawing. Flag bits: 1 = no depth bias, 2 = hidden. */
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

/* Destroy a sprite slot's object. */
void SpriteSlot::Destroy() {
    if (this->object != 0) {
        delete this->object;
        this->object = 0;
    }
}

/* ASSUMED: the counterpart of SetRotationQuat; only its inline copies are
 * in the image. */
void SpriteSlot::SetPosition(float x, float y, float z) {
    if (this->object != 0) {
        this->object->SetJObjPositionXYZ(x, y, z);
    }
}

void SpriteSlot::SetPositionFromVec(Vec v) {
    SetPosition(v.x, v.y, v.z);
}

void SpriteSlot::SetRotationQuat(float x, float y, float z) {
    if (this->object != 0) {
        this->object->SetRotationQuat(x, y, z);
    }
}

void SpriteSlot::SetRotationQuatFromVec(Vec v)
{
    SetRotationQuat(v.x, v.y, v.z);
}

void SpriteSlot::SetScaleXYZ(float x, float y, float z)
{
    if (this->object != 0) {
        this->object->SetJObjScaleXYZ(x, y, z);
    }
}

void SpriteSlot::SetScaleUniform(float scale) {
    SetScaleXYZ(scale, scale, scale);
}

void SpriteSlot::SetTransform(Vec position, Vec rotation, float scale) {
    SetPositionFromVec(position);
    SetRotationQuatFromVec(rotation);
    SetScaleUniform(scale);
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

/* Scale a named joint of the slot's object. */
void SpriteSlot::SetJointScaleByName(const char *name, float x, float y, float z) {
    HSD_JObj *jobj;

    if (this != 0) {
        jobj = this->object->ResolveJointByName(name);
        if (jobj != 0) {
            this->object->SetJointScale(jobj, x, y, z);
        }
    }
}

void SpriteSlot::SetTranslateDxDy(float dx, float dy) {
    if (this == 0) {
        return;
    }
    this->translate_dx = dx;
    this->translate_dy = dy;
}

/* Pose the model from this->matrix (enabled) or from its own transform again,
 * then show the current animation frame once more (unlike
 * VfxSlot::SetMatrixSourceEnabled). */
void SpriteSlot::SetMatrixSourceEnabled(signed char enabled) {
    if (enabled) {
        this->object->BindMatrixSource(this->matrix, 0);
    } else {
        this->object->ClearAnimBinding();
    }
    SetAnim(this->anim, this->frame);
}

/* SpriteSlot::BuildJoint12EulerTransform (0x800D68D4): build the world matrix
 * of an attachment from driver hand joint (KARTJOINT_HAND): rotate by an Euler triple (Y, Z, X),
 * translate by an offset scaled by 1/KartDriver::GetItemSizeFactor, compose with the
 * joint matrix, then apply a uniform scale. */
void SpriteSlot::BuildJoint12EulerTransform(KartDriver *driver, Vec offset, Vec euler, float scale)
{
    float joint[4][4];
    float m[4][4];
    Vec t;

    scale /= driver->GetItemSizeFactor();
    driver->GetJointMatrixTransposed(KARTJOINT_HAND, joint);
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

/* The world position of the holder's joint `name`; 0 when it has none. */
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
    Mtx_GetTranslation(out, mtx);
    return 1;
}

/* The joint's matrix as a 4x4 (left alone when it has none). */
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

/*
 * JointByName matrix getters
 *
 * JointByName_GetMatrix              @ 0x800D6670 (size 0xB8)
 * JointByName_GetMatrix4x4Transposed @ 0x800D6728 (size 0xB8)
 * JointByName_GetWorldPosition       @ 0x800D67E0 (size 0xF4)
 *
 * Each function resolves an HSD_JObj joint by name from the holder's
 * model (+0x4), lazily refreshes the joint matrix when the dirty flag
 * is set (inlined HSD_JObjGetMtx pattern, assert lines 0x47C / 0x25D
 * shared with the sysdolphin jobj.h helpers), then reads the joint's
 * 3x4 world matrix at +0x44.
 */
void JointByName_GetMatrix(Mtx dst, SpriteSlot *holder, const char *name) {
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

/* SpriteSlot::SetAnim (0x800D657C): select an animation of
 * a sprite slot, clamp the requested frame to the animation's end, and push
 * the resulting frame to the model. */
void SpriteSlot::SetAnim(signed char anim, float frame) {
    float t;

    if (this->object == 0) {
        return;
    }
    this->anim = anim;
    t = frame + g_itemDescriptorTable[this->modelIndex].anims[this->anim].start;
    if (g_itemDescriptorTable[this->modelIndex].anims[this->anim].end < t) {
        t = g_itemDescriptorTable[this->modelIndex].anims[this->anim].end;
    }
    this->state = SPRITE_ANIM_PLAYING;
    this->frame = t - g_itemDescriptorTable[this->modelIndex].anims[this->anim].start;
    this->object->SetAnimLoop(GetFrame(), 0, 1.0f, 0.0f, 0.0f);
    ClearAnimSpeed();
}

/* Frames the animation advances per tick (1 after Init; negative plays it
 * backwards). */
void SpriteSlot::SetSpeed(float speed) {
    if (this->object == 0) {
        return;
    }
    this->speed = speed;
}

/* ASSUMED: every caller has it inline, so the linker dropped the function
 * itself. It is the last one of the file, and its 0.0f comes first in
 * .sdata2. */
void SpriteSlot::ClearAnimSpeed() {
    this->object->SetAnimSpeed(0.0f);
}
