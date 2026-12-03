/* Classes: declared as C++. */
#pragma cplusplus on
#include "game/types/size_t.h"
#include "game/types/clNormal3D.h"
#pragma cplusplus reset
#include "game/types/SpriteSlot.h"
#include "game/SpriteSlotAnim.h"
#include "game/types/HSD_JObj.h"
#include "game/types/Vec.h"
#include "game/types/Vec3.h"
#include "game/types/c_region.h"
#include "game/types/size_t.h"
#include "game/ItemModelTables.h"

/* ---- SpriteSlot_SetScale.c ---- */

void SpriteSlot_SetScale(SpriteSlot *slot, float scale)
{
    if (slot->object == 0) {
        return;
    }
    slot->speed = scale;
}

/* ---- SpriteSlot_SetAnimFrameAndApplyScale.c ---- */
/* SpriteSlot_SetAnimFrameAndApplyScale (0x800D657C): select an animation of
 * a sprite slot, clamp the requested frame to the animation's end, and push
 * the resulting frame to the model. The same body is inlined into
 * SpriteSlot_TickAnim (see SpriteSlot_TickAnim.c). */


void SpriteSlot_SetAnimFrameAndApplyScale(SpriteSlot *slot, signed char anim, float frame)
{
    SpriteSlot_SetAnimFrame(slot, anim, frame);
}

/* ---- JointByName.c ---- */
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

typedef float Mtx[3][4];


typedef struct JointByNameView {
    unsigned char pad00[0x4]; /* +0x000 */
    void *model;              /* +0x004 */
} JointByNameView;

extern char lbl_806D5968[7];
extern char lbl_806D5970[5];
extern void __assert(char *, int, char *);
extern HSD_JObj *ResolveJointByName(void *model, char *name);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
extern void PSMTXCopy(const Mtx src, Mtx dst);
extern void Mtx_TransposeToMtx44(float *dst, const Mtx src);

static void update_matrix__JointByName(HSD_JObj *jobj) {
    unsigned int flags;
    unsigned char dirty;

    flags = jobj->flags;
    dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) {
        dirty = 1;
    }
    if (dirty) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

#pragma exceptions on
void JointByName_GetLocalMatrix4x3(Mtx dst, JointByNameView *holder, char *name) {
    HSD_JObj *jobj;
    float(*mtx)[4];

    if (holder != 0) {
        jobj = ResolveJointByName(holder->model, name);
        if (jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D5968, 0x47C, lbl_806D5970);
            }
            if (jobj != 0) {
                if (jobj == 0) {
                    __assert(lbl_806D5968, 0x25D, lbl_806D5970);
                }
                update_matrix__JointByName(jobj);
            }
            mtx = jobj->mtx;
            if (mtx != 0) {
                PSMTXCopy(mtx, dst);
            }
        }
    }
}

void JointByName_GetMatrix4x4Transposed(float *dst, JointByNameView *holder, char *name) {
    HSD_JObj *jobj;
    float(*mtx)[4];

    if (holder != 0) {
        jobj = ResolveJointByName(holder->model, name);
        if (jobj != 0) {
            if (jobj == 0) {
                __assert(lbl_806D5968, 0x47C, lbl_806D5970);
            }
            if (jobj != 0) {
                if (jobj == 0) {
                    __assert(lbl_806D5968, 0x25D, lbl_806D5970);
                }
                update_matrix__JointByName(jobj);
            }
            mtx = jobj->mtx;
            if (mtx != 0) {
                Mtx_TransposeToMtx44(dst, mtx);
            }
        }
    }
}

int JointByName_GetWorldPosition(float *out, JointByNameView *holder, char *name) {
    HSD_JObj *jobj;
    void *model;
    float(*mtx)[4];

    if (holder == 0) {
        return 0;
    }
    model = holder->model;
    if (model == 0) {
        return 0;
    }
    jobj = ResolveJointByName(model, name);
    if (jobj == 0) {
        return 0;
    }
    if (jobj == 0) {
        __assert(lbl_806D5968, 0x47C, lbl_806D5970);
    }
    if (jobj != 0) {
        if (jobj == 0) {
            __assert(lbl_806D5968, 0x25D, lbl_806D5970);
        }
        update_matrix__JointByName(jobj);
    }
    mtx = jobj->mtx;
    if (mtx == 0) {
        return 0;
    }
    out[0] = mtx[0][3];
    out[1] = mtx[1][3];
    out[2] = mtx[2][3];
    return 1;
}

/* ---- KartDriver_BuildJoint12EulerTransform.c ---- */
/* KartDriver_BuildJoint12EulerTransform (0x800D68D4): build the world matrix
 * of an attachment from driver joint 12: rotate by an Euler triple (Y, Z, X),
 * translate by an offset scaled by 1/KartFxParam_GetConst1p5, compose with the
 * joint matrix, then apply a uniform scale. */


extern float KartFxParam_GetConst1p5(void *driver);
extern void KartDriver_GetJointMatrix4x3(void *driver, int joint, float m[4][4]);
extern void Matrix4_Identity(float m[4][4]);
extern void Matrix4_PreMultiplyRotX(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotY(float a, float dst[4][4], float src[4][4]);
extern void Matrix4_PreMultiplyRotZ(float a, float dst[4][4], float src[4][4]);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
#ifdef __MWERKS__
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec t);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float dst[4][4], float src[4][4], Vec *);
static inline void Mtx44_Translate_ByValue__KartDriver_BuildJoint12EulerTransform(float dst[4][4], float src[4][4], Vec t) { Mtx44_Translate(dst, src, &t); }
#define Mtx44_Translate Mtx44_Translate_ByValue__KartDriver_BuildJoint12EulerTransform
#endif
extern void Matrix4_Multiply(float a[4][4], float b[4][4], float dst[4][4]);
extern void DbgScene_CopyMatrix3x4Transpose(void *dst, float src[4][4]);
extern void PSMTXScale(float m[3][4], float x, float y, float z);
extern void PSMTXConcat(float a[3][4], float b[3][4], float ab[3][4]);

void KartDriver_BuildJoint12EulerTransform(unsigned char *obj, void *driver, const Vec *offset,
                                           const Vec *euler, float scale)
{
    float joint[4][4];
    float m[4][4];
    Vec t;

    scale = scale / KartFxParam_GetConst1p5(driver);
    KartDriver_GetJointMatrix4x3(driver, 12, joint);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotY(euler->y, m, m);
    Matrix4_PreMultiplyRotZ(euler->z, m, m);
    Matrix4_PreMultiplyRotX(euler->x, m, m);
    Vec3_Scale(scale, &t, offset);
    Mtx44_Translate(m, m, t);
    Matrix4_Multiply(joint, m, joint);
    DbgScene_CopyMatrix3x4Transpose(obj + 0x34, joint);
    PSMTXScale((float (*)[4])m, scale, scale, scale);
    PSMTXConcat((float (*)[4])(obj + 0x34), (float (*)[4])m, (float (*)[4])(obj + 0x34));
}

/* ---- SpriteSlot_SetMatrixSourceEnabled_WithReseed.c ---- */
/* Reseed through the same animation setter used by SpriteSlot_TickAnim. */

extern void Object_BindMatrixSource(void *, void *, int);
extern void Object_ClearAnimBinding(void *);
void SpriteSlot_SetMatrixSourceEnabled_WithReseed(SpriteSlot *slot, signed char enabled)
{
    if (enabled) Object_BindMatrixSource(slot->object, slot->matrix, 0);
    else Object_ClearAnimBinding(slot->object);
    SpriteSlot_SetAnimFrame(slot, slot->anim, slot->frame);
}

/* ---- SpriteSlot_SetTranslateDxDy.c ---- */

void SpriteSlot_SetTranslateDxDy(SpriteSlot *slot, float dx, float dy)
{
    if (slot == 0) {
        return;
    }
    slot->translate_dx = dx;
    slot->translate_dy = dy;
}

/* ---- SpriteSlot_SetJointScaleByName.c ---- */
/* Scale a named joint of the slot's object. */

extern void JObj_SetScale(void *object, void *jobj, float x, float y, float z);

void SpriteSlot_SetJointScaleByName(SpriteSlot *self, const char *name, float x, float y, float z)
{
    void *jobj;

    if (self != 0) {
        jobj = ResolveJointByName(self->object, (void *)name);
        if (jobj != 0) {
            JObj_SetScale(self->object, jobj, x, y, z);
        }
    }
}

/* ---- SpriteSlot_SetJointVisibilityByName.c ---- */
/* Show or hide a named joint of the slot's object. */

extern void JObj_Show(void *object, void *jobj, int flag);
extern void JObj_Hide(void *object, void *jobj, int flag);

void SpriteSlot_SetJointVisibilityByName(SpriteSlot *self, const char *name, int flag, signed char hide)
{
    void *jobj;

    if (self != 0) {
        jobj = ResolveJointByName(self->object, (void *)name);
        if (jobj != 0) {
            if (hide) {
                JObj_Hide(self->object, jobj, flag);
            } else {
                JObj_Show(self->object, jobj, flag);
            }
        }
    }
}

/* ---- SpriteSlot_SetTransform.c ---- */
/* Sprite-slot vector setters pass their vectors by value. */


extern void Object_SetJObjPositionXYZ(void *, float, float, float);
extern void JObj_SetRotationQuat(void *, float, float, float);
extern void Object_SetJObjScaleXYZ(void *, float, float, float);

static inline void position_xyz__SpriteSlot_SetTransform(void *joint, float x, float y, float z)
{
    if (joint) {
        Object_SetJObjPositionXYZ(joint, x, y, z);
    }
}

static inline void set_position__SpriteSlot_SetTransform(SpriteSlot *slot, Vec3 v)
{
    position_xyz__SpriteSlot_SetTransform(slot->object, v.x, v.y, v.z);
}

static inline void rotation_xyz__SpriteSlot_SetTransform(void *joint, float x, float y, float z)
{
    if (joint) {
        JObj_SetRotationQuat(joint, x, y, z);
    }
}

static inline void set_rotation__SpriteSlot_SetTransform(SpriteSlot *slot, Vec3 v)
{
    rotation_xyz__SpriteSlot_SetTransform(slot->object, v.x, v.y, v.z);
}

void SpriteSlot_SetTransform(SpriteSlot *slot, const Vec3 *position,
                             const Vec3 *rotation, float scale)
{
    set_position__SpriteSlot_SetTransform(slot, *position);
    set_rotation__SpriteSlot_SetTransform(slot, *rotation);
    if (slot->object) {
        Object_SetJObjScaleXYZ(slot->object, scale, scale, scale);
    }
}

/* ---- SpriteSlot_SetScaleXYZ.c ---- */

extern void Object_SetJObjScaleXYZ(void *object, float x, float y, float z);

void SpriteSlot_SetScaleUniform(SpriteSlot *slot, float scale)
{
    if (slot->object != 0) {
        Object_SetJObjScaleXYZ(slot->object, scale, scale, scale);
    }
}

void SpriteSlot_SetScaleXYZ(SpriteSlot *slot, float x, float y, float z)
{
    if (slot->object != 0) {
        Object_SetJObjScaleXYZ(slot->object, x, y, z);
    }
}

/* ---- SpriteSlot_SetRotationQuatFromVec.c ---- */


extern void JObj_SetRotationQuat(void *object, float x, float y, float z);

static inline void SpriteSlot_SetRotationQuatFromVec_Apply__SpriteSlot_SetRotationQuatFromVec(void *object, float x, float y, float z)
{
    if (object != 0) {
        JObj_SetRotationQuat(object, x, y, z);
    }
}

void SpriteSlot_SetRotationQuatFromVec(SpriteSlot *self, const Vec3 *v)
{
    SpriteSlot_SetRotationQuatFromVec_Apply__SpriteSlot_SetRotationQuatFromVec(self->object, v->x, v->y, v->z);
}

/* ---- SpriteSlot_SetRotationQuat.c ---- */

void SpriteSlot_SetRotationQuat(SpriteSlot *slot, float x, float y, float z)
{
    if (slot->object != 0) {
        JObj_SetRotationQuat(slot->object, x, y, z);
    }
}

/* ---- SpriteSlot_SetPositionFromVec.c ---- */


extern void Object_SetJObjPositionXYZ(void *object, float x, float y, float z);

static inline void SpriteSlot_SetPositionFromVec_Apply__SpriteSlot_SetPositionFromVec(void *object, float x, float y, float z)
{
    if (object != 0) {
        Object_SetJObjPositionXYZ(object, x, y, z);
    }
}

void SpriteSlot_SetPositionFromVec(SpriteSlot *self, const Vec3 *v)
{
    SpriteSlot_SetPositionFromVec_Apply__SpriteSlot_SetPositionFromVec(self->object, v->x, v->y, v->z);
}

/* ---- SpriteSlot_Destroy.c ---- */
/* Destroy a sprite slot's object. */

extern void Object_DtorWithGXSync(void *object, int del);

void SpriteSlot_Destroy(SpriteSlot *self)
{
    if (self->object != 0) {
        Object_DtorWithGXSync(self->object, 1);
        self->object = 0;
    }
}

/* ---- SpriteSlot_RegisterDraw.c ---- */
/* Apply a visible sprite slot's colour and UV offset, then queue its
 * object for sorted drawing. Flag bits: 1 = no depth bias, 2 = hidden. */


extern void *g_drawManager;
extern const float lbl_806D5960;
extern void SpriteSlot_Render(void *object);
extern void Object_SetColorRGBA(void *object, int joint, float r, float g, float b, float a);
extern void JObjTree_TranslateAndMul(void *object, float u, float v, int joint);
extern void Object_GetJObjPositionVec(void *object, Vec *out);
extern void clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj,
                                           float x, float y, float z, float depth);
extern void clDrawMan_AddSorted_NoDepthBias(void *man, void (*draw)(void *), void *obj,
                                            float x, float y, float z, float depth);

static inline void *DrawMan_Get__SpriteSlot_RegisterDraw(void)
{
    void *man = g_drawManager;
    if (man == 0) {
        man = 0;
    }
    return man;
}

void SpriteSlot_RegisterDraw(SpriteSlot *self)
{
    Vec pos;
    void *object;

    if (self->object == 0 || !self->animated || (self->flags & 2)) {
        return;
    }
    if (self->alpha <= lbl_806D5960) {
        return;
    }
    Object_SetColorRGBA(self->object, 0, self->r, self->g, self->b, self->alpha);
    JObjTree_TranslateAndMul(self->object, self->translate_dx, self->translate_dy, 0);
    object = self->object;
    Object_GetJObjPositionVec(object, &pos);
    if (!(self->flags & 1)) {
        clDrawMan_AddSorted_DepthRange(DrawMan_Get__SpriteSlot_RegisterDraw(), SpriteSlot_Render, object, pos.x, pos.y, pos.z, lbl_806D5960);
    } else {
        clDrawMan_AddSorted_NoDepthBias(DrawMan_Get__SpriteSlot_RegisterDraw(), SpriteSlot_Render, object, pos.x, pos.y, pos.z, lbl_806D5960);
    }
}

/* ---- SpriteSlot_Render.c ---- */
extern void Object_RenderJObjTree(void *object, int flags);

void SpriteSlot_Render(void *object)
{
    Object_RenderJObjTree(object, 7);
}

/* ---- SpriteSlot_TickAnim.c ---- */
/* Advance a sprite slot through its model animation and apply the frame. */

extern void Object_SetField8_10_14(void *m, float a, float b, float c);
extern void clNormal3D_Exec(void *m);
extern void Object_DriveAnimMatrix(void *m);

static inline void SpriteSlot_UpdateAnim__SpriteSlot_TickAnim(SpriteSlot *slot)
{
    SpriteAnimEntry *e;
    float len;

    if (slot->object == 0) {
        return;
    }
    e = SpriteSlot_GetAnim(slot);
    switch (slot->state) {
    case 0:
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
                slot->state = 2;
            } else {
                slot->state = 1;
            }
        }
        break;
    case 2:
        SpriteSlot_SetAnimFrame(slot, slot->anim, 0.0f);
        break;
    }
    if (slot->animated) {
        Object_SetField8_10_14(slot->object, e->start + slot->frame, 0.0f,
                               e->start + slot->frame);
        clNormal3D_Exec(slot->object);
    }
}

void SpriteSlot_TickAnim(SpriteSlot *slot)
{
    if (slot->object == 0) {
        return;
    }
    SpriteSlot_UpdateAnim__SpriteSlot_TickAnim(slot);
    if (slot->animated) {
        Object_DriveAnimMatrix(slot->object);
    }
}

/* ---- SpriteSlot_InitLoop.c ---- */
C_REGION_BEGIN
/* Initialize the sprite slot and start the first model animation. */
C_REGION_END
#pragma cplusplus on

void* operator new(size_t);
void operator delete(void*);

struct LoopSpriteSlot {
    unsigned char active, state, opaque2[2];
    clNormal3D* object;
    unsigned char modelIndex;
    signed char rowIndex;
    unsigned char completed, opaqueB;
    float frameOffset, speed;
    unsigned char looping, opaque15[3];
    float scale;
    Vec position;
};
extern "C" {
extern const float lbl_806D5960;
extern const float lbl_806D5964;
void Object_JObjUpdate_870(clNormal3D*, unsigned int);
int Object_SetField14_IfValid(clNormal3D*, float);
void GetSpawnPosition(Vec*, float, float, float);
int clNormal3D_SetScale(clNormal3D*, float, clNormal3D*, float, float, float);

static inline float SpriteSlot_GetFrame__SpriteSlot_InitLoop(LoopSpriteSlot *slot)
{
    const SpriteAnimEntry *anim = &g_itemDescriptorTable[slot->modelIndex].anims[slot->rowIndex];
    return anim->start + slot->frameOffset;
}

void SpriteSlot_InitLoop(LoopSpriteSlot* self, unsigned char modelIndex)
{
    self->active = 0;
    self->state = 0;
    self->modelIndex = modelIndex;
    self->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    Object_JObjUpdate_870(self->object, 0x800);
    Object_SetField14_IfValid(self->object, lbl_806D5960);
    self->speed = lbl_806D5964;
    self->looping = 1;
    self->scale = lbl_806D5964;
    GetSpawnPosition(&self->position, lbl_806D5964, lbl_806D5964, lbl_806D5964);
    if (self->object != 0) {
        self->rowIndex = 0;
        float frame = lbl_806D5960 + g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].start;
        if (g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].end < frame)
            frame = g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].end;
        self->completed = 0;
        self->frameOffset = frame - g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].start;
        float scaleFrame = SpriteSlot_GetFrame__SpriteSlot_InitLoop(self);
        clNormal3D_SetScale(self->object, scaleFrame, 0,
            lbl_806D5964, lbl_806D5960, lbl_806D5960);
        Object_SetField14_IfValid(self->object, lbl_806D5960);
    }
}
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- SpriteSlot_InitNonLoop.c ---- */
C_REGION_BEGIN
/* Initialize the sprite slot and start the first model animation. */
C_REGION_END
#pragma cplusplus on

void* operator new(size_t);
void operator delete(void*);

struct NonLoopSpriteSlot {
    unsigned char active, state, opaque2[2];
    clNormal3D* object;
    unsigned char modelIndex;
    signed char rowIndex;
    unsigned char completed, opaqueB;
    float frameOffset, speed;
    unsigned char looping, opaque15[3];
    float scale;
    Vec position;
};
extern "C" {
extern const float lbl_806D5960;
extern const float lbl_806D5964;
int Object_SetField14_IfValid(clNormal3D*, float);
void GetSpawnPosition(Vec*, float, float, float);
int clNormal3D_SetScale(clNormal3D*, float, clNormal3D*, float, float, float);

static inline float SpriteSlot_GetFrame__SpriteSlot_InitNonLoop(NonLoopSpriteSlot *slot)
{
    const SpriteAnimEntry *anim = &g_itemDescriptorTable[slot->modelIndex].anims[slot->rowIndex];
    return anim->start + slot->frameOffset;
}

void SpriteSlot_InitNonLoop(NonLoopSpriteSlot* self, unsigned char modelIndex)
{
    self->active = 0;
    self->state = 1;
    self->modelIndex = modelIndex;
    self->object = new clNormal3D(g_itemDescriptorTable[modelIndex].model, 1);
    Object_SetField14_IfValid(self->object, lbl_806D5960);
    self->speed = lbl_806D5964;
    self->looping = 1;
    self->scale = lbl_806D5964;
    GetSpawnPosition(&self->position, lbl_806D5964, lbl_806D5964, lbl_806D5964);
    if (self->object != 0) {
        self->rowIndex = 0;
        float frame = lbl_806D5960 + g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].start;
        if (g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].end < frame)
            frame = g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].end;
        self->completed = 0;
        self->frameOffset = frame - g_itemDescriptorTable[self->modelIndex].anims[self->rowIndex].start;
        float scaleFrame = SpriteSlot_GetFrame__SpriteSlot_InitNonLoop(self);
        clNormal3D_SetScale(self->object, scaleFrame, 0,
            lbl_806D5964, lbl_806D5960, lbl_806D5960);
        Object_SetField14_IfValid(self->object, lbl_806D5960);
    }
}
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

