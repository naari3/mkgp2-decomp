#include "game/types/VfxSlot.h"
#include "game/types/Vec.h"
#include "game/ItemModelTables.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/MathLib.h"
#include "game/types/teSingleton.h"
class clDrawManager;

struct cLNormal3DWrap_Slot;
#include "game/types/cLNormal3DWrap_Slot.h"
#include "game/types/clDrawManager.h"

void VfxSlot::ResolveJoint(const char *joint) {
    if (this->slot != 0) {
        this->slot->ResolveJoint(joint);
    }
}

void VfxSlot::SetUVScroll(float dx, float dy) {
    ((SpriteSlot *)this)->SetTranslateDxDy(dx, dy);
}

/* Attach or detach the VfxSlot's own matrix as its model's matrix source. */

#include "game/cLNormal3DWrap.h"

void VfxSlot::SetMatrixSourceEnabled(signed char enable) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        if (enable) {
            model->SetMatrixSource(this->mtx);
        } else {
            model->ClearMatrixSource();
        }
    }
}

void VfxSlot::SetScaleVec3(float x, float y, float z) {
    if (this->slot != 0) {
        this->slot->SetScale(x, y, z);
    }
}

/* Uniform scale on a bound VfxSlot's model. */

void VfxSlot::SetScaleUniform(float scale) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetScale(scale, scale, scale);
    }
}

void VfxSlot::SetRotationZ(float rotation) {
    if (this->slot != 0) {
        this->slot->SetRotationZ(rotation);
    }
}

/* Rotate a bound VfxSlot's model from a vector. */

void VfxSlot::SetRotationXYZFromVec(Vec rot) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetRotation(rot.x, rot.y, rot.z);
    }
}

void VfxSlot::SetRotationXYZ(float x, float y, float z) {
    if (this->slot != 0) {
        this->slot->SetRotation(x, y, z);
    }
}

/* Position a bound VfxSlot's model from a vector. */

void VfxSlot::SetPositionFromVec(Vec pos) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetPosition(pos.x, pos.y, pos.z);
    }
}

/* VfxSlot animation speed/frame setters; no-ops while the slot is unbound. */

void VfxSlot::SetAnimSpeed(float speed) {
    if (this->slot != 0) {
        this->scale = speed;
    }
}

void VfxSlot::SetAnimFrame(float frame) {
    if (this->slot != 0) {
        this->animDone = 0;
        this->animFrame = frame;
    }
}

/* Return a VfxSlot's model to the manager. */

extern "C" clNormal3DNodeManager *g_normal3DWrapMgr;
struct clNormal3DNodeManager;

void VfxSlot::Release() {
    if (this->slot != 0) {
        cLNormal3DWrap_Mgr_ReleaseSlot(g_normal3DWrapMgr, this->slot);
        this->slot = 0;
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

/* Same guarded operation as VfxSlot::SetAnimFrame. */
void VfxSlot::TickAnim(int update) {
    if (this->slot != 0) {
        switch (g_effectModelTable[(unsigned char)this->resource].mode) {
        case 0:
            if (update && this->visible) {
                this->slot->AdvanceAnimFrame();
            }
            break;
        case 1:
            switch ((signed char)this->animDone) {
            case 0:
                this->animFrame += this->scale;
                if (g_effectModelTable[(unsigned char)this->resource].lastFrame <= this->animFrame) {
                    this->animFrame = g_effectModelTable[(unsigned char)this->resource].lastFrame;
                    if (g_effectModelTable[(unsigned char)this->resource].loop) {
                        this->animDone = 2;
                    } else {
                        this->animDone = 1;
                    }
                }
                break;
            case 2:
                SetAnimFrame(0.0f);
                break;
            case 1:
            default:
                break;
            }
            if (update && this->visible) {
                cLNormal3DWrap_Slot *effect = this->slot;
                effect->SetAnimFrame(this->animFrame);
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

void VfxSlot::BindResource(int resource) {
    this->active = 0;
    this->kind = 0x11;
    this->resource = resource;
    this->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource & 0xFF, 1);
    this->slot->SetAnimSpeed(0.0f);
    this->scale = 1.0f;
    this->visible = 1;
    this->alpha = 1.0f;
    Vec3_Set(&this->color, 1.0f, 1.0f, 1.0f);
    if (this->slot != 0) {
        this->animDone = 0;
        this->animFrame = 0.0f;
    }
    this->draw = VfxSlot_RegisterDraw;
}

/* Bind a VFX slot to a model resource like VfxSlot::BindResource; an unlit
 * slot (lit == 0) also gets render flag 0x800. */

void VfxSlot::BindResourceEx(unsigned int resource, int lit) {
    cLNormal3DWrap_Slot *slot;

    this->active = 0;
    if (lit == 0) {
        this->kind = 0x10;
    } else {
        this->kind = 0x11;
    }
    this->resource = resource;
    this->slot = cLNormal3DWrap_Mgr_AcquireSlot(g_normal3DWrapMgr, resource & 0xFF, 1);
    slot = this->slot;
    if (lit == 0) {
        slot->SetRenderFlags(0x800);
    }
    slot->SetAnimSpeed(0.0f);
    this->scale = 1.0f;
    this->visible = 1;
    this->alpha = 1.0f;
    Vec3_Set(&this->color, 1.0f, 1.0f, 1.0f);
    if (this->slot != 0) {
        this->animDone = 0;
        this->animFrame = 0.0f;
    }
    this->draw = VfxSlot_RegisterDraw;
}
