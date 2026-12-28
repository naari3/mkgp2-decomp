/* VFX slots (types/VfxSlot.h): an effect model taken from the
 * cLNormal3DWrap pool (g_effectModelTable rows), with its animation, colour,
 * UV scroll and draw callback. */
#include "game/types/clNormal3DNodeManager.h"
#include "game/types/VfxSlot.h"
#include "game/types/Vec.h"
#include "game/ItemModelTables.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/MathLib.h"
#include "game/types/teSingleton.h"
#include "game/types/cLNormal3DWrap_Slot.h"
#include "game/types/clDrawManager.h"
#include "game/cLNormal3DWrap.h"
#include "game/clDrawManager.h"
#include "game/types/HSD_JObj.h"
class clDrawManager;

struct cLNormal3DWrap_Slot;

extern "C" clNormal3DNodeManager *g_normal3DWrapMgr;

void VfxSlot_Render(VfxSlot *self);

struct clNormal3DNodeManager;

void VfxSlot_RegisterDraw(VfxSlot *self);

/* Bind a VFX slot to a model resource like VfxSlot::BindResource; with
 * noBillboard 0 (what every caller passes) the model turns to face the camera
 * (JOBJ_RBILLBOARD), as the sprite-like effects do. */
void VfxSlot::BindResourceEx(unsigned int resource, int noBillboard) {
    cLNormal3DWrap_Slot *slot;

    this->flags = 0;
    if (noBillboard == 0) {
        this->kind = 0x10;
    } else {
        this->kind = 0x11;
    }
    this->resource = resource;
    this->slot = g_normal3DWrapMgr->AcquireSlot(resource & 0xFF, 1);
    slot = this->slot;
    if (noBillboard == 0) {
        slot->SetRenderFlags(JOBJ_RBILLBOARD);
    }
    slot->SetAnimSpeed(0.0f);
    StartVisible();
}

/* Bind a VFX slot to a model resource: acquire a cLNormal3DWrap slot,
 * reset its animation and register the slot's draw callback. */
void VfxSlot::BindResource(int resource) {
    this->flags = 0;
    this->kind = 0x11;
    this->resource = resource;
    this->slot = g_normal3DWrapMgr->AcquireSlot(resource & 0xFF, 1);
    this->slot->SetAnimSpeed(0.0f);
    StartVisible();
}

/* The state both bind functions leave: shown, unscaled, white, at frame 0. */
void VfxSlot::StartVisible() {
    this->speed = 1.0f;
    this->visible = 1;
    this->alpha = 1.0f;
    Vec3_Set(&this->color, 1.0f, 1.0f, 1.0f);
    SetAnimFrame(0.0f);
    this->draw = VfxSlot_RegisterDraw;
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
            switch ((signed char)this->state) {
            case SPRITE_ANIM_PLAYING:
                this->animFrame += this->speed;
                if (g_effectModelTable[(unsigned char)this->resource].lastFrame <= this->animFrame) {
                    this->animFrame = g_effectModelTable[(unsigned char)this->resource].lastFrame;
                    if (g_effectModelTable[(unsigned char)this->resource].loop) {
                        this->state = SPRITE_ANIM_WRAP;
                    } else {
                        this->state = SPRITE_ANIM_DONE;
                    }
                }
                break;
            case SPRITE_ANIM_WRAP:
                SetAnimFrame(0.0f);
                break;
            case SPRITE_ANIM_DONE:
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

/* Push the slot's rotation and UV scroll to its model, then render it. */
void VfxSlot_Render(VfxSlot *self) {
    cLNormal3DWrap_Slot *model = self->slot;

    model->SetColor(self->color.x, self->color.y, self->color.z, self->alpha);
    model->AdvanceUVScrollWrapped(self->uvScroll[0], self->uvScroll[1]);
    model->Render();
}

/* Queue a visible VFX slot for sorted drawing at its model's (or the fixed)
 * position. Flag bits: 1 = no depth bias, 2 = hidden, 8 = fixed position. */
void VfxSlot_RegisterDraw(VfxSlot *self) {
    Vec pos;
    int flags;

    if (self->slot == 0 || !self->visible || ((flags = *(signed char *)&self->flags) & 2)) {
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
    if (!(self->flags & 1)) {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange((void (*)(void *))VfxSlot_Render,
                                                                        self, pos.x, pos.y, pos.z, 0.0f);
    } else {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias((void (*)(void *))VfxSlot_Render,
                                                                         self, pos.x, pos.y, pos.z, 0.0f);
    }
}

/* Return a VfxSlot's model to the manager. */
void VfxSlot::Release() {
    if (this->slot != 0) {
        g_normal3DWrapMgr->ReleaseSlot(this->slot);
        this->slot = 0;
    }
}

void VfxSlot::SetAnimFrame(float frame) {
    if (this->slot != 0) {
        this->state = SPRITE_ANIM_PLAYING;
        this->animFrame = frame;
    }
}

/* VfxSlot animation speed/frame setters; no-ops while the slot is unbound. */
void VfxSlot::SetAnimSpeed(float speed) {
    if (this->slot != 0) {
        this->speed = speed;
    }
}

/* Position a bound VfxSlot's model from a vector. */
void VfxSlot::SetPositionFromVec(Vec pos) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetPosition(pos.x, pos.y, pos.z);
    }
}

void VfxSlot::SetRotationXYZ(float x, float y, float z) {
    if (this->slot != 0) {
        this->slot->SetRotation(x, y, z);
    }
}

/* Rotate a bound VfxSlot's model from a vector. */
void VfxSlot::SetRotationXYZFromVec(Vec rot) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetRotation(rot.x, rot.y, rot.z);
    }
}

void VfxSlot::SetRotationZ(float rotation) {
    if (this->slot != 0) {
        this->slot->SetRotationZ(rotation);
    }
}

/* Uniform scale on a bound VfxSlot's model. */
void VfxSlot::SetScaleUniform(float scale) {
    cLNormal3DWrap_Slot *model = this->slot;

    if (model != 0) {
        model->SetScale(scale, scale, scale);
    }
}

void VfxSlot::SetScaleVec3(float x, float y, float z) {
    if (this->slot != 0) {
        this->slot->SetScale(x, y, z);
    }
}

/* Attach or detach the VfxSlot's own matrix as its model's matrix source. */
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

void VfxSlot::SetUVScroll(float dx, float dy) {
    ((SpriteSlot *)this)->SetTranslateDxDy(dx, dy);
}

void VfxSlot::ResolveJoint(const char *joint) {
    if (this->slot != 0) {
        this->slot->ResolveJoint(joint);
    }
}
