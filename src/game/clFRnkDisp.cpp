/* The face-rank HUD @ 0x8023B318..0x8023C394: clFaceRank (the player's face
 * with the mark shown while leading) and clFRnkDisp, which slides it in and, when the
 * item bus reports a hit or an item reaction, moves it to the centre while
 * clFaceEffect plays that reaction. Built with -inline deferred, so the
 * functions come out in reverse source order: clFRnkDisp::UpdateReaction,
 * the first in .text, is the last function of the file. */
#include "game/ItemEffectFlags.h"
#include "game/types/clFRnkDisp.h"
#include "game/types/ResCtrl.h"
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
    PreloadResource(RES_CP_CROWN);
    PreloadResource(texture);
    ResCtrl res;
    res.Clear();
    res.resId = photo;
    sprites[0] = res.CreateHandle(layer);
    if (photo < 0) {
        res.Clear();
        res.resId = resource;
        sprites[1] = res.CreateHandle(layer);
        res.Clear();
        res.resId = texture;
        sprites[2] = res.CreateHandle(layer);
    } else {
        res.Clear();
        res.resId = texture;
        sprites[2] = res.CreateHandle(layer);
        res.Clear();
        res.resId = resource;
        sprites[1] = res.CreateHandle(layer);
    }
    res.Clear();
    res.resId = RES_CP_CROWN;
    sprites[3] = res.CreateHandle(layer);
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

void clFaceRank::Draw() {
    if (hidden == 1) {
        return;
    }
    float sy;
    float sx;
    sx = this->scale * (1.4f * g_faceIconScaleX);
    sy = this->scale * (1.4f * g_faceIconScaleY);
    unsigned char active = 0;
    if (photo != -1) {
        SpriteHandle_SetPos(sprites[0], x, y);
        SpriteHandle_SetScale(sprites[0], sx, sy);
        SpriteHandle_SetCornerAlpha(sprites[0], 255);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(sprites[0], active);
    SpriteHandle_RecomputeCull(sprites[0]);
    float width = 0.9644444f * this->scale;
    float scale = this->scale;
    SpriteHandle_SetPos(sprites[2], x, y);
    SpriteHandle_SetScale(sprites[2], width, 0.9761468f * scale);
    SpriteHandle_SetActiveFlag(sprites[2], 1);
    SpriteHandle_RecomputeCull(sprites[2]);
    int offset = 0;
    float size = this->scale;
    if (photo < 0) {
        size *= 1.4f;
    } else if (value == 0) {
        offset = -10;
    }
    SpriteHandle_SetPos(sprites[1], x, y + offset);
    SpriteHandle_SetScale(sprites[1], size, size);
    SpriteHandle_SetActiveFlag(sprites[1], 1);
    SpriteHandle_RecomputeCull(sprites[1]);
    active = 0;
    if (g_gameMode != GAMEMODE_TA && render->rank == 0) {
        SpriteHandle_SetPos(sprites[3], x, y - 57.7f);
        SpriteHandle_SetScale(sprites[3], this->scale, this->scale);
        active = 1;
    }
    SpriteHandle_SetActiveFlag(sprites[3], active);
    SpriteHandle_RecomputeCull(sprites[3]);
}

clFRnkDisp::clFRnkDisp(int layer_)
    : layer(layer_), phase(PHASE_WAIT), hudRow(1), faceRank(0), faceEffect(0), fade(new clFloatCounter),
      scale(new clFloatCounter), render(0), state(STATE_IDLE), selected(0), x(0.0f), y(0.0f), vx(0.0f), vy(0.0f) {
    PreloadResource(RES_CP_SWIRL);
    PreloadResource(RES_CP_SPLASH);
    PreloadResource(RES_CP_DROP);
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
    UpdateReaction();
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
        this->faceRank->Draw();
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

void clFRnkDisp::Start(int delay) {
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
    unsigned char changed = TestBusFlag(status, ITEMFX_ITEM_STRUCK);
    if (changed) {
        changed = reaction != -1;
    }
    return changed;
}
void clFRnkDisp::UpdateReaction() {
    ItemEffectBus *status = render->itemBus;
    int reaction = clFaceEffect::FACEMARK_NONE;
    if (TestBusFlag(status, ITEMFX_RAKUGAKI)) {
        reaction = clFaceEffect::FACEMARK_PEN;
    } else if (status->mask & ITEMFX_HANAKUSO) {
        reaction = clFaceEffect::FACEMARK_WARIO;
    } else if (status->mask & ITEMFX_PIE) {
        reaction = clFaceEffect::FACEMARK_PIE;
    } else if (status->mask & ITEMFX_PUMP_HIT) {
        reaction = clFaceEffect::FACEMARK_PUMP;
    } else if (status->mask & ITEMFX_HIGE_MISSILE) {
        reaction = clFaceEffect::FACEMARK_WALUIGI;
    } else if (status->mask & ITEMFX_DODEKA_ENPITU) {
        reaction = clFaceEffect::FACEMARK_PENCIL;
    } else if (status->mask & ITEMFX_KAMEN) {
        int n = render->GetHitFaceVariant();
        if (n < 0) {
            reaction = clFaceEffect::FACEMARK_MASK;
        } else {
            reaction = n + clFaceEffect::FACEMARK_MASK;
        }
    } else if (status->mask & ITEMFX_AMA_GUMO) {
        reaction = -2;
    } else if (status->mask & ITEMFX_RAI_UN) {
        reaction = -2;
    } else if (status->mask & ITEMFX_YUKI_GUMO) {
        reaction = -2;
    }
    unsigned char changed = ReactionChanged(status, reaction);
    if (changed) {
        selected = reaction;
    }
    if (reaction == -2) {
        state = STATE_RESET;
        faceEffect->Hide();
    }
    switch (state) {
    case STATE_IDLE:
        if (changed) {
            selected = reaction;
            x = g_faceRankHudPos[hudRow][0];
            y = g_faceRankHudPos[hudRow][1];
            vx = 0.2f * (g_faceRankCenterPos[0] - x);
            vy = 0.2f * (g_faceRankCenterPos[1] - y);
            state = STATE_MOVE_IN;
            faceEffect->SetMode(selected);
        }
        break;
    case STATE_MOVE_IN:
        vx *= 0.9f;
        vy *= 0.9f;
        x += vx;
        y += vy;
        if (x >= g_faceRankCenterPos[0]) {
            x = g_faceRankCenterPos[0];
            y = g_faceRankCenterPos[1];
            state = STATE_SHOW;
            faceEffect->Force(selected);
        }
        break;
    case STATE_SHOW:
        if (changed) {
            faceEffect->Request(selected);
        }
        if (faceEffect->IsIdle() == 1) {
            vx = 0.2f * (g_faceRankHudPos[hudRow][0] - x);
            vy = 0.2f * (g_faceRankHudPos[hudRow][1] - y);
            state = STATE_MOVE_BACK;
        }
        break;
    case STATE_MOVE_BACK:
        if (changed) {
            vx = 0.2f * (g_faceRankCenterPos[0] - x);
            vy = 0.2f * (g_faceRankCenterPos[1] - y);
            state = STATE_MOVE_IN;
        } else {
            vx *= 0.9f;
            vy *= 0.9f;
            x += vx;
            y += vy;
            if (x <= g_faceRankHudPos[hudRow][0]) {
                x = g_faceRankHudPos[hudRow][0];
                y = g_faceRankHudPos[hudRow][1];
                state = STATE_RESET;
                faceEffect->FadeOut();
            }
        }
        break;
    case STATE_RESET:
        x = g_faceRankHudPos[hudRow][0];
        y = g_faceRankHudPos[hudRow][1];
        state = STATE_IDLE;
        selected = 0;
        break;
    }
}
