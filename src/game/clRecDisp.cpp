/* clRecDisp: the race HUD's lap-time panel (total time and one line per lap)
 * and its digit panels. One TU from clRecDisp::Start (0x80246460) to
 * the static initializer of the digit tables (0x80248028), with the
 * std::list<float> functions between. Deferred inlining: functions are
 * defined in reverse address order. */
#include "game/RaceDigitsPrivate.h"
#include "game/GameIds.h"
#include "game/RaceDigitGapPrivate.h"
#include "game/types/clCDispInterface.h"
#include "game/types/clRecDisp.h"

extern "C" {
/* Each digit starts where the one before it ends, so the x offsets after the
 * first are computed at startup (the static initializer). */
float g_recDigitOffsets[3][10][2] = {
    {
        { 0.0f, 0.0f },
        { 11.0f + g_recDigitOffsets[0][0][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][1][0], 0.0f },
        { 7.0f + g_recDigitOffsets[0][2][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][3][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][4][0], 0.0f },
        { 7.0f + g_recDigitOffsets[0][5][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][6][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][7][0], 0.0f },
        { 11.0f + g_recDigitOffsets[0][8][0], 0.0f }
    },
    {
        { 0.0f, 0.0f },
        { 11.0f + g_recDigitOffsets[1][0][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][1][0], 0.0f },
        { 7.0f + g_recDigitOffsets[1][2][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][3][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][4][0], 0.0f },
        { 7.0f + g_recDigitOffsets[1][5][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][6][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][7][0], 0.0f },
        { 11.0f + g_recDigitOffsets[1][8][0], 0.0f }
    },
    {
        { 0.0f, 0.0f },
        { 24.0f + g_recDigitOffsets[2][0][0], 0.0f },
        { 18.0f + g_recDigitOffsets[2][1][0], 0.0f },
        { 18.0f + g_recDigitOffsets[2][2][0], 0.0f },
        { 24.0f + g_recDigitOffsets[2][3][0], 0.0f },
        { 18.0f + g_recDigitOffsets[2][4][0], 0.0f },
        { 12.0f + g_recDigitOffsets[2][5][0], 0.0f },
        { 16.8f + g_recDigitOffsets[2][6][0], 4.0f },
        { 16.8f + g_recDigitOffsets[2][7][0], 4.0f },
        { 16.8f + g_recDigitOffsets[2][8][0], 4.0f }
    }
};
/* Where the panels stand: in the other modes, and in time attack. The lap
 * lines from the fourth on are 18 below the one before. */
RecPanelPositions g_recDigitPanelPositions[2] = {
    {
        { 32.0f, 116.0f },
        {
            { 32.0f, 163.0f },
            { 32.0f, 190.0f },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[1].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[2].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[3].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[4].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[5].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[6].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[0].laps[7].y }
        }
    },
    {
        { 30.0f, 60.0f },
        {
            { 32.0f, 124.0f },
            { 32.0f, 151.0f },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[1].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[2].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[3].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[4].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[5].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[6].y },
            { 32.0f, 18.0f + g_recDigitPanelPositions[1].laps[7].y }
        }
    }
};
const DigitPosition g_raceDigitPositions[2][4] = {
    { { 62.0f, 146.0f }, { 62.0f, 99.0f }, { 80.0f, 155.0f }, { 80.0f, 107.0f } },
    { { 62.0f, 106.0f }, { 75.0f, 30.0f }, { 80.0f, 115.0f }, { 105.0f, 50.0f } }
};
}

DigitPanel::DigitPanel(int layer_)
    : layer(layer_), state(STATE_WAIT), variant(0), slide(new clFloatCounter(0.0f)), reveal(new clIntCounter) {
    offset = 220.0f;
    scale = 1.0f;
    number = 0.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    PreloadResource(0xB3B);
    tweens = new clFloatCounter[10];
    if (!IsRaceStarted()) {
        slide->Set(220.0f, 0.0f, 7);
        for (int i = 0; i < 10; i++) {
            tweens[i].Set(220.0f, 1.0f, 7);
        }
        reveal->Set(0, 10, 20);
    } else {
        state = STATE_SHOWN;
        offset = 0.0f;
        slide->Set(0.0f, 0.0f, 1);
        for (int i = 0; i < 10; i++) {
            tweens[i].Set(0.0f, 0.0f, 1);
        }
        reveal->Set(0, 10, 20);
    }
    ResCtrl ctrl;
    ResCtrl_Clear(&ctrl);
    ctrl.flag = 0;
    ctrl.x = 0.0f;
    ctrl.y = 0.0f;
    ctrl.z = 1.0f;
    ctrl.resId = 0xB53;
    for (int i = 0; i < 10; i++) {
        sprites[i] = SpriteHandle_CreateDefault(&ctrl, layer);
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    SpriteHandle_SetActiveFlag(sprites[0], 0);
}

void DigitPanel::Update() {
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        offset = slide->Value();
        slide->Step();
        reveal->Step();
        for (int i = 0; i < reveal->Value(); i++) {
            tweens[i].Step();
        }
        if (tweens[9].Done()) {
            state = STATE_READY;
            offset = 0.0f;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            state = STATE_POP_GROW;
            slide->Set(1.0f, 1.2f, 4);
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
        break;
    case STATE_SLIDE_OUT:
        offset = slide->Value();
        slide->Step();
        reveal->Step();
        for (int i = 9; i >= reveal->Value(); i--) {
            tweens[i].Step();
        }
        if (tweens[0].Done()) {
            state = STATE_HIDDEN;
            offset = 220.0f;
            for (int i = 0; i < 4; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
            return;
        }
        break;
    default:
        return;
    }
    DigitMap map = {{0, 1, -1, 2, 3, -1, -1, 4, 5, 6}};
    int style = 0;
    if (g_gameMode == GAMEMODE_TA) {
        style = 1;
        if (variant == 1) {
            style = 2;
        }
    }
    int resource;
    for (int i = 1; i < 10; i++) {
        float size = scale;
        if (style == 2) {
            if (map.digits[i] >= 0) {
                resource = RecTime_GetDigit(map.digits[i], number) + 0xBE5;
            } else {
                resource = 0xBEF;
            }
            if (i >= 5) {
                size *= 0.7f;
            }
        } else {
            if (map.digits[i] >= 0) {
                resource = RecTime_GetDigit(map.digits[i], number) + 0xB53;
            } else {
                resource = 0xB5D;
            }
        }
        float value = tweens[i].Value();
        SpriteHandle_SetPos(sprites[i], position.x + g_recDigitOffsets[style][i][0] - value,
                            position.y + g_recDigitOffsets[style][i][1]);
        SpriteHandle_SetScale(sprites[i], size, size);
        SpriteLayer_SetResource(sprites[i], resource);
        SpriteHandle_SetActiveFlag(sprites[i], 1);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

static inline float PositionX(const DigitPosition &src) { return src.x; }
static inline float PositionY(const DigitPosition &src) { return src.y; }
static inline void CopyPosition(DigitPanel *dst, const DigitPosition &src) {
    float x = PositionX(src);
    float y = PositionY(src);
    dst->position.x = x;
    dst->position.y = y;
}

clRecDisp::clRecDisp(int mode_, int layer_)
    : layer(layer_), state(STATE_WAIT), mode(mode_), offset(220.0f), scale(1.0f), slide(new clFloatCounter(0.0f)),
      lastLap(0), list(5), main(0) {
    PreloadResource(0xB53);
    PreloadResource(0xBD3);
    if (g_gameMode == GAMEMODE_TA) {
        PreloadResource(0xBE5);
        PreloadResource(0xBF1);
    }
    {
        ResCtrl a;
        a.resId = 0xBD3;
        sprites[2] = SpriteHandle_CreateDefault(&a, layer);
    }
    {
        ResCtrl b;
        if (g_gameMode == GAMEMODE_TA) {
            b.resId = 0xBF1;
            sprites[3] = SpriteHandle_CreateDefault(&b, layer);
        } else {
            b.resId = 0xBD3;
            sprites[3] = SpriteHandle_CreateDefault(&b, layer);
        }
    }
    {
        ResCtrl c;
        c.resId = 0xB52;
        sprites[0] = SpriteHandle_CreateDefault(&c, layer);
    }
    {
        ResCtrl d;
        d.resId = g_gameMode == GAMEMODE_TA ? 0xBF0 : 0xB51;
        sprites[1] = SpriteHandle_CreateDefault(&d, layer);
    }
    for (int i = 0; i < 4; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    int variant = 0;
    if (g_gameMode == GAMEMODE_TA) {
        variant++;
    }
    main.reset(new DigitPanel(layer));
    CopyPosition(main.get(), g_recDigitPanelPositions[variant].total);
    main->variant = 1;
    others[0].reset(new DigitPanel(layer));
    /* fakematch (scheduling): the cast changes nothing in the value, but the
     * second row's address is then formed on its own and its x is read before
     * its y. natural: `g_recDigitPanelPositions[variant].laps[0]`, one pair of
     * instructions swapped. Tried 12-26, all with that pair or worse: a loop
     * over the first lap, a lap index, x/y copied by struct, array, reference
     * or in either order, the row as a local, five spellings of `variant`.
     * Until 12-26 the whole file was built with `#pragma optimization_level
     * 3` for this one pair. */
    CopyPosition(others[0].get(), ((const RecPanelPositions *)g_recDigitPanelPositions)[variant].laps[0]);
    slide->Set(220.0f, 0.0f, 7);
}

clRecDisp::~clRecDisp() {
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
    list.clear();
}

extern "C" clRecDisp *clRecDisp_Create(int mode, int layer) { return new clRecDisp(mode, layer); }

void clRecDisp::SetLapTime(int lap, float input) {
    float value = input;
    if (lap >= g_totalLaps) {
        return;
    }
    if (value < 0.0f) {
        value = 0.0f;
    }
    if (value > 599.999f) {
        value = 599.999f;
    }
    if (lastLap == lap) {
        list.front() = value;
    } else {
        lastLap = lap;
        list.push_front(value);
        if (lap < 5 && !others[lap].get()) {
            others[lap].reset(new DigitPanel(layer));
            int variant = 0;
            if (g_gameMode == GAMEMODE_TA) {
                variant++;
            }
            CopyPosition(others[lap].get(), g_recDigitPanelPositions[variant].laps[lap]);
        }
    }
}

static inline void BeginHidePanel(DigitPanel &panel) {
    if (panel.state < DigitPanel::STATE_SLIDE_OUT) {
        panel.state = DigitPanel::STATE_SLIDE_OUT;
        panel.slide->Set(0.0f, 220.0f, 7);
        for (int i = 0; i < 10; i++) {
            panel.tweens[i].Set(0.0f, 220.0f, 7);
        }
        panel.reveal->Set(10, 0, 20);
    }
}
static inline void ShowHudSprites(clRecDisp &hud, int variant) {
    for (int renderIndex = 0; renderIndex < 4; renderIndex++) {
        float x;
        float y;
        y = g_raceDigitPositions[variant][renderIndex].y;
        x = g_raceDigitPositions[variant][renderIndex].x - hud.offset;
        SpriteHandle_SetScale(hud.sprites[renderIndex], hud.scale, hud.scale);
        SpriteHandle_SetActiveFlag(hud.sprites[renderIndex], 1);
        SpriteHandle_SetPos(hud.sprites[renderIndex], x, y);
    }
}
void clRecDisp::Update() {
    int cullIndex;
    switch (state) {
    case STATE_WAIT:
        if (g_countdownPhase < 4) {
            state = STATE_SLIDE_IN;
        }
        return;
    case STATE_SLIDE_IN:
        offset = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_READY;
            offset = 0.0f;
        }
        break;
    case STATE_READY:
        if (g_countdownPhase <= 2) {
            state = STATE_POP_GROW;
            slide->Set(1.0f, 1.2f, 4);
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
        break;
    case STATE_SLIDE_OUT:
        offset = slide->Value();
        slide->Step();
        if (slide->Done()) {
            state = STATE_HIDDEN;
            offset = 220.0f;
            for (int i = 0; i < 4; i++) {
                SpriteHandle_SetActiveFlag(sprites[i], 0);
                SpriteHandle_RecomputeCull(sprites[i]);
            }
        }
        break;
    case STATE_HIDDEN:
        break;
    default:
        return;
    }
    if (hideTimer > 0) {
        hideTimer--;
        if (hideTimer <= 0) {
            hideTimer = 0;
            state = STATE_SLIDE_OUT;
            slide->Set(0.0f, 220.0f, 7);
            if (main.get()) {
                BeginHidePanel(*main.get());
            }
            for (int i = 0; i < 5; i++) {
                if (others[i].get()) {
                    BeginHidePanel(*others[i].get());
                }
            }
        }
    }
    int variant = 0;
    if (g_gameMode == GAMEMODE_TA) {
        variant = 1;
    }
    if (state != STATE_SHOWN) {
        ShowHudSprites(*this, variant);
    }
    for (cullIndex = 0; cullIndex < 4; cullIndex++) {
        SpriteHandle_RecomputeCull(sprites[cullIndex]);
    }
    std::list<float>::iterator end = list.end();
    std::list<float>::iterator node = list.begin();
    if (main.get()) {
        float total = 0.0f;
        for (; node != end; ++node) {
            total += *node;
        }
        if (total < 0.0f) {
            total = 0.0f;
        }
        if (total > 599.999f) {
            total = 599.999f;
        }
        main->number = total;
        main->Update();
    }
    node = list.begin();
    for (int i = 0; i < 5; i++, ++node) {
        if (others[i].get()) {
            float value = *node;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 599.999f) {
                value = 599.999f;
            }
            others[i]->number = value;
            others[i]->Update();
        }
    }
}

void clRecDisp::Draw() {
    if (state == STATE_HIDDEN) {
        return;
    }
}
void clRecDisp::Start(int delay) {
    if (state < STATE_SLIDE_OUT) {
        hideTimer = delay + 1;
    }
}
