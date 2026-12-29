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

extern "C" clNormal3DNodeManager *g_normal3DWrapMgr;

/* Defined below. */
void VfxSlot_RegisterDraw(VfxSlot *self);

/* Bind a VFX slot to a model resource like VfxSlot::BindResource; with
 * noBillboard 0 (what every caller passes) the model turns to face the camera
 * (JOBJ_RBILLBOARD), as the sprite-like effects do. */
void VfxSlot::BindResourceEx(unsigned int resource, int noBillboard) {
    cLNormal3DWrap_Slot *slot;

    flags = 0;
    if (noBillboard == 0) {
        kind = VFXSLOT_BILLBOARD;
    } else {
        kind = VFXSLOT_MODEL;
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
    flags = 0;
    kind = VFXSLOT_MODEL;
    this->resource = resource;
    slot = g_normal3DWrapMgr->AcquireSlot(resource & 0xFF, 1);
    slot->SetAnimSpeed(0.0f);
    StartVisible();
}

/* The state both bind functions leave: shown, unscaled, white, at frame 0. */
void VfxSlot::StartVisible() {
    speed = 1.0f;
    visible = 1;
    alpha = 1.0f;
    Vec3_Set(&color, 1.0f, 1.0f, 1.0f);
    SetAnimFrame(0.0f);
    draw = VfxSlot_RegisterDraw;
}

/* One frame of the animation (nothing while unbound). A mode 0 model
 * animates itself; mode 1 counts animFrame up by speed to the table row's
 * last frame, then wraps or stops, and poses the model at it. With update 0
 * or while hidden the model is left as it is. */
void VfxSlot::TickAnim(int update) {
    if (slot != 0) {
        switch (g_effectModelTable[(unsigned char)resource].mode) {
        case 0:
            if (update && visible) {
                slot->AdvanceAnimFrame();
            }
            break;
        case 1:
            switch ((signed char)state) {
            case SPRITE_ANIM_PLAYING:
                animFrame += speed;
                if (g_effectModelTable[(unsigned char)resource].lastFrame <= animFrame) {
                    animFrame = g_effectModelTable[(unsigned char)resource].lastFrame;
                    if (g_effectModelTable[(unsigned char)resource].loop) {
                        state = SPRITE_ANIM_WRAP;
                    } else {
                        state = SPRITE_ANIM_DONE;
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
            if (update && visible) {
                cLNormal3DWrap_Slot *effect = slot;
                effect->SetAnimFrame(animFrame);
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

    if (self->slot == 0 || !self->visible || ((flags = self->flags) & SPRITE_HIDDEN)) {
        return;
    }
    if (self->alpha <= 0.0f) {
        return;
    }
    if (!(flags & SPRITE_FIXED_POS)) {
        self->slot->GetPosition(&pos.x);
    } else {
        Vec3_Copy(&pos, &self->fixedPos);
    }
    if (!(self->flags & SPRITE_ALWAYS_VISIBLE)) {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_DepthRange((void (*)(void *))VfxSlot_Render,
                                                                        self, pos.x, pos.y, pos.z, 0.0f);
    } else {
        teSingleton<clDrawManager>::GetInstance()->AddSorted_NoDepthBias((void (*)(void *))VfxSlot_Render,
                                                                         self, pos.x, pos.y, pos.z, 0.0f);
    }
}

/* Return a VfxSlot's model to the manager. */
void VfxSlot::Release() {
    if (slot != 0) {
        g_normal3DWrapMgr->ReleaseSlot(slot);
        slot = 0;
    }
}

/* Restarts the animation at `frame` (nothing while unbound). */
void VfxSlot::SetAnimFrame(float frame) {
    if (slot != 0) {
        state = SPRITE_ANIM_PLAYING;
        animFrame = frame;
    }
}

/* The animation speed (nothing while unbound). */
void VfxSlot::SetAnimSpeed(float speed) {
    if (slot != 0) {
        this->speed = speed;
    }
}

/* Position a bound VfxSlot's model from a vector. */
void VfxSlot::SetPositionFromVec(Vec pos) {
    cLNormal3DWrap_Slot *model = slot;

    if (model != 0) {
        model->SetPosition(pos.x, pos.y, pos.z);
    }
}

void VfxSlot::SetRotationXYZ(float x, float y, float z) {
    if (slot != 0) {
        slot->SetRotation(x, y, z);
    }
}

/* Rotate a bound VfxSlot's model from a vector. */
void VfxSlot::SetRotationXYZFromVec(Vec rot) {
    cLNormal3DWrap_Slot *model = slot;

    if (model != 0) {
        model->SetRotation(rot.x, rot.y, rot.z);
    }
}

void VfxSlot::SetRotationZ(float rotation) {
    if (slot != 0) {
        slot->SetRotationZ(rotation);
    }
}

/* Uniform scale on a bound VfxSlot's model. */
void VfxSlot::SetScaleUniform(float scale) {
    cLNormal3DWrap_Slot *model = slot;

    if (model != 0) {
        model->SetScale(scale, scale, scale);
    }
}

void VfxSlot::SetScaleVec3(float x, float y, float z) {
    if (slot != 0) {
        slot->SetScale(x, y, z);
    }
}

/* Attach or detach the VfxSlot's own matrix as its model's matrix source. */
void VfxSlot::SetMatrixSourceEnabled(signed char enable) {
    cLNormal3DWrap_Slot *model = slot;

    if (model != 0) {
        if (enable) {
            model->SetMatrixSource(mtx);
        } else {
            model->ClearMatrixSource();
        }
    }
}

/* The UV scroll per frame. The binary calls SpriteSlot's setter here: both
 * slot types keep the scroll at 0x2C. */
void VfxSlot::SetUVScroll(float dx, float dy) {
    ((SpriteSlot *)this)->SetTranslateDxDy(dx, dy);
}

void VfxSlot::ResolveJoint(const char *joint) {
    if (slot != 0) {
        slot->ResolveJoint(joint);
    }
}
