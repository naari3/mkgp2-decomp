/* Item roulette child sprite. */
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
    ResCtrl sheet;
    sheet.Clear();
    sheet.resId = RES_CP_ITEM_SHINE_1;
    handles[0] = sheet.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    sheet.resId = RES_CP_ITEM_SHINE_2;
    handles[1] = sheet.CreateHandle(3);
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
    ResCtrl sheet;
    sheet.Clear();
    sheet.resId = RES_ITEM_LOCK_X;
    handles[0] = sheet.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[0], 0);
    sheet.mode = RESCTRL_TEV_TINT;
    handles[1] = sheet.CreateHandle(3);
    SpriteHandle_SetActiveFlag(handles[1], 0);
}

ItemSelectChildSprite::ItemSelectChildSprite(int mode_)
    : item(0), effect(0), overlay(0), slide(new clFloatCounter), timer(new clIntCounter) {
    state = STATE_WAIT;
    blink = 0;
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
    growStep = 0;
    grow = new clFloatCounter;
    item = new ItemAliasSprite(1, 3);
    effect = new ItemSelectChildEffect;
    ResCtrl sheet;
    sheet.Clear();
    sheet.resId = RES_CP_ITEM_FRAME;
    handle = sheet.CreateHandle(3);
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
    delete grow;
}

/* After the roulette starts: the panel grows, from frame 4 on goes half the way
 * back and stays there. */
inline void ItemSelectChildSprite::TickGrow() {
    if (growStep >= 10 && growStep <= 20) {
        grow->Step();
        if (growStep == 14) {
            grow->Set(0.8f, 0.4f, 5);
        }
        if (++growStep >= 20) {
            growStep = 1;
        }
    }
}

/* Blinks the icon: dark up to frame 5 of each round, then normal. */
inline void ItemSelectChildSprite::TickGlow() {
    if (blink != 0) {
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
            ++blink;
            if (blink > 3) {
                blink = 0;
                timer->Set(0, 0, 1);
            } else {
                timer->frame = 0;
            }
        }
    }
}

/* One frame of a slide or a pop: the counter's value goes to `out`. */
static inline unsigned char StepTo(std::auto_ptr<clFloatCounter> &slide, float &out) {
    out = slide->Value();
    slide->Step();
    return slide->Done();
}

/* The held-item frame: slides in during the countdown, pops at "GO", slides
 * out at the end of the race. A new item blinks three times (25-frame
 * rounds, darker for the first 5 frames of each); it is larger while the
 * roulette runs; the seal overlay shows while the item seal (ITEMFX_ITEM_FUUIN) is on. */
void ItemSelectChildSprite::Update(unsigned char active) {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
            SpriteHandle_Show(handle);
        }
        break;
    case STATE_SLIDE_IN:
        if (StepTo(slide, y)) {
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
        if (StepTo(slide, scale)) {
            state = STATE_POP_SHRINK;
            slide->Set(1.2f, 1.0f, 4);
            scale = 1.2f;
        }
        break;
    case STATE_POP_SHRINK:
        if (StepTo(slide, scale)) {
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
        if (StepTo(slide, y)) {
            state = STATE_HIDDEN;
            y = 220.0f;
        }
        break;
    case STATE_HIDDEN:
        return;
    default:
        return;
    }
    TickGlow();
    TickGrow();
    if (growStep >= 30 && growStep <= 40) {
        grow->Step();
        if (++growStep >= 40) {
            growStep = 0;
        }
    }
    unsigned char enabled = 0;
    clCarObject *car = GetPlayerCarObject();
    if (car) {
        ItemEffectBus *status = car->GetDriver()->itemBus;
        if (status && status->HasFlag(ITEMFX_ITEM_FUUIN) == 1) {
            enabled = 1;
        }
    }
    overlay->SetEnabled(enabled);
    ApplyLayout(active);
}

void ItemSelectChildSprite::Draw() {
    item->Render();
    SpriteHandle_DrawSingleLayer(3);
}

/* Lets the light bars fade in, unless they are there or on the move. */
inline void ItemSelectChildEffect::Show() {
    if (active) {
        float value = fade->Value();
        if (value == 1.0f || value == 0.0f) {
            fade->Set(0.0f, 1.0f, 5);
        }
    }
}

/* Lets the light bars fade out, unless they are gone or on the move. */
inline void ItemSelectChildEffect::Hide() {
    if (active != 1) {
        float value = fade->Value();
        if (value == 1.0f || value == 0.0f) {
            fade->Set(1.0f, 0.0f, 5);
        }
    }
}

/* Shows an item (also ITEM_*_X2 and _X3); others make the frame's
 * light bars fade back in. changed starts the blink. */
void ItemSelectChildSprite::SetItem(int item, unsigned char changed) {
    if (!((item > 0 && item < ITEM_COUNT) || (item > ITEM_COUNT && item < ITEM_ID_END))) {
        effect->Show();
    } else {
        if (changed) {
            blink = 1;
            timer->Set(0, 25, 25);
        }
        effect->Hide();
        this->item->SetItem(item);
    }
}

/* The panel grows by 0.8 (TickGrow). */
void ItemSelectChildSprite::OnRouletteStart() {
    growStep = 10;
    grow->Set(grow->Value(), 0.8f, 5);
}

/* The panel shrinks back to its size in 10 frames. */
void ItemSelectChildSprite::OnItemDecided() {
    growStep = 30;
    grow->Set(grow->Value(), 0.0f, 10);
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
inline void ItemSelectChildEffect::Draw(unsigned char shown) {
    float sx = scale;
    float sy = scale * fade->Value();
    float shift = scale * (1.0f - fade->Value());
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_SetPos(handles[i], scale * childEffectPositions[i].x + x,
                            shift * childEffectPositions[i].y +
                                (scale * childEffectPositions[i].y + y));
        SpriteHandle_SetScale(handles[i], sx, sy);
        SpriteHandle_SetActiveFlag(handles[i], shown);
        SpriteHandle_RecomputeCull(handles[i]);
    }
    fade->Step();
    if (fade->Value() == 1.0f) {
        active = 0;
    } else {
        active = 1;
    }
}

/* Places one of the overlay's sprites. */
inline void ItemSelectChildOverlay::Place(int &handle, float size,
                                          std::auto_ptr<clIntCounter> &alpha, unsigned char shown) {
    SpriteHandle_SetPos(handle, x, y);
    SpriteHandle_SetScale(handle, size, size);
    SpriteHandle_SetCornerAlpha(handle, alpha->Value());
    SpriteHandle_SetActiveFlag(handle, shown);
    SpriteHandle_RecomputeCull(handle);
}

/* Places the overlay's two sprites, grown by the fade; the second pulses
 * between 0 and 255 every 5 frames and shows only once the fade is full. */
inline void ItemSelectChildOverlay::Draw(unsigned char shown) {
    float size = scale * fade->Value();
    Place(handles[0], size, alpha, shown);
    unsigned char secondShown = 0;
    if (fade->Value() == 1.0f) {
        secondShown = shown;
    }
    Place(handles[1], size, pulse, secondShown);
    fade->Step();
    alpha->Step();
    pulse->Step();
    if (pulse->Done()) {
        if (pulse->Value() == 255) {
            pulse->Set(255, 0, 5);
        } else {
            pulse->Set(0, 255, 5);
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
    ResCtrl sheet;
    float scale;
    float x;
    float y = baseY - this->y;
    scale = this->scale;
    x = this->x;
    scale += grow->Value();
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
    effect->Draw(active);
    GetPosition(0, x, y, posX, posY);
    SpriteHandle_SetPos(handle, posX, posY);
    SpriteHandle_SetScale(handle, scale, scale);
    SpriteHandle_SetActiveFlag(handle, active);
    SpriteHandle_RecomputeCull(handle);
    GetPosition(0, x, y, posX, posY);
    overlay->SetPos(posX, posY);
    overlay->scale = scale;
    overlay->Draw(active);
}
