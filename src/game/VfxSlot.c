#define VFXSLOT_OWNER
#include "game/VfxSlot.h"
#include "game/types/VfxSlot.h"
#include "game/types/Vec3.h"
#include "game/types/Vec.h"
#include "game/ItemModelTables.h"
#include "game/SpriteSlot.h"
#include "game/MathLib.h"

struct cLNormal3DWrap_Slot;
extern void cLNormal3DWrap_Slot_ResolveJoint(struct cLNormal3DWrap_Slot * slot, void* joint);

void VfxSlot_ResolveJoint(VfxSlot* vfx, void* joint)
{
    if (vfx->slot != 0) {
        cLNormal3DWrap_Slot_ResolveJoint(vfx->slot, joint);
    }
}


void VfxSlot_SetUVScroll(void* slot, float dx, float dy)
{
    SpriteSlot_SetTranslateDxDy(slot, dx, dy);
}

/* Attach or detach the VfxSlot's own matrix as its model's matrix source. */

extern void cLNormal3DWrap_Slot_SetMatrixSource(void *model, float (*mtx)[4]);
extern void cLNormal3DWrap_Slot_ClearMatrixSource(struct cLNormal3DWrap_Slot *model);

void VfxSlot_SetMatrixSourceEnabled(VfxSlot *self, signed char enable)
{
    void *model = self->slot;

    if (model != 0) {
        if (enable) {
            cLNormal3DWrap_Slot_SetMatrixSource(model, self->mtx);
        } else {
            cLNormal3DWrap_Slot_ClearMatrixSource(model);
        }
    }
}

extern void cLNormal3DWrap_Slot_SetScaleVec3(struct cLNormal3DWrap_Slot *model, float x, float y, float z);

void VfxSlot_SetScaleVec3(VfxSlot* vfx, float x, float y, float z)
{
    if (vfx->slot != 0) {
        cLNormal3DWrap_Slot_SetScaleVec3(vfx->slot, x, y, z);
    }
}

/* Uniform scale on a bound VfxSlot's model. */

void VfxSlot_SetScaleUniform(float scale, VfxSlot *self)
{
    void *model = self->slot;

    if (model != 0) {
        cLNormal3DWrap_Slot_SetScaleVec3(model, scale, scale, scale);
    }
}

extern void cLNormal3DWrap_Slot_SetRotationZ(struct cLNormal3DWrap_Slot * slot, float rotation);

void VfxSlot_SetRotationZ(float rotation, VfxSlot* vfx)
{
    if (vfx->slot != 0) {
        cLNormal3DWrap_Slot_SetRotationZ(vfx->slot, rotation);
    }
}

/* Rotate a bound VfxSlot's model from a vector. */

extern void cLNormal3DWrap_Slot_SetRotationXYZ(struct cLNormal3DWrap_Slot *model, float x, float y, float z);

void VfxSlot_SetRotationXYZFromVec(VfxSlot *self, const Vec3 *rot)
{
    void *model = self->slot;

    if (model != 0) {
        cLNormal3DWrap_Slot_SetRotationXYZ(model, rot->x, rot->y, rot->z);
    }
}

extern void cLNormal3DWrap_Slot_SetRotationXYZ(struct cLNormal3DWrap_Slot * slot, float x, float y, float z);

void VfxSlot_SetRotationXYZ(VfxSlot* vfx, float x, float y, float z)
{
    if (vfx->slot != 0) {
        cLNormal3DWrap_Slot_SetRotationXYZ(vfx->slot, x, y, z);
    }
}

/* Position a bound VfxSlot's model from a vector. */

extern void cLNormal3DWrap_Slot_SetPositionXYZ(struct cLNormal3DWrap_Slot *model, float x, float y, float z);

void VfxSlot_SetPositionFromVec(VfxSlot *self, const Vec3 *pos)
{
    void *model = self->slot;

    if (model != 0) {
        cLNormal3DWrap_Slot_SetPositionXYZ(model, pos->x, pos->y, pos->z);
    }
}

/* VfxSlot animation speed/frame setters; no-ops while the slot is unbound. */

void VfxSlot_SetAnimSpeed(VfxSlot *self, float speed)
{
    if (self->slot != 0) {
        self->scale = speed;
    }
}

void VfxSlot_SetAnimFrame(VfxSlot *self, float frame)
{
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = frame;
    }
}

/* Return a VfxSlot's model to the manager. */

extern void *g_normal3DWrapMgr;
struct clNormal3DNodeManager;
extern void cLNormal3DWrap_Mgr_ReleaseSlot(struct clNormal3DNodeManager *mgr, struct cLNormal3DWrap_Slot *model);

void VfxSlot_Release(VfxSlot *self)
{
    if (self->slot != 0) {
        cLNormal3DWrap_Mgr_ReleaseSlot(g_normal3DWrapMgr, self->slot);
        self->slot = 0;
    }
}

/* Queue a visible VFX slot for sorted drawing at its joint (or fixed)
 * position. Flag bits: 1 = no depth bias, 2 = hidden, 8 = fixed position. */

extern struct clDrawManager *g_drawManager;
void VfxSlot_Render(VfxSlot *self);
extern void cLNormal3DWrap_Slot_GetOrLoadJointTransform(struct cLNormal3DWrap_Slot *slot, Vec *out);
extern void clDrawMan_AddSorted_DepthRange(void *man, void (*draw)(void *), void *obj,
                                           float x, float y, float z, float depth);
extern void clDrawMan_AddSorted_NoDepthBias(void *man, void (*draw)(void *), void *obj,
                                            float x, float y, float z, float depth);

static inline void *DrawMan_Get(void)
{
    void *man = g_drawManager;
    if (man == 0) {
        man = 0;
    }
    return man;
}

void VfxSlot_RegisterDraw(VfxSlot *self)
{
    Vec pos;
    int flags;

    if (self->slot == 0 || !self->visible || ((flags = *(signed char *)&self->active) & 2)) {
        return;
    }
    if (self->alpha <= 0.0f) {
        return;
    }
    if (!(flags & 8)) {
        cLNormal3DWrap_Slot_GetOrLoadJointTransform(self->slot, &pos);
    } else {
        Vec3_Copy(&pos, &self->fixedPos);
    }
    if (!(*(signed char *)&self->active & 1)) {  /* the flags byte is read signed here */
        clDrawMan_AddSorted_DepthRange(DrawMan_Get(), (void (*)(void *))VfxSlot_Render, self, pos.x, pos.y, pos.z, 0.0f);
    } else {
        clDrawMan_AddSorted_NoDepthBias(DrawMan_Get(), (void (*)(void *))VfxSlot_Render, self, pos.x, pos.y, pos.z, 0.0f);
    }
}

/* Push the slot's rotation and UV scroll to its model, then render it. */
extern void cLNormal3DWrap_Slot_SetRotationQuat(struct cLNormal3DWrap_Slot *model, float x, float y, float z, float w);
extern void cLNormal3DWrap_Slot_AdvanceUVScrollWrapped(struct cLNormal3DWrap_Slot *model, float u, float v);
extern void cLNormal3DWrap_Slot_Render(struct cLNormal3DWrap_Slot *model);

void VfxSlot_Render(VfxSlot *self)
{
    void *model = self->slot;

    cLNormal3DWrap_Slot_SetRotationQuat(model, self->color.x, self->color.y, self->color.z,
                                        self->alpha);
    cLNormal3DWrap_Slot_AdvanceUVScrollWrapped(model, self->uvScroll[0], self->uvScroll[1]);
    cLNormal3DWrap_Slot_Render(model);
}

extern void cLNormal3DWrap_Slot_AdvanceAnimFrame(struct cLNormal3DWrap_Slot *);
extern void cLNormal3DWrap_Slot_SetAnimFrame(struct cLNormal3DWrap_Slot *, float);
extern void cLNormal3DWrap_Slot_SetAnimSpeed(struct cLNormal3DWrap_Slot *, float);

/* Same guarded operation as VfxSlot_SetAnimFrame. */
void VfxSlot_TickAnim(VfxSlot *self, int update)
{
    if (self->slot != 0) {
        switch (g_effectModelTable[(unsigned char)self->resource].mode) {
        case 0:
            if (update && self->visible)
                cLNormal3DWrap_Slot_AdvanceAnimFrame(self->slot);
            break;
        case 1:
            switch ((signed char)self->animDone) {
            case 0:
                self->animFrame += self->scale;
                if (g_effectModelTable[(unsigned char)self->resource].lastFrame <= self->animFrame) {
                    self->animFrame = g_effectModelTable[(unsigned char)self->resource].lastFrame;
                    if (g_effectModelTable[(unsigned char)self->resource].loop)
                        self->animDone = 2;
                    else
                        self->animDone = 1;
                }
                break;
            case 2:
                VfxSlot_SetAnimFrame(self, 0.0f);
                break;
            case 1:
            default:
                break;
            }
            if (update && self->visible) {
                void *effect = self->slot;
                cLNormal3DWrap_Slot_SetAnimFrame(effect, self->animFrame);
                cLNormal3DWrap_Slot_SetAnimSpeed(effect, 0.0f);
                cLNormal3DWrap_Slot_AdvanceAnimFrame(effect);
            }
            break;
        }
    }
}

/* Bind a VFX slot to a model resource: acquire a cLNormal3DWrap slot,
 * reset its animation and register the slot's draw callback. */

struct clNormal3DNodeManager;
extern struct cLNormal3DWrap_Slot *cLNormal3DWrap_Mgr_AcquireSlot(struct clNormal3DNodeManager *mgr, unsigned char resource, unsigned char flag);
extern void cLNormal3DWrap_Slot_SetAnimSpeed(struct cLNormal3DWrap_Slot *slot, float speed);
extern void VfxSlot_RegisterDraw(VfxSlot *self);

void VfxSlot_BindResource(VfxSlot *self, int resource)
{
    self->active = 0;
    self->kind = 0x11;
    self->resource = resource;
    self->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource, 1);
    cLNormal3DWrap_Slot_SetAnimSpeed(self->slot, 0.0f);
    self->scale = 1.0f;
    self->visible = 1;
    self->alpha = 1.0f;
    GetSpawnPosition(&self->color, 1.0f, 1.0f, 1.0f);
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = 0.0f;
    }
    self->draw = VfxSlot_RegisterDraw;
}

/* Bind a VFX slot to a model resource like VfxSlot_BindResource; an unlit
 * slot (lit == 0) also gets render flag 0x800. */

extern void cLNormal3DWrap_Slot_SetRenderFlags(struct cLNormal3DWrap_Slot *slot, int flags);

void VfxSlot_BindResourceEx(VfxSlot *self, int resource, int lit)
{
    void *slot;

    self->active = 0;
    if (lit == 0) {
        self->kind = 0x10;
    } else {
        self->kind = 0x11;
    }
    self->resource = resource;
    self->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource, 1);
    slot = self->slot;
    if (lit == 0) {
        cLNormal3DWrap_Slot_SetRenderFlags(slot, 0x800);
    }
    cLNormal3DWrap_Slot_SetAnimSpeed(slot, 0.0f);
    self->scale = 1.0f;
    self->visible = 1;
    self->alpha = 1.0f;
    GetSpawnPosition(&self->color, 1.0f, 1.0f, 1.0f);
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = 0.0f;
    }
    self->draw = VfxSlot_RegisterDraw;
}

