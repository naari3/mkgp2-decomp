/* The face-rank HUD @ 0x8023B318..0x8023C394: clFaceRank (the player's face
 * with the mark shown while leading) and clFRnkDisp, which slides it in and, when the
 * item bus reports a hit or an item reaction, moves it to the centre while
 * clFaceEffect plays that reaction. Built with -inline deferred, so the
 * functions come out in reverse source order: clFRnkDisp_UpdateReaction,
 * the first in .text, is the last function of the file. */
#include "game/types/clFRnkDisp.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/KartChoiceOwnerPrivate.h"

extern "C" const float g_faceRankHudPos[2][2] = {
    {64.399994f, 372.8f},
    {64.399994f, 408.2f}
};
/* Where the face moves while a reaction plays; the head of the
 * unit's .sdata2 pool (8 bytes, so a named object there, before the code's
 * literals). */
extern "C" const float g_faceRankCenterPos[2] = { 320.0f, 100.0f };

clFaceRank::clFaceRank(KartDriver *render_, int layer_)
    : hidden(0), render(render_), layer(layer_), x(0.0f), y(0.0f), variant(render_->slot), texture(0xc24), photo(-1),
      scale(1.0f) {
    unsigned char special = 0;
    if (g_gameMode == GAMEMODE_VS) {
        special = 1;
    }
    if (FaceEffect_GetRes(&photo, &resource, &texture, render_->slot, render_->chara, special) == 1) {
        if (!special) {
            texture = 0xc24;
        }
        value = FaceEffect_IsEmblemId(resource);
    } else {
        resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        texture = FaceEffect_GetEmblemRes(render_->slot);
        if (!special) {
            texture = 0xc24;
        }
    }
    PreloadResource(resource);
    PreloadResource(0xc28);
    PreloadResource(texture);
    ResCtrl res;
    ResCtrl_Clear(&res);
    res.resId = photo;
    sprites[0] = SpriteHandle_CreateDefault(&res, layer);
    if (photo < 0) {
        ResCtrl_Clear(&res);
        res.resId = resource;
        sprites[1] = SpriteHandle_CreateDefault(&res, layer);
        ResCtrl_Clear(&res);
        res.resId = texture;
        sprites[2] = SpriteHandle_CreateDefault(&res, layer);
    } else {
        ResCtrl_Clear(&res);
        res.resId = texture;
        sprites[2] = SpriteHandle_CreateDefault(&res, layer);
        ResCtrl_Clear(&res);
        res.resId = resource;
        sprites[1] = SpriteHandle_CreateDefault(&res, layer);
    }
    ResCtrl_Clear(&res);
    res.resId = 0xc28;
    sprites[3] = SpriteHandle_CreateDefault(&res, layer);
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

clFaceRank::~clFaceRank() {
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

extern "C" void clFaceRank_Draw(clFaceRank *self) {
    if (self->hidden == 1) {
        return;
    }
    float sy;
    float sx;
    sx = self->scale * (1.4f * g_faceIconScaleX);
    sy = self->scale * (1.4f * g_faceIconScaleY);
    int active = 0;
    if (self->photo != -1) {
        SpriteHandle_SetPos(self->sprites[0], self->x, self->y);
        SpriteHandle_SetScale(self->sprites[0], sx, sy);
        SpriteHandle_SetCornerAlpha(self->sprites[0], 255);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(self->sprites[0], active);
    SpriteHandle_RecomputeCull(self->sprites[0]);
    float width = 0.9644444f * self->scale;
    float scale = self->scale;
    SpriteHandle_SetPos(self->sprites[2], self->x, self->y);
    SpriteHandle_SetScale(self->sprites[2], width, 0.9761468f * scale);
    SpriteHandle_SetActiveFlag(self->sprites[2], 1);
    SpriteHandle_RecomputeCull(self->sprites[2]);
    int offset = 0;
    float size = self->scale;
    if (self->photo < 0) {
        size *= 1.4f;
    } else if (self->value == 0) {
        offset = -10;
    }
    SpriteHandle_SetPos(self->sprites[1], self->x, self->y + offset);
    SpriteHandle_SetScale(self->sprites[1], size, size);
    SpriteHandle_SetActiveFlag(self->sprites[1], 1);
    SpriteHandle_RecomputeCull(self->sprites[1]);
    active = 0;
    if (g_gameMode != GAMEMODE_TA && self->render->rank == 0) {
        SpriteHandle_SetPos(self->sprites[3], self->x, self->y - 57.7f);
        SpriteHandle_SetScale(self->sprites[3], self->scale, self->scale);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(self->sprites[3], active);
    SpriteHandle_RecomputeCull(self->sprites[3]);
}

clFRnkDisp::clFRnkDisp(int layer_)
    : layer(layer_), phase(PHASE_WAIT), hudRow(1), faceRank(0), faceEffect(0), fade(new clFloatCounter(0.0f)),
      scale(new clFloatCounter(0.0f)), render(0), state(STATE_IDLE), selected(0), x(0.0f), y(0.0f), vx(0.0f), vy(0.0f) {
    PreloadResource(0xc2f);
    PreloadResource(0xc30);
    PreloadResource(0xc31);
    fade->Set(440.0f, 0.0f, 7);
    scale->Set(1.0f, 1.0f, 1);
    if (CardRwAvailable_Get() && !CardRwOff_Get() && Sci2Card_IsCardInReader()) {
        hudRow = 0;
    }
    clCarObject *car = GetPlayerCarObject();
    if (car) {
        render = car->GetDriver();
        faceRank = new clFaceRank(render, layer_);
        faceEffect = new clFaceEffect(render, layer_);
    }
}

clFRnkDisp::~clFRnkDisp() {
    if (faceEffect) {
        delete faceEffect;
        faceEffect = 0;
    }
    if (faceRank) {
        delete faceRank;
        faceRank = 0;
    }
}

extern "C" clFRnkDisp *clFRnkDisp_Create(int layer) { return new clFRnkDisp(layer); }

static inline void HideFaceRank(clFaceRank *faceRank) {
    faceRank->hidden = 1;
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_SetActiveFlag(faceRank->sprites[i], 0);
        SpriteHandle_RecomputeCull(faceRank->sprites[i]);
    }
}
void clFRnkDisp::Update() {
    switch (phase) {
    case PHASE_WAIT:
        if (g_countdownPhase <= 3) {
            phase = PHASE_SLIDE_IN;
        }
        break;
    case PHASE_SLIDE_IN:
        fade->Step();
        if (fade->Done()) {
            phase = PHASE_READY;
            fade->Set(0.0f, 0.0f, 1);
        }
        break;
    case PHASE_READY:
        if (g_countdownPhase <= 2) {
            scale->Set(1.0f, 1.2f, 4);
            phase = PHASE_POP;
        }
        break;
    case PHASE_POP:
        if (scale->Done() && 1.0f == scale->Value()) {
            phase = PHASE_SHOWN;
        }
        break;
    case PHASE_SHOWN:
        break;
    case PHASE_SLIDE_OUT: {
        HideFaceRank(this->faceRank);
        phase = PHASE_HIDDEN;
        this->x = g_faceRankHudPos[hudRow][0];
        this->y = g_faceRankHudPos[hudRow][1];
        selected = 0;
        state = STATE_IDLE;
        break;
    }
    case PHASE_HIDDEN:
        return;
    default:
        return;
    }
    if (hideTimer > 0) {
        --hideTimer;
        if (hideTimer <= 0) {
            hideTimer = 0;
            phase = PHASE_SLIDE_OUT;
            fade->Set(0.0f, 440.0f, 7);
        }
    }
    float value = fade->Value();
    float x, y;
    y = g_faceRankHudPos[hudRow][1];
    x = g_faceRankHudPos[hudRow][0] - value;
    clFRnkDisp_UpdateReaction(this);
    if (state != STATE_IDLE) {
        value = fade->Value();
        y = this->y;
        x = this->x - value;
    }
    if (this->faceRank) {
        clFaceRank *faceRank = this->faceRank;
        faceRank->x = x;
        faceRank->y = y;
        this->faceRank->scale = scale->Value();
        clFaceRank_Draw(this->faceRank);
    }
    if (this->faceEffect) {
        clFaceEffect *faceEffect = this->faceEffect;
        faceEffect->x = x;
        faceEffect->y = y;
        this->faceEffect->scale = 1.4f;
        this->faceEffect->Update(1);
    }
    scale->Step();
    if (scale->Done()) {
        value = scale->Value();
        if (1.2f == value) {
            scale->Set(1.2f, 1.0f, 4);
        } else if (1.0f == value) {
            scale->Set(1.0f, 1.0f, 1);
        }
    }
}

void clFRnkDisp::Draw() {
    if (phase < PHASE_HIDDEN) {
        if (faceEffect) {
            faceEffect->Dummy(1);
        }
    }
}

void clFRnkDisp::Request() {
    if (phase < PHASE_SLIDE_OUT) {
        phase = PHASE_SLIDE_OUT;
    }
}

/* Keep the bus test and the reaction check in the same inline operation. */
static inline unsigned char TestBusFlag(ItemEffectBus *status, unsigned long long mask) {
    unsigned char hit;
    if ((status->mask & mask) == 0) {
        hit = 0;
    } else {
        hit = 1;
    }
    return hit;
}
static inline unsigned char ReactionChanged(ItemEffectBus *status, int reaction) {
    unsigned char changed = TestBusFlag(status, 0x10000ULL);
    if (changed) {
        changed = reaction != -1;
    }
    return changed;
}
extern "C" void clFRnkDisp_UpdateReaction(clFRnkDisp *self) {
    ItemEffectBus *status = self->render->itemBus;
    int reaction = -1;
    if (TestBusFlag(status, 0x800000000ULL)) {
        reaction = 0;
    } else if (status->mask & 0x1000000000ULL) {
        reaction = 4;
    } else if (status->mask & 0x200ULL) {
        reaction = 2;
    } else if (status->mask & 0x80000000000ULL) {
        reaction = 3;
    } else if (status->mask & 0x4000000000000ULL) {
        reaction = 5;
    } else if (status->mask & 0x8000000000000ULL) {
        reaction = 6;
    } else if (status->mask & 0x10000000000000ULL) {
        int n = KartSlot_GetHitFaceVariant(self->render);
        if (n < 0) {
            reaction = 7;
        } else {
            reaction = n + 7;
        }
    } else if (status->mask & 0x100000ULL) {
        reaction = -2;
    } else if (status->mask & 0x200000ULL) {
        reaction = -2;
    } else if (status->mask & 0x400000ULL) {
        reaction = -2;
    }
    unsigned char changed = ReactionChanged(status, reaction);
    if (changed) {
        self->selected = reaction;
    }
    if (reaction == -2) {
        self->state = clFRnkDisp::STATE_RESET;
        self->faceEffect->Hide();
    }
    switch (self->state) {
    case clFRnkDisp::STATE_IDLE:
        if (changed) {
            self->selected = reaction;
            self->x = g_faceRankHudPos[self->hudRow][0];
            self->y = g_faceRankHudPos[self->hudRow][1];
            self->vx = 0.2f * (g_faceRankCenterPos[0] - self->x);
            self->vy = 0.2f * (g_faceRankCenterPos[1] - self->y);
            self->state = clFRnkDisp::STATE_MOVE_IN;
            self->faceEffect->SetMode(self->selected);
        }
        break;
    case clFRnkDisp::STATE_MOVE_IN:
        self->vx *= 0.9f;
        self->vy *= 0.9f;
        self->x += self->vx;
        self->y += self->vy;
        if (self->x >= g_faceRankCenterPos[0]) {
            self->x = g_faceRankCenterPos[0];
            self->y = g_faceRankCenterPos[1];
            self->state = clFRnkDisp::STATE_SHOW;
            self->faceEffect->Force(self->selected);
        }
        break;
    case clFRnkDisp::STATE_SHOW:
        if (changed) {
            self->faceEffect->Request(self->selected);
        }
        if (self->faceEffect->IsIdle() == 1) {
            self->vx = 0.2f * (g_faceRankHudPos[self->hudRow][0] - self->x);
            self->vy = 0.2f * (g_faceRankHudPos[self->hudRow][1] - self->y);
            self->state = clFRnkDisp::STATE_MOVE_BACK;
        }
        break;
    case clFRnkDisp::STATE_MOVE_BACK:
        if (changed) {
            self->vx = 0.2f * (g_faceRankCenterPos[0] - self->x);
            self->vy = 0.2f * (g_faceRankCenterPos[1] - self->y);
            self->state = clFRnkDisp::STATE_MOVE_IN;
        } else {
            self->vx *= 0.9f;
            self->vy *= 0.9f;
            self->x += self->vx;
            self->y += self->vy;
            if (self->x <= g_faceRankHudPos[self->hudRow][0]) {
                self->x = g_faceRankHudPos[self->hudRow][0];
                self->y = g_faceRankHudPos[self->hudRow][1];
                self->state = clFRnkDisp::STATE_RESET;
                self->faceEffect->FadeOut();
            }
        }
        break;
    case clFRnkDisp::STATE_RESET:
        self->x = g_faceRankHudPos[self->hudRow][0];
        self->y = g_faceRankHudPos[self->hudRow][1];
        self->state = clFRnkDisp::STATE_IDLE;
        self->selected = 0;
        break;
    }
}
