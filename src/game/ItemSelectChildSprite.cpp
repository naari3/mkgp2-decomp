/* Item roulette child sprite (0x8023DCEC..0x8023EF38). */
#include "game/SoundIds.h"
#include "game/types/Vec2.h"
#include "game/RaceSound.h"
#include "game/types/clCarObject.h"
#include "game/GameIds.h"
#include "game/ItemSelectChildSprite.h"
#include "game/types/clFaceRank.h"
#include "game/clGame.h"
#include "game/SpriteHandle.h"
#include "game/ItemTables.h"
#include "game/speed_curves.h"
#include "game/SpriteShowInline.h"
#include "game/CounterPop.h"

/* Where the item stands: by g_gameMode, then the DN challenge. */
enum { CHILD_PLACE_DN_CHALLENGE = 3, CHILD_PLACES };

/* The child layout tables, behind the shared curves in .rodata. */
extern const Vec2 childOrigins[CHILD_PLACES] = {{162.0f, 40.0f}, {260.0f, 40.0f}, {162.0f, 40.0f}, {147.0f, 40.0f}};
extern const Vec2 childEffectPositions[2] = {{0.0f, -8.5f}, {0.0f, 11.5f}};
extern const Vec2 childOffsets[2] = {{0.0f, 0.0f}, {0.0f, 0.0f}};

inline ItemSelectChildOverlay::~ItemSelectChildOverlay() {
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_Destroy(handles[i]);
    }
    ReleaseResource(RES_ITEM_LOCK_X);
}

/* The two shine sprites around a child, hidden, the fade already full. */
inline ItemSelectChildEffect::ItemSelectChildEffect()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter) {
    fade->Set(1.0f, 1.0f, 1);
    ResCtrl rc;
    rc.Clear();
    rc.resId = RES_CP_ITEM_SHINE_1;
    handles[0] = rc.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.resId = RES_CP_ITEM_SHINE_2;
    handles[1] = rc.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}

/* The lock mark over a child: a plain copy and a tinted copy for the
 * pulse, both hidden. */
inline ItemSelectChildOverlay::ItemSelectChildOverlay()
    : active(0), x(0.0f), y(0.0f), scale(1.0f), fade(new clFloatCounter), alpha(new clIntCounter),
      pulse(new clIntCounter) {
    PreloadResource(RES_ITEM_LOCK_X);
    fade->Set(0.0f, 0.0f, 1);
    alpha->Set(0, 0, 1);
    pulse->Set(0, 255, 5);
    ResCtrl rc;
    rc.Clear();
    rc.resId = RES_ITEM_LOCK_X;
    handles[0] = rc.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    rc.mode = RESCTRL_TEV_TINT;
    handles[1] = rc.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}

ItemSelectChildSprite::ItemSelectChildSprite(int mode_)
    : item(0), effect(0), overlay(0), slide(new clFloatCounter), timer(new clIntCounter) {
    state = STATE_WAIT;
    phase = 0;
    y = 220.0f;
    scale = 1.0f;
    color = -1;
    handle = -1;
    x = 0.0f;
    baseY = 0.0f;
    PreloadResource(RES_CP_ITEM_FRAME);
    PreloadResource(RES_CP_ITEM_SHINE_1);
    PreloadResource(RES_CP_ITEM_SHINE_2);
    for (int i = 0; i < 3; ++i) {
        PreloadResource(Item_GetIconSprite(g_roundItemChoices[i]));
    }
    slide->Set(220.0f, 0.0f, 7);
    mode = mode_;
    countdown = 0;
    fade = new clFloatCounter;
    item = new ItemAliasSprite(1, 3);
    effect = new ItemSelectChildEffect;
    ResCtrl rc;
    rc.Clear();
    rc.resId = RES_CP_ITEM_FRAME;
    handle = rc.CreateHandle(3);
    SpriteHandle_Hide(handle);
    overlay = new ItemSelectChildOverlay;
    place = g_gameMode;
    if (g_cupId == CUP_DN_CHALLENGE) {
        place = CHILD_PLACE_DN_CHALLENGE;
    }
}

ItemSelectChildSprite::~ItemSelectChildSprite() {
    SpriteHandle_Destroy(handle);
    for (int i = 0; i < 3; ++i) {
        ReleaseResource(Item_GetIconSprite(g_roundItemChoices[i]));
    }
    delete overlay;
    delete effect;
    delete item;
    delete fade;
}

/* The held-item frame: slides in during the countdown, pops at "GO", slides
 * out at the end of the race. A new item blinks three times (25-frame
 * phases, darker for the first 5 frames of each); the roulette dims the
 * frame; the seal overlay shows while the item seal (ITEMFX_ITEM_FUUIN) is on. */
void ItemSelectChildSprite::Update(unsigned char active) {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
            SpriteHandle_Show(handle);
        }
        break;
    case STATE_SLIDE_IN:
        y = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
            y = 0.0f;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            state = STATE_POP_GROW;
            ScaleCounter_StartPop(slide);
        }
        break;
    case STATE_POP_GROW:
        scale = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_POP_SHRINK;
            slide->Set(1.2f, 1.0f, 4);
            scale = 1.2f;
        }
        break;
    case STATE_POP_SHRINK:
        scale = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_SHOWN;
            scale = 1.0f;
        }
        break;
    case STATE_SHOWN:
        if (g_raceEnded) {
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 220.0f, 7);
        }
        break;
    case STATE_SLIDE_OUT:
        y = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            y = 220.0f;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    }
    if (phase != 0) {
        int value = timer->Value();
        if (value <= 5) {
            color = 0x7f7f7fff;
        } else {
            if (value == 6 && mode) {
                SoundMgr_PlaySE(SE_ROULETTE_STOP);
            }
            color = -1;
        }
        timer->Step();
        if (timer->Done()) {
            ++phase;
            if (phase > 3) {
                phase = 0;
                timer->Set(0, 0, 1);
            } else {
                timer->frame = 0;
            }
        }
    }
    if (countdown >= 10 && countdown <= 20) {
        fade->Step();
        if (countdown == 14) {
            fade->Set(0.8f, 0.4f, 5);
        }
        if (++countdown >= 20) {
            countdown = 1;
        }
    }
    if (countdown >= 30 && countdown <= 40) {
        fade->Step();
        if (++countdown >= 40) {
            countdown = 0;
        }
    }
    ItemSelectChildOverlay *overlay;
    unsigned char enabled = 0;
    clCarObject *car = GetPlayerCarObject();
    if (car) {
        ItemEffectBus *status = car->GetDriver()->itemBus;
        if (status && status->HasFlag(ITEMFX_ITEM_FUUIN) == 1) {
            enabled = 1;
        }
    }
    overlay = this->overlay;
    overlay->SetEnabled(enabled);
    ApplyLayout(active);
}

void ItemSelectChildSprite::Draw() {
    item->Render();
    SpriteHandle_DrawSingleLayer(3);
}

/* Shows an item (also ITEM_*_X2 and _X3); others make the frame's
 * light bars fade back in. changed starts the blink. */
void ItemSelectChildSprite::SetItem(int item, unsigned char changed) {
    if (!((item > 0 && item < ITEM_COUNT) || (item > ITEM_COUNT && item < ITEM_ID_END))) {
        ItemSelectChildEffect *effect = this->effect;
        if (effect->active) {
            float value = effect->fade->Value();
            if (value == 1.0f || value == 0.0f) {
                effect->fade->Set(0.0f, 1.0f, 5);
            }
        }
    } else {
        if (changed) {
            phase = 1;
            timer->Set(0, 25, 25);
        }
        ItemSelectChildEffect *effect = this->effect;
        if (effect->active != 1) {
            float value = effect->fade->Value();
            if (value == 1.0f || value == 0.0f) {
                effect->fade->Set(1.0f, 0.0f, 5);
            }
        }
        this->item->SetItem(item);
    }
}

void ItemSelectChildSprite::OnRouletteStart() {
    countdown = 10;
    fade->Set(fade->Value(), 0.8f, 5);
}

void ItemSelectChildSprite::OnItemDecided() {
    countdown = 30;
    fade->Set(fade->Value(), 0.0f, 10);
}

/* Expanded inside ItemSelectChildSprite::Update; the stand-alone copy is emitted
 * here (its 2.0f sits second in the float pool) and dropped by the linker. */
void ItemSelectChildOverlay::SetEnabled(unsigned char enabled) {
    if (!active && enabled) {
        active = 1;
        fade->Set(2.0f, 1.0f, 10);
        alpha->Set(0, 255, 10);
    } else if (active && !enabled) {
        active = 0;
        fade->Set(1.0f, 0.0f, 10);
    }
}

/* Places the two effect sprites, squashed from below by the fade, and
 * marks the effect finished once the fade reaches 1. */
inline void ItemSelectChildSprite::DrawEffect(unsigned char active) {
    ItemSelectChildEffect *effect = this->effect;
    float sx = effect->scale;
    float sy = effect->scale * effect->fade->Value();
    float shift = effect->scale * (1.0f - effect->fade->Value());
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetPos(effect->handles[i], effect->scale * childEffectPositions[i].x + effect->x,
                            shift * childEffectPositions[i].y +
                                (effect->scale * childEffectPositions[i].y + effect->y));
        SpriteHandle_SetScale(effect->handles[i], sx, sy);
        SpriteHandle_SetActiveFlag(effect->handles[i], active);
        SpriteHandle_RecomputeCull(effect->handles[i]);
    }
    effect->fade->Step();
    if (effect->fade->Value() == 1.0f) {
        effect->active = 0;
    } else {
        effect->active = 1;
    }
}

/* Places one of the overlay's sprites. */
static inline void PlaceOverlay(ItemSelectChildOverlay *overlay, int &handle, float scale, std::auto_ptr<clIntCounter> &alpha, unsigned char active) {
    SpriteHandle_SetPos(handle, overlay->x, overlay->y);
    SpriteHandle_SetScale(handle, scale, scale);
    SpriteHandle_SetCornerAlpha(handle, (unsigned char)alpha->Value());
    SpriteHandle_SetActiveFlag(handle, active);
    SpriteHandle_RecomputeCull(handle);
}

/* Places the overlay's two sprites, grown by the fade; the second pulses
 * between 0 and 255 every 5 frames and shows only once the fade is full. */
inline void ItemSelectChildSprite::DrawOverlay(unsigned char active) {
    ItemSelectChildOverlay *overlay = this->overlay;
    float scale = overlay->scale * overlay->fade->Value();
    PlaceOverlay(overlay, overlay->handles[0], scale, overlay->alpha, active);
    unsigned char pulse = 0;
    if (overlay->fade->Value() == 1.0f) {
        pulse = active;
    }
    PlaceOverlay(overlay, overlay->handles[1], scale, overlay->pulse, pulse);
    overlay->fade->Step();
    overlay->alpha->Step();
    overlay->pulse->Step();
    if (overlay->pulse->Done()) {
        if (overlay->pulse->Value() == 255) {
            overlay->pulse->Set(255, 0, 5);
        } else {
            overlay->pulse->Set(0, 255, 5);
        }
    }
}

inline void ItemAliasSprite::SetItemPos(float x, float y) {
    this->x = x;
    this->y = y;
}

inline void ItemAliasSprite::SetItemScale(float scale) {
    scaleX = scale;
    scaleY = scale;
}

/* The screen position of one part of the child (childOffsets) for this
 * place's origin, moved by (x, y). */
inline void ItemSelectChildSprite::GetPosition(int part, float x, float y, float &outX, float &outY) const {
    outX = childOffsets[part].x + childOrigins[place].x + x;
    outY = childOffsets[part].y + childOrigins[place].y + y;
}

/* Places the item picture, the effect, the frame and the overlay at the
 * child's position (the place's origin plus its offsets), all at the same
 * scale, and shows them when active. */
void ItemSelectChildSprite::ApplyLayout(unsigned char active) {
    ResCtrl rc;
    float scale;
    float x;
    float y = baseY - this->y;
    scale = this->scale;
    x = this->x;
    scale += fade->Value();
    float posX, posY;
    GetPosition(1, x, y, posX, posY);
    item->SetItemPos(posX, posY);
    item->SetItemScale(scale);
    item->color = color;
    item->active = active;
    if (active) {
        item->Draw();
    }
    GetPosition(0, x, y, posX, posY);
    effect->SetPos(posX, posY);
    effect->scale = scale;
    DrawEffect(active);
    GetPosition(0, x, y, posX, posY);
    SpriteHandle_SetPos(handle, posX, posY);
    SpriteHandle_SetScale(handle, scale, scale);
    SpriteHandle_SetActiveFlag(handle, active);
    SpriteHandle_RecomputeCull(handle);
    GetPosition(0, x, y, posX, posY);
    overlay->SetPos(posX, posY);
    overlay->scale = scale;
    DrawOverlay(active);
}
