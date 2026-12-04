#include "game/ItemSelectChildSprite.h"
#include "game/KartChoiceOwnerPrivate.h"

/* Item roulette child sprite (0x8023DCEC..0x8023EF38). */

extern "C" {
int TweenI_GetValue(clCounterInterface *);
extern unsigned char g_raceEnded;
void SoundMgr_PlaySE(int);
void ItemSelectChildSprite_ApplyLayout(ItemSelectChildSprite *, int);
extern unsigned char g_roundItemChoices[3];
int Item_GetDescriptorField0(int, void *);
void ReleaseResource(int);
extern int g_gameMode, g_cupId;
void PreloadResource(int);
}

/* Original shared animation curves and child layout pool at 0x803E5878. */
extern const float childScales[3] = {1.0f, 0.7f, 0.9f};
extern const float childCurves[18][7][2] = {
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 66.66667175292969f}, {1000.0f, 66.66667175292969f}, {2000.0f, 66.66667175292969f}, {3000.0f, 66.66667175292969f}, {4000.0f, 66.66667175292969f}, {5000.0f, 66.66667175292969f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}},
    {{0.0f, 0.0f}, {500.0f, 83.33333587646484f}, {1000.0f, 83.33333587646484f}, {2000.0f, 83.33333587646484f}, {3000.0f, 83.33333587646484f}, {4000.0f, 83.33333587646484f}, {5000.0f, 83.33333587646484f}}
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
    float sy = effect->scale * Tween_GetValue(effect->fade.p);
    float shift = effect->scale * (1.0f - Tween_GetValue(effect->fade.p));
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetPos(effect->handles[i],
            effect->scale * childEffectPositions[i][0] + effect->x,
            shift * childEffectPositions[i][1] +
                (effect->scale * childEffectPositions[i][1] + effect->y));
        SpriteHandle_SetScale(effect->handles[i], sx, sy);
        SpriteHandle_SetActiveFlag(effect->handles[i], active);
        SpriteHandle_RecomputeCull(effect->handles[i]);
    }
    effect->fade.p->Step();
    if (1.0f == Tween_GetValue(effect->fade.p)) effect->active = 0;
    else effect->active = 1;
}
static inline void DrawOverlay(ItemSelectChildSprite *self, int active) {
    ItemSelectChildOverlay *overlay;
    int pulse;
    overlay = self->overlay;
    float scale = overlay->scale * Tween_GetValue(overlay->fade.p);
    SpriteHandle_SetPos(overlay->handles[0], overlay->x, overlay->y);
    SpriteHandle_SetScale(overlay->handles[0], scale, scale);
    SpriteHandle_SetCornerAlpha(overlay->handles[0], (unsigned char)TweenI_GetValue(overlay->alpha.p));
    SpriteHandle_SetActiveFlag(overlay->handles[0], active);
    SpriteHandle_RecomputeCull(overlay->handles[0]);
    pulse = 0;
    if (1.0f == Tween_GetValue(overlay->fade.p)) pulse = active;
    SpriteHandle_SetPos(overlay->handles[1], overlay->x, overlay->y);
    SpriteHandle_SetScale(overlay->handles[1], scale, scale);
    SpriteHandle_SetCornerAlpha(overlay->handles[1], (unsigned char)TweenI_GetValue(overlay->pulse.p));
    SpriteHandle_SetActiveFlag(overlay->handles[1], pulse);
    SpriteHandle_RecomputeCull(overlay->handles[1]);
    overlay->fade.p->Step();
    overlay->alpha.p->Step();
    overlay->pulse.p->Step();
    if (overlay->pulse.p->Done()) {
        if (TweenI_GetValue(overlay->pulse.p) == 255) TweenI_Set(overlay->pulse.p, 255, 0, 5);
        else TweenI_Set(overlay->pulse.p, 0, 255, 5);
    }
}
static inline void SetItemPos(ItemAliasSprite *item, float y, float x) {
    float px; float py;
    px = x; py = y;
    item->x=px; item->y=py;
}
static inline void SetItemScale(ItemAliasSprite *item, float scale) { item->scaleX=scale; item->scaleY=scale; }
static inline void SetPartPos(ItemSelectChildEffect *part, float y, float x) {
    float px; float py;
    px = x; py = y;
    part->x=px; part->y=py;
}
static inline void SetPartPos(ItemSelectChildOverlay *part, float y, float x) {
    float px; float py;
    px = x; py = y;
    part->x=px; part->y=py;
}
extern "C" void ItemSelectChildSprite_ApplyLayout(ItemSelectChildSprite *self, int active) {
    ResCtrl rc;
    float scale;
    float x;
    float y;
    y = self->baseY - self->y;
    scale = self->scale;
    x = self->x;
    scale += Tween_GetValue(self->fade);
    SetItemPos(self->item, y + (childOffsets[3] + childOrigins[self->variant][1]),
        x + (childOffsets[2] + childOrigins[self->variant][0]));
    SetItemScale(self->item, scale);
    self->item->color = self->color;
    self->item->active = active;
    if ((unsigned char)active) self->item->Draw();
    SetPartPos(self->effect, y + (childOffsets[1] + childOrigins[self->variant][1]),
        x + (childOffsets[0] + childOrigins[self->variant][0]));
    self->effect->scale = scale;
    DrawEffect(self, active);
    SpriteHandle_SetPos(self->handle,
        x + (childOffsets[0] + childOrigins[self->variant][0]),
        y + (childOffsets[1] + childOrigins[self->variant][1]));
    SpriteHandle_SetScale(self->handle, scale, scale);
    SpriteHandle_SetActiveFlag(self->handle, active);
    SpriteHandle_RecomputeCull(self->handle);
    SetPartPos(self->overlay, y + (childOffsets[1] + childOrigins[self->variant][1]),
        x + (childOffsets[0] + childOrigins[self->variant][0]));
    self->overlay->scale = scale;
    DrawOverlay(self, active);
}

/* Expanded inside ItemSelectChildSprite_Update; the stand-alone copy is emitted
 * here (its 2.0f sits second in the float pool) and dropped by the linker. */
static void Overlay_SetEnabled(ItemSelectChildOverlay *overlay, unsigned char enabled) {
    if (!overlay->active && enabled) {
        overlay->active = 1;
        Tween_Set(overlay->fade.p, 10, 2.0f, 1.0f);
        TweenI_Set(overlay->alpha.p, 0, 255, 10);
    } else if (overlay->active && !enabled) {
        overlay->active = 0;
        Tween_Set(overlay->fade.p, 10, 1.0f, 0.0f);
    }
}
extern "C" void ItemSelectChildSprite_OnItemDecided(ItemSelectChildSprite *self) {
    self->countdown = 30;
    float value = Tween_GetValue(self->fade);
    Tween_Set(self->fade, 10, value, 0.0f);
}
extern "C" void ItemSelectChildSprite_OnRouletteStart(ItemSelectChildSprite *self) {
    self->countdown = 10;
    float value = Tween_GetValue(self->fade);
    Tween_Set(self->fade, 5, value, 0.8f);
}
extern "C" void ItemSelectChildSprite_SetItem(ItemSelectChildSprite *self, int item, unsigned char changed) {
    if (!((item > 0 && item < 0x115) || (item > 0x115 && item < 0x130))) {
        ItemSelectChildEffect *effect = self->effect;
        if (effect->active) {
            float value = Tween_GetValue(effect->fade.p);
            if (1.0f == value || 0.0f == value)
                Tween_Set(effect->fade.p, 5, 0.0f, 1.0f);
        }
    } else {
        if (changed) {
            self->phase = 1;
            TweenI_Set(self->timer.p, 0, 25, 25);
        }
        ItemSelectChildEffect *effect = self->effect;
        if (effect->active != 1) {
            float value = Tween_GetValue(effect->fade.p);
            if (1.0f == value || 0.0f == value)
                Tween_Set(effect->fade.p, 5, 1.0f, 0.0f);
        }
        ItemAliasSprite_SetItem(self->item, item);
    }
}
extern "C" void ItemSelectChildSprite_Draw(ItemSelectChildSprite *self) {
    ItemAliasSprite_Render(self->item);
    SpriteHandle_DrawSingleLayer(3);
}

static inline unsigned char HasOverlayFlag(ItemEffectBus *status) {
    if ((status->mask & 0x40000000ULL) == 0) return 0;
    return 1;
}
extern "C" void ItemSelectChildSprite_Update(ItemSelectChildSprite *self, int active) {
    switch (self->state) {
    case -1:
        if (g_countdownPhase < 4) {
            self->state = 0;
            SpriteHandle_SetActiveFlag(self->handle, 1);
            SpriteHandle_RecomputeCull(self->handle);
        }
        break;
    case 0:
        self->y = Tween_GetValue(self->slide.p);
        self->slide.p->Step();
        if (self->slide.p->Done()) {
            self->state = 1;
            self->y = 0.0f;
        }
        break;
    case 1:
        if (g_countdownPhase <= 2) {
            self->state = 2;
            Tween_Set(self->slide.p, 4, 1.0f, 1.2f);
        }
        break;
    case 2:
        self->scale = Tween_GetValue(self->slide.p);
        self->slide.p->Step();
        if (self->slide.p->Done()) {
            self->state = 3;
            Tween_Set(self->slide.p, 4, 1.2f, 1.0f);
            self->scale = 1.2f;
        }
        break;
    case 3:
        self->scale = Tween_GetValue(self->slide.p);
        self->slide.p->Step();
        if (self->slide.p->Done()) {
            self->state = 4;
            self->scale = 1.0f;
        }
        break;
    case 4:
        if (g_raceEnded) {
            self->state = 5;
            Tween_Set(self->slide.p, 7, 0.0f, 220.0f);
        }
        break;
    case 5:
        self->y = Tween_GetValue(self->slide.p);
        self->slide.p->Step();
        if (self->slide.p->Done()) {
            self->state = 6;
            self->y = 220.0f;
        }
        break;
    case 6: return;
    default: return;
    }
    if (self->phase != 0) {
        int value = TweenI_GetValue(self->timer.p);
        if (value <= 5) self->color = 0x7f7f7fff;
        else {
            if (value == 6 && self->mode) SoundMgr_PlaySE(0x4e);
            self->color = -1;
        }
        self->timer.p->Step();
        if (self->timer.p->Done()) {
            ++self->phase;
            if (self->phase > 3) {
                self->phase = 0;
                TweenI_Set(self->timer.p, 0, 0, 1);
            } else self->timer.p->frame = 0;
        }
    }
    if (self->countdown >= 10 && self->countdown <= 20) {
        self->fade->Step();
        if (self->countdown == 14) Tween_Set(self->fade, 5, 0.8f, 0.4f);
        if (++self->countdown >= 20) self->countdown = 1;
    }
    if (self->countdown >= 30 && self->countdown <= 40) {
        self->fade->Step();
        if (++self->countdown >= 40) self->countdown = 0;
    }
    ItemSelectChildOverlay *overlay;
    unsigned char enabled = 0;
    void *car = GetPlayerCarObject();
    if (car) {
        ItemEffectBus *status = CarObject_GetRenderObj(car)->itemBus;
        if (status && HasOverlayFlag(status) == 1) enabled = 1;
    }
    overlay = self->overlay;
    Overlay_SetEnabled(overlay, enabled);
    ItemSelectChildSprite_ApplyLayout(self, active);
}

inline ItemSelectChildOverlay::~ItemSelectChildOverlay() {
    for (int i=0; i<2; ++i) SpriteHandle_Destroy(handles[i]);
    ReleaseResource(0x13b7);
}
ItemSelectChildSprite::~ItemSelectChildSprite() {
    SpriteHandle_Destroy(handle);
    for (int i=0; i<3; ++i)
        ReleaseResource(Item_GetDescriptorField0(g_roundItemChoices[i], 0));
    delete overlay;
    delete effect;
    delete item;
    delete fade;
}

inline ItemSelectChildEffect::ItemSelectChildEffect()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)) {
    Tween_Set(fade.p, 1, 1.0f, 1.0f);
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
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter(0.0f)),
      alpha(new clIntCounter), pulse(new clIntCounter) {
    PreloadResource(0x13b7);
    Tween_Set(fade.p, 1, 0.0f, 0.0f);
    TweenI_Set(alpha.p, 0, 0, 1);
    TweenI_Set(pulse.p, 0, 255, 5);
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
    state = -1;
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
    for (int i=0; i<3; ++i) PreloadResource(Item_GetDescriptorField0(g_roundItemChoices[i], 0));
    Tween_Set(slide.p, 7, 220.0f, 0.0f);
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
    if (g_cupId == 0x10) variant = 3;
}

