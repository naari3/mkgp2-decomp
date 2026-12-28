#include "game/VfxSlot.h"
#include "game/types/VfxSlot.h"
#include "game/types/Vec.h"
#include "game/ItemModelTables.h"
#include "game/SpriteSlot.h"
#include "game/MathLib.h"
#include "game/types/teSingleton.h"
class clDrawManager;

struct cLNormal3DWrap_Slot;
#include "game/types/cLNormal3DWrap_Slot.h"
#include "game/types/clDrawManager.h"

void VfxSlot_ResolveJoint(VfxSlot *vfx, const char *joint) {
    if (vfx->slot != 0) {
        vfx->slot->ResolveJoint(joint);
    }
}

void VfxSlot_SetUVScroll(void *slot, float dx, float dy) {
    SpriteSlot_SetTranslateDxDy((struct SpriteSlot *)slot, dx, dy);
}

/* Attach or detach the VfxSlot's own matrix as its model's matrix source. */

#include "game/cLNormal3DWrap.h"

void VfxSlot_SetMatrixSourceEnabled(VfxSlot *self, signed char enable) {
    cLNormal3DWrap_Slot *model = self->slot;

    if (model != 0) {
        if (enable) {
            model->SetMatrixSource(self->mtx);
        } else {
            model->ClearMatrixSource();
        }
    }
}

void VfxSlot_SetScaleVec3(VfxSlot *vfx, float x, float y, float z) {
    if (vfx->slot != 0) {
        vfx->slot->SetScale(x, y, z);
    }
}

/* Uniform scale on a bound VfxSlot's model. */

void VfxSlot_SetScaleUniform(float scale, VfxSlot *self) {
    cLNormal3DWrap_Slot *model = self->slot;

    if (model != 0) {
        model->SetScale(scale, scale, scale);
    }
}

void VfxSlot_SetRotationZ(float rotation, VfxSlot *vfx) {
    if (vfx->slot != 0) {
        vfx->slot->SetRotationZ(rotation);
    }
}

/* Rotate a bound VfxSlot's model from a vector. */

void VfxSlot_SetRotationXYZFromVec(VfxSlot *self, Vec rot) {
    cLNormal3DWrap_Slot *model = self->slot;

    if (model != 0) {
        model->SetRotation(rot.x, rot.y, rot.z);
    }
}

void VfxSlot_SetRotationXYZ(VfxSlot *vfx, float x, float y, float z) {
    if (vfx->slot != 0) {
        vfx->slot->SetRotation(x, y, z);
    }
}

/* Position a bound VfxSlot's model from a vector. */

void VfxSlot_SetPositionFromVec(VfxSlot *self, Vec pos) {
    cLNormal3DWrap_Slot *model = self->slot;

    if (model != 0) {
        model->SetPosition(pos.x, pos.y, pos.z);
    }
}

/* VfxSlot animation speed/frame setters; no-ops while the slot is unbound. */

void VfxSlot_SetAnimSpeed(VfxSlot *self, float speed) {
    if (self->slot != 0) {
        self->scale = speed;
    }
}

void VfxSlot_SetAnimFrame(VfxSlot *self, float frame) {
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = frame;
    }
}

/* Return a VfxSlot's model to the manager. */

extern "C" clNormal3DNodeManager *g_normal3DWrapMgr;
struct clNormal3DNodeManager;

void VfxSlot_Release(VfxSlot *self) {
    if (self->slot != 0) {
        cLNormal3DWrap_Mgr_ReleaseSlot(g_normal3DWrapMgr, self->slot);
        self->slot = 0;
    }
}

/* Queue a visible VFX slot for sorted drawing at its joint (or fixed)
 * position. Flag bits: 1 = no depth bias, 2 = hidden, 8 = fixed position. */

void VfxSlot_Render(VfxSlot *self);
#include "game/clDrawManager.h"

void VfxSlot_RegisterDraw(VfxSlot *self) {
    Vec pos;
    int flags;

    if (self->slot == 0 || !self->visible || ((flags = *(signed char *)&self->active) & 2)) {
        return;
    }
    if (self->alpha <= 0.0f) {
        return;
    }
    if (!(flags & 8)) {
        self->slot->GetPosition(&pos.x);
    } else {
        Vec3_Copy(&pos, &self->fixedPos);
    }
    if (!(*(signed char *)&self->active & 1)) { /* the flags byte is read signed here */
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange((void (*)(void *))VfxSlot_Render,
                                                                        self, pos.x, pos.y, pos.z, 0.0f);
    } else {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias((void (*)(void *))VfxSlot_Render,
                                                                         self, pos.x, pos.y, pos.z, 0.0f);
    }
}

/* Push the slot's rotation and UV scroll to its model, then render it. */

void VfxSlot_Render(VfxSlot *self) {
    cLNormal3DWrap_Slot *model = self->slot;

    model->SetColor(self->color.x, self->color.y, self->color.z, self->alpha);
    model->AdvanceUVScrollWrapped(self->uvScroll[0], self->uvScroll[1]);
    model->Render();
}

/* Same guarded operation as VfxSlot_SetAnimFrame. */
void VfxSlot_TickAnim(VfxSlot *self, int update) {
    if (self->slot != 0) {
        switch (g_effectModelTable[(unsigned char)self->resource].mode) {
        case 0:
            if (update && self->visible) {
                self->slot->AdvanceAnimFrame();
            }
            break;
        case 1:
            switch ((signed char)self->animDone) {
            case 0:
                self->animFrame += self->scale;
                if (g_effectModelTable[(unsigned char)self->resource].lastFrame <= self->animFrame) {
                    self->animFrame = g_effectModelTable[(unsigned char)self->resource].lastFrame;
                    if (g_effectModelTable[(unsigned char)self->resource].loop) {
                        self->animDone = 2;
                    } else {
                        self->animDone = 1;
                    }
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
                cLNormal3DWrap_Slot *effect = self->slot;
                effect->SetAnimFrame(self->animFrame);
                effect->SetAnimSpeed(0.0f);
                effect->AdvanceAnimFrame();
            }
            break;
        }
    }
}

/* Bind a VFX slot to a model resource: acquire a cLNormal3DWrap slot,
 * reset its animation and register the slot's draw callback. */

struct clNormal3DNodeManager;

void VfxSlot_BindResource(VfxSlot *self, int resource) {
    self->active = 0;
    self->kind = 0x11;
    self->resource = resource;
    self->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource & 0xFF, 1);
    self->slot->SetAnimSpeed(0.0f);
    self->scale = 1.0f;
    self->visible = 1;
    self->alpha = 1.0f;
    Vec3_Set(&self->color, 1.0f, 1.0f, 1.0f);
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = 0.0f;
    }
    self->draw = VfxSlot_RegisterDraw;
}

/* Bind a VFX slot to a model resource like VfxSlot_BindResource; an unlit
 * slot (lit == 0) also gets render flag 0x800. */

void VfxSlot_BindResourceEx(VfxSlot *self, unsigned int resource, int lit) {
    cLNormal3DWrap_Slot *slot;

    self->active = 0;
    if (lit == 0) {
        self->kind = 0x10;
    } else {
        self->kind = 0x11;
    }
    self->resource = resource;
    self->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource & 0xFF, 1);
    slot = self->slot;
    if (lit == 0) {
        slot->SetRenderFlags(0x800);
    }
    slot->SetAnimSpeed(0.0f);
    self->scale = 1.0f;
    self->visible = 1;
    self->alpha = 1.0f;
    Vec3_Set(&self->color, 1.0f, 1.0f, 1.0f);
    if (self->slot != 0) {
        self->animDone = 0;
        self->animFrame = 0.0f;
    }
    self->draw = VfxSlot_RegisterDraw;
}
