/* The face-rank HUD @ 0x8023B318..0x8023C394: clFaceRank (the player's face
 * with the mark shown while leading) and clFRnkDisp, which slides it in and, when the
 * item bus reports a hit or an item reaction, moves it to the centre while
 * clFaceEffect plays that reaction. Built with -inline deferred, so the
 * functions come out in reverse source order: clFRnkDisp::UpdateReaction,
 * the first in .text, is the last function of the file. */
#include "game/types/Vec2.h"
#include "game/types/clFRnkDisp.h"
#include "game/types/ResCtrl.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/types/clFaceRank.h"
#include "game/CounterPop.h"
#include "game/SpriteShowInline.h"

extern "C" const Vec2 g_faceRankHudPos[2] = {
    {64.399994f, 372.8f},
    {64.399994f, 408.2f}
};
/* Where the face moves while a reaction plays; the head of the
 * unit's .sdata2 pool (8 bytes, so a named object there, before the code's
 * literals). */
extern "C" const Vec2 g_faceRankCenterPos = { 320.0f, 100.0f };

clFaceRank::clFaceRank(KartDriver *render_, int layer_)
    : hidden(0), render(render_), layer(layer_), x(0.0f), y(0.0f), variant(render_->slot), texture(RES_CP_FACE_FRAME_RED), photo(-1),
      scale(1.0f) {
    unsigned char special = 0;
    if (g_gameMode == GAMEMODE_VS) {
        special = 1;
    }
    if (FaceEffect_GetRes(&photo, &resource, &texture, render_->slot, render_->chara, special) == 1) {
        if (!special) {
            texture = RES_CP_FACE_FRAME_RED;
        }
        value = FaceEffect_IsEmblemId(resource);
    } else {
        resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        texture = FaceEffect_GetEmblemRes(render_->slot);
        if (!special) {
            texture = RES_CP_FACE_FRAME_RED;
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
        SpriteHandle_Hide(sprites[i]);
    }
}

clFaceRank::~clFaceRank() {
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

/* Places the face panel: the card photo if there is one, the frame, the
 * face or emblem (larger without a photo, 10 higher over a photo when it is
 * not an emblem) and, outside time attack, the crown over first place. */
void clFaceRank::Draw() {
    if (hidden == 1) {
        return;
    }
    float sy;
    float sx = this->scale * (1.4f * g_faceIconScaleX);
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
    float width = 310.0f / (450.0f / 1.4f) * this->scale;
    float scale = this->scale;
    SpriteHandle_SetPos(sprites[2], x, y);
    SpriteHandle_SetScale(sprites[2], width, 1.4f * 380.0f / 545.0f * scale);
    SpriteHandle_Show(sprites[2]);
    int offset = 0;
    float size = this->scale;
    if (photo < 0) {
        size *= 1.4f;
    } else if (value == 0) {
        offset = -10;
    }
    SpriteHandle_SetPos(sprites[1], x, y + offset);
    SpriteHandle_SetScale(sprites[1], size, size);
    SpriteHandle_Show(sprites[1]);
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
    : layer(layer_), phase(PHASE_WAIT), hudRow(1), faceRank(0), faceEffect(0), slide(new clFloatCounter),
      scale(new clFloatCounter), render(0), state(STATE_IDLE), selected(0), x(0.0f), y(0.0f), vx(0.0f), vy(0.0f) {
    PreloadResource(RES_CP_SWIRL);
    PreloadResource(RES_CP_SPLASH);
    PreloadResource(RES_CP_DROP);
    slide->Set(440.0f, 0.0f, 7);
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

inline void clFaceRank::HideFaceRank() {
    hidden = 1;
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_Hide(sprites[i]);
    }
}
/* The player's face with the rank in the HUD: slides in during the countdown,
 * pops at "GO". A slide-out just hides it at once (the slide set for it is
 * never shown). */
void clFRnkDisp::Update() {
    switch (phase) {
    case PHASE_WAIT:
        if (g_countdownPhase <= 3) {
            phase = PHASE_SLIDE_IN;
        }
        break;
    case PHASE_SLIDE_IN:
        slide->Step();
        if (slide->Done()) {
            phase = PHASE_READY;
            slide->Set(0.0f, 0.0f, 1);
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
        this->faceRank->HideFaceRank();
        phase = PHASE_HIDDEN;
        this->x = g_faceRankHudPos[hudRow].x;
        this->y = g_faceRankHudPos[hudRow].y;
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
            slide->Set(0.0f, 440.0f, 7);
        }
    }
    float value = slide->Value();
    float x;
    float y = g_faceRankHudPos[hudRow].y;
    x = g_faceRankHudPos[hudRow].x - value;
    UpdateReaction();
    if (state != STATE_IDLE) {
        value = slide->Value();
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
    ScaleCounter_ContinuePop(scale);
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
#include "game/ItemEffectBusPrivate.h"

/* Whether an item struck the kart and set a reaction. */
inline unsigned char ItemEffectBus::ReactionChanged(int reaction) {
    unsigned char changed = HasFlag(ITEMFX_ITEM_STRUCK);
    if (changed) {
        changed = reaction != -1;
    }
    return changed;
}
/* When the player is newly struck by a face item (graffiti, Wario's nose,
 * pie, pump, Waluigi missile, giant pencil, mask) the face flies to the
 * middle of the screen (g_faceRankCenterPos), plays that reaction and flies
 * back; another hit on the way back sends it in again. A rain, thunder or
 * snow cloud cancels the reaction and hides the face effect. */
void clFRnkDisp::UpdateReaction() {
    ItemEffectBus *status = render->itemBus;
    int reaction = clFaceEffect::FACEMARK_NONE;
    if (status->HasFlag(ITEMFX_RAKUGAKI)) {
        reaction = clFaceEffect::FACEMARK_PEN;
    } else if (status->HasFlag(ITEMFX_HANAKUSO)) {
        reaction = clFaceEffect::FACEMARK_WARIO;
    } else if (status->HasFlag(ITEMFX_PIE)) {
        reaction = clFaceEffect::FACEMARK_PIE;
    } else if (status->HasFlag(ITEMFX_PUMP_HIT)) {
        reaction = clFaceEffect::FACEMARK_PUMP;
    } else if (status->HasFlag(ITEMFX_HIGE_MISSILE)) {
        reaction = clFaceEffect::FACEMARK_WALUIGI;
    } else if (status->HasFlag(ITEMFX_DODEKA_ENPITU)) {
        reaction = clFaceEffect::FACEMARK_PENCIL;
    } else if (status->HasFlag(ITEMFX_KAMEN)) {
        int n = render->GetMaskVariant();
        if (n < 0) {
            reaction = clFaceEffect::FACEMARK_MASK;
        } else {
            reaction = n + clFaceEffect::FACEMARK_MASK;
        }
    } else if (status->HasFlag(ITEMFX_AMA_GUMO)) {
        reaction = -2;
    } else if (status->HasFlag(ITEMFX_RAI_UN)) {
        reaction = -2;
    } else if (status->HasFlag(ITEMFX_YUKI_GUMO)) {
        reaction = -2;
    }
    unsigned char changed = status->ReactionChanged(reaction);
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
            x = g_faceRankHudPos[hudRow].x;
            y = g_faceRankHudPos[hudRow].y;
            vx = 0.2f * (g_faceRankCenterPos.x - x);
            vy = 0.2f * (g_faceRankCenterPos.y - y);
            state = STATE_MOVE_IN;
            faceEffect->SetMode(selected);
        }
        break;
    case STATE_MOVE_IN:
        vx *= 0.9f;
        vy *= 0.9f;
        x += vx;
        y += vy;
        if (x >= g_faceRankCenterPos.x) {
            x = g_faceRankCenterPos.x;
            y = g_faceRankCenterPos.y;
            state = STATE_SHOW;
            faceEffect->Force(selected);
        }
        break;
    case STATE_SHOW:
        if (changed) {
            faceEffect->Request(selected);
        }
        if (faceEffect->IsIdle() == 1) {
            vx = 0.2f * (g_faceRankHudPos[hudRow].x - x);
            vy = 0.2f * (g_faceRankHudPos[hudRow].y - y);
            state = STATE_MOVE_BACK;
        }
        break;
    case STATE_MOVE_BACK:
        if (changed) {
            vx = 0.2f * (g_faceRankCenterPos.x - x);
            vy = 0.2f * (g_faceRankCenterPos.y - y);
            state = STATE_MOVE_IN;
        } else {
            vx *= 0.9f;
            vy *= 0.9f;
            x += vx;
            y += vy;
            if (x <= g_faceRankHudPos[hudRow].x) {
                x = g_faceRankHudPos[hudRow].x;
                y = g_faceRankHudPos[hudRow].y;
                state = STATE_RESET;
                faceEffect->FadeOut();
            }
        }
        break;
    case STATE_RESET:
        x = g_faceRankHudPos[hudRow].x;
        y = g_faceRankHudPos[hudRow].y;
        state = STATE_IDLE;
        selected = 0;
        break;
    }
}
