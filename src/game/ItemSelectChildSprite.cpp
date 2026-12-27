#include "game/mapeffect/WeatherSystem.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/ItemSelectChildSprite.h"
#include "game/KartChoiceOwnerPrivate.h"
#include "game/clGame.h"

/* Item roulette child sprite (0x8023DCEC..0x8023EF38). */

extern "C" {
#include "game/clFloatCntScheduler.h"
#include "game/ItemTables.h"
}
#define SPRITEHANDLE_ALPHA_INT
#define SPRITEHANDLE_RGB_INT
#include "game/SpriteHandle.h"

/* Original shared animation curves and child layout pool at 0x803E5878. */
extern const float childScales[3] = {1.0f, 0.7f, 0.9f};
extern const float childCurves[18][7][2] = {
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667f}, {1000.0f, 66.66667f}, {2000.0f, 66.66667f}, {3000.0f, 66.66667f}, {4000.0f, 66.66667f}, {5000.0f, 66.66667f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}},
    {{0.0f, 0.0f}, {500.0f, 83.333336f}, {1000.0f, 83.333336f}, {2000.0f, 83.333336f}, {3000.0f, 83.333336f}, {4000.0f, 83.333336f}, {5000.0f, 83.333336f}}
};
extern const float childOrigins[4][2] = {{162.0f, 40.0f}, {260.0f, 40.0f}, {162.0f, 40.0f}, {147.0f, 40.0f}};
extern const float childEffectPositions[2][2] = {{0.0f, -8.5f}, {0.0f, 11.5f}};
extern const float childOffsets[4] = {0.0f, 0.0f, 0.0f, 0.0f};
extern const char childIntCounterName[] = "clIntCounter";
extern const char childCounterInterfaceName[] = "clCounterInterface";
extern const char childFloatCounterName[] = "clFloatCounter";
static inline void DrawEffect(ItemSelectChildSprite *self, int active) {
    ItemSelectChildEffect *effect = self->effect;
    float sx = effect->scale;
    float sy = effect->scale * Tween_GetValue(effect->fade.get());
    float shift = effect->scale * (1.0f - Tween_GetValue(effect->fade.get()));
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetPos(effect->handles[i], effect->scale * childEffectPositions[i][0] + effect->x,
                            shift * childEffectPositions[i][1] +
                                (effect->scale * childEffectPositions[i][1] + effect->y));
        SpriteHandle_SetScale(effect->handles[i], sx, sy);
        SpriteHandle_SetActiveFlag(effect->handles[i], active);
        SpriteHandle_RecomputeCull(effect->handles[i]);
    }
    effect->fade->Step();
    if (1.0f == Tween_GetValue(effect->fade.get()))
        effect->active = 0;
    else
        effect->active = 1;
}
static inline void DrawOverlay(ItemSelectChildSprite *self, int active) {
    ItemSelectChildOverlay *overlay;
    int pulse;
    overlay = self->overlay;
    float scale = overlay->scale * Tween_GetValue(overlay->fade.get());
    SpriteHandle_SetPos(overlay->handles[0], overlay->x, overlay->y);
    SpriteHandle_SetScale(overlay->handles[0], scale, scale);
    SpriteHandle_SetCornerAlpha(overlay->handles[0], (unsigned char)overlay->alpha->Value());
    SpriteHandle_SetActiveFlag(overlay->handles[0], active);
    SpriteHandle_RecomputeCull(overlay->handles[0]);
    pulse = 0;
    if (1.0f == Tween_GetValue(overlay->fade.get())) pulse = active;
    SpriteHandle_SetPos(overlay->handles[1], overlay->x, overlay->y);
    SpriteHandle_SetScale(overlay->handles[1], scale, scale);
    SpriteHandle_SetCornerAlpha(overlay->handles[1], (unsigned char)overlay->pulse->Value());
    SpriteHandle_SetActiveFlag(overlay->handles[1], pulse);
    SpriteHandle_RecomputeCull(overlay->handles[1]);
    overlay->fade->Step();
    overlay->alpha->Step();
    overlay->pulse->Step();
    if (overlay->pulse->Done()) {
        if (overlay->pulse->Value() == 255)
            overlay->pulse->Set(255, 0, 5);
        else
            overlay->pulse->Set(0, 255, 5);
    }
}
/* (y, x) and the copies through px/py keep the stores in the original
 * order; plain `item->x = x` does not match. */
static inline void SetItemPos(ItemAliasSprite *item, float y, float x) {
    float px;
    float py;
    px = x;
    py = y;
    item->x = px;
    item->y = py;
}
static inline void SetItemScale(ItemAliasSprite *item, float scale) {
    item->scaleX = scale;
    item->scaleY = scale;
}
static inline void SetPartPos(ItemSelectChildEffect *part, float y, float x) {
    float px;
    float py;
    px = x;
    py = y;
    part->x = px;
    part->y = py;
}
static inline void SetPartPos(ItemSelectChildOverlay *part, float y, float x) {
    float px;
    float py;
    px = x;
    py = y;
    part->x = px;
    part->y = py;
}
void ItemSelectChildSprite::ApplyLayout(int active) {
    ResCtrl rc;
    float scale;
    float x;
    float y;
    y = this->baseY - this->y;
    scale = this->scale;
    x = this->x;
    scale += Tween_GetValue(this->fade);
    SetItemPos(this->item, y + (childOffsets[3] + childOrigins[this->variant][1]),
               x + (childOffsets[2] + childOrigins[this->variant][0]));
    SetItemScale(this->item, scale);
    this->item->color = this->color;
    this->item->active = active;
    if ((unsigned char)active) this->item->Draw();
    SetPartPos(this->effect, y + (childOffsets[1] + childOrigins[this->variant][1]),
               x + (childOffsets[0] + childOrigins[this->variant][0]));
    this->effect->scale = scale;
    DrawEffect(this, active);
    SpriteHandle_SetPos(this->handle, x + (childOffsets[0] + childOrigins[this->variant][0]),
                        y + (childOffsets[1] + childOrigins[this->variant][1]));
    SpriteHandle_SetScale(this->handle, scale, scale);
    SpriteHandle_SetActiveFlag(this->handle, active);
    SpriteHandle_RecomputeCull(this->handle);
    SetPartPos(this->overlay, y + (childOffsets[1] + childOrigins[this->variant][1]),
               x + (childOffsets[0] + childOrigins[this->variant][0]));
    this->overlay->scale = scale;
    DrawOverlay(this, active);
}

/* Expanded inside ItemSelectChildSprite::Update; the stand-alone copy is emitted
 * here (its 2.0f sits second in the float pool) and dropped by the linker. */
static void Overlay_SetEnabled(ItemSelectChildOverlay *overlay, unsigned char enabled) {
    if (!overlay->active && enabled) {
        overlay->active = 1;
        Tween_Set(overlay->fade.get(), 10, 2.0f, 1.0f);
        overlay->alpha->Set(0, 255, 10);
    } else if (overlay->active && !enabled) {
        overlay->active = 0;
        Tween_Set(overlay->fade.get(), 10, 1.0f, 0.0f);
    }
}
void ItemSelectChildSprite::OnItemDecided() {
    this->countdown = 30;
    float value = Tween_GetValue(this->fade);
    Tween_Set(this->fade, 10, value, 0.0f);
}
void ItemSelectChildSprite::OnRouletteStart() {
    this->countdown = 10;
    float value = Tween_GetValue(this->fade);
    Tween_Set(this->fade, 5, value, 0.8f);
}
void ItemSelectChildSprite::SetItem(int item, unsigned char changed) {
    if (!((item > 0 && item < 0x115) || (item > 0x115 && item < 0x130))) {
        ItemSelectChildEffect *effect = this->effect;
        if (effect->active) {
            float value = Tween_GetValue(effect->fade.get());
            if (1.0f == value || 0.0f == value) Tween_Set(effect->fade.get(), 5, 0.0f, 1.0f);
        }
    } else {
        if (changed) {
            this->phase = 1;
            this->timer->Set(0, 25, 25);
        }
        ItemSelectChildEffect *effect = this->effect;
        if (effect->active != 1) {
            float value = Tween_GetValue(effect->fade.get());
            if (1.0f == value || 0.0f == value) Tween_Set(effect->fade.get(), 5, 1.0f, 0.0f);
        }
        this->item->SetItem(item);
    }
}
void ItemSelectChildSprite::Draw() {
    ItemAliasSprite_Render(this->item);
    SpriteHandle_DrawSingleLayer(3);
}

static inline unsigned char HasOverlayFlag(ItemEffectBus *status) {
    if ((status->mask & 0x40000000ULL) == 0) return 0;
    return 1;
}
void ItemSelectChildSprite::Update(int active) {
    switch (this->state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            this->state = STATE_SLIDE_IN;
            SpriteHandle_SetActiveFlag(this->handle, 1);
            SpriteHandle_RecomputeCull(this->handle);
        }
        break;
    case STATE_SLIDE_IN:
        this->y = Tween_GetValue(this->slide.get());
        this->slide->Step();
        if (this->slide->Done()) {
            this->state = STATE_READY;
            this->y = 0.0f;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            this->state = STATE_POP_GROW;
            Tween_Set(this->slide.get(), 4, 1.0f, 1.2f);
        }
        break;
    case STATE_POP_GROW:
        this->scale = Tween_GetValue(this->slide.get());
        this->slide->Step();
        if (this->slide->Done()) {
            this->state = STATE_POP_SHRINK;
            Tween_Set(this->slide.get(), 4, 1.2f, 1.0f);
            this->scale = 1.2f;
        }
        break;
    case STATE_POP_SHRINK:
        this->scale = Tween_GetValue(this->slide.get());
        this->slide->Step();
        if (this->slide->Done()) {
            this->state = STATE_SHOWN;
            this->scale = 1.0f;
        }
        break;
    case STATE_SHOWN:
        if (g_raceEnded) {
            this->state = STATE_SLIDE_OUT;
            Tween_Set(this->slide.get(), 7, 0.0f, 220.0f);
        }
        break;
    case STATE_SLIDE_OUT:
        this->y = Tween_GetValue(this->slide.get());
        this->slide->Step();
        if (this->slide->Done()) {
            this->state = STATE_HIDDEN;
            this->y = 220.0f;
        }
        break;
    case STATE_HIDDEN: return;
    default: return;
    }
    if (this->phase != 0) {
        int value = this->timer->Value();
        if (value <= 5)
            this->color = 0x7f7f7fff;
        else {
            if (value == 6 && this->mode) SoundMgr_PlaySE(0x4e);
            this->color = -1;
        }
        this->timer->Step();
        if (this->timer->Done()) {
            ++this->phase;
            if (this->phase > 3) {
                this->phase = 0;
                this->timer->Set(0, 0, 1);
            } else
                this->timer->frame = 0;
        }
    }
    if (this->countdown >= 10 && this->countdown <= 20) {
        this->fade->Step();
        if (this->countdown == 14) Tween_Set(this->fade, 5, 0.8f, 0.4f);
        if (++this->countdown >= 20) this->countdown = 1;
    }
    if (this->countdown >= 30 && this->countdown <= 40) {
        this->fade->Step();
        if (++this->countdown >= 40) this->countdown = 0;
    }
    ItemSelectChildOverlay *overlay;
    unsigned char enabled = 0;
    clCarObject *car = GetPlayerCarObject();
    if (car) {
        ItemEffectBus *status = car->GetDriver()->itemBus;
        if (status && HasOverlayFlag(status) == 1) enabled = 1;
    }
    overlay = this->overlay;
    Overlay_SetEnabled(overlay, enabled);
    this->ApplyLayout(active);
}

inline ItemSelectChildOverlay::~ItemSelectChildOverlay() {
    for (int i = 0; i < 2; ++i) SpriteHandle_Destroy(handles[i]);
    ReleaseResource(0x13b7);
}
ItemSelectChildSprite::~ItemSelectChildSprite() {
    SpriteHandle_Destroy(handle);
    for (int i = 0; i < 3; ++i) ReleaseResource(Item_GetIconSprite(g_roundItemChoices[i], 0));
    delete overlay;
    delete effect;
    delete item;
    delete fade;
}

inline ItemSelectChildEffect::ItemSelectChildEffect()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)) {
    Tween_Set(fade.get(), 1, 1.0f, 1.0f);
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0xb4f;
    handles[0] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.resId = 0xb50;
    handles[1] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}
inline ItemSelectChildOverlay::ItemSelectChildOverlay()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)), alpha(new clIntCounter),
      pulse(new clIntCounter) {
    PreloadResource(0x13b7);
    Tween_Set(fade.get(), 1, 0.0f, 0.0f);
    alpha->Set(0, 0, 1);
    pulse->Set(0, 255, 5);
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0x13b7;
    handles[0] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.mode = 3;
    handles[1] = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}
ItemSelectChildSprite::ItemSelectChildSprite(int mode_)
    : item(0), effect(0), overlay(0), slide(new clFloatCounter(0.0f)), timer(new clIntCounter) {
    state = STATE_WAIT;
    phase = 0;
    y = 220.0f;
    scale = 1.0f;
    color = -1;
    handle = -1;
    x = 0.0f;
    baseY = 0.0f;
    PreloadResource(0xb4e);
    PreloadResource(0xb4f);
    PreloadResource(0xb50);
    for (int i = 0; i < 3; ++i) PreloadResource(Item_GetIconSprite(g_roundItemChoices[i], 0));
    Tween_Set(slide.get(), 7, 220.0f, 0.0f);
    mode = mode_;
    countdown = 0;
    fade = new clFloatCounter(0.0f);
    item = new ItemAliasSprite(1, 3);
    effect = new ItemSelectChildEffect;
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId = 0xb4e;
    handle = SpriteHandle_CreateDefault(&rc, 3);
    SpriteHandle_SetActiveFlag(handle, 0);
    SpriteHandle_RecomputeCull(handle);
    overlay = new ItemSelectChildOverlay;
    variant = g_gameMode;
    if (g_cupId == CUP_DN_CHALLENGE) variant = 3;
}
