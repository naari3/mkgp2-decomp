/* clRecDisp: the race HUD's lap-time panel (total time and one line per lap)
 * and its digit panels. One TU from clRecDisp::Start (0x80246460) to
 * the static initializer of the digit tables (0x80248028), with the
 * std::list<float> functions between. Deferred inlining: functions are
 * defined in reverse address order. */
#include "game/RaceDigitsPrivate.h"
#include "game/types/ResCtrl.h"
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
const RecPanelPositions g_recDigitPanelPositions[2] = {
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
    : layer(layer_), state(STATE_WAIT), variant(0), slide(new clFloatCounter), reveal(new clIntCounter) {
    offset = 220.0f;
    scale = 1.0f;
    number = 0.0f;
    position.x = 0.0f;
    position.y = 0.0f;
    PreloadResource(RES_CP_LAP);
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
    ctrl.Clear();
    ctrl.flag = 0;
    ctrl.SetPos(0.0f, 0.0f, 1.0f);
    ctrl.resId = RES_CP_REC_DIGIT_0;
    for (int i = 0; i < 10; i++) {
        sprites[i] = ctrl.CreateHandle(layer);
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    SpriteHandle_SetActiveFlag(sprites[0], 0);
}

/* A time readout (m'ss"mmm): the digits slide in one after another during the
 * countdown, pop at "GO" and slide out the same way. Sprite 0 (the tens of
 * minutes) is never shown; in time attack's variant 1 the thousandths side
 * is drawn at 0.7. Bug: the slide-out hides only sprites 0-3 and leaves the
 * other six active where the slide left them. */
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
                resource = RecTime_GetDigit(map.digits[i], number) + RES_CP_REC_TA_DIGIT_0;
            } else {
                resource = RES_CP_REC_TA_SEPARATOR;
            }
            if (i >= 5) {
                size *= 0.7f;
            }
        } else {
            if (map.digits[i] >= 0) {
                resource = RecTime_GetDigit(map.digits[i], number) + RES_CP_REC_DIGIT_0;
            } else {
                resource = RES_CP_REC_SEPARATOR;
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

inline float DigitPosition::GetX() const { return x; }
inline float DigitPosition::GetY() const { return y; }
inline void DigitPanel::CopyPosition(const DigitPosition &src) {
    float x = src.GetX();
    float y = src.GetY();
    position.x = x;
    position.y = y;
}

clRecDisp::clRecDisp(int mode_, int layer_)
    : layer(layer_), state(STATE_WAIT), gameMode(mode_), offset(220.0f), scale(1.0f), slide(new clFloatCounter),
      lastLap(0), lapTimes(5), totalPanel(0) {
    PreloadResource(RES_CP_REC_DIGIT_0);
    PreloadResource(RES_CP_REC_PANEL);
    if (g_gameMode == GAMEMODE_TA) {
        PreloadResource(RES_CP_REC_TA_DIGIT_0);
        PreloadResource(RES_CP_REC_TA_PANEL);
    }
    {
        ResCtrl a;
        a.resId = RES_CP_REC_PANEL;
        sprites[2] = a.CreateHandle(layer);
    }
    {
        ResCtrl b;
        if (g_gameMode == GAMEMODE_TA) {
            b.resId = RES_CP_REC_TA_PANEL;
            sprites[3] = b.CreateHandle(layer);
        } else {
            b.resId = RES_CP_REC_PANEL;
            sprites[3] = b.CreateHandle(layer);
        }
    }
    {
        ResCtrl c;
        c.resId = RES_CP_REC_LAP_TIME;
        sprites[0] = c.CreateHandle(layer);
    }
    {
        ResCtrl d;
        d.resId = g_gameMode == GAMEMODE_TA ? RES_CP_REC_TA_TOTAL_TIME : RES_CP_REC_TOTAL_TIME;
        sprites[1] = d.CreateHandle(layer);
    }
    for (int i = 0; i < 4; i++) {
        SpriteHandle_SetActiveFlag(sprites[i], 0);
        SpriteHandle_RecomputeCull(sprites[i]);
    }
    int variant = 0;
    if (g_gameMode == GAMEMODE_TA) {
        variant++;
    }
    totalPanel.reset(new DigitPanel(layer));
    totalPanel.get()->CopyPosition(g_recDigitPanelPositions[variant].total);
    totalPanel->variant = 1;
    lapPanels[0].reset(new DigitPanel(layer));
    lapPanels[0].get()->CopyPosition(g_recDigitPanelPositions[variant].laps[0]);
    slide->Set(220.0f, 0.0f, 7);
}

clRecDisp::~clRecDisp() {
    for (int i = 0; i < 4; ++i) {
        SpriteHandle_Destroy(sprites[i]);
    }
    lapTimes.clear();
}

extern "C" clRecDisp *clRecDisp_Create(int mode, int layer) { return new clRecDisp(mode, layer); }

/* Sets the running time of lap (clamped to 0-599.999); a new lap is pushed
 * to the front of lapTimes and gets its own panel (up to 5). */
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
        lapTimes.front() = value;
    } else {
        lastLap = lap;
        lapTimes.push_front(value);
        if (lap < 5 && !lapPanels[lap].get()) {
            lapPanels[lap].reset(new DigitPanel(layer));
            int variant = 0;
            if (g_gameMode == GAMEMODE_TA) {
                variant++;
            }
            lapPanels[lap].get()->CopyPosition(g_recDigitPanelPositions[variant].laps[lap]);
        }
    }
}

inline void DigitPanel::BeginHide() {
    if (state < DigitPanel::STATE_SLIDE_OUT) {
        state = DigitPanel::STATE_SLIDE_OUT;
        slide->Set(0.0f, 220.0f, 7);
        for (int i = 0; i < 10; i++) {
            tweens[i].Set(0.0f, 220.0f, 7);
        }
        reveal->Set(10, 0, 20);
    }
}
inline void clRecDisp::ShowHudSprites(int variant) {
    for (int renderIndex = 0; renderIndex < 4; renderIndex++) {
        float x;
        float y;
        y = g_raceDigitPositions[variant][renderIndex].y;
        x = g_raceDigitPositions[variant][renderIndex].x - offset;
        SpriteHandle_SetScale(sprites[renderIndex], scale, scale);
        SpriteHandle_SetActiveFlag(sprites[renderIndex], 1);
        SpriteHandle_SetPos(sprites[renderIndex], x, y);
    }
}
/* The race time panel: the total of lapTimes and a panel per lap. Panel i
 * shows the i-th newest time, so the top row is always the current lap.
 * Note: STATE_HIDDEN does not return, so the four label sprites are made
 * active again every frame at the slid-out position. */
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
            if (totalPanel.get()) {
                totalPanel.get()->BeginHide();
            }
            for (int i = 0; i < 5; i++) {
                if (lapPanels[i].get()) {
                    lapPanels[i].get()->BeginHide();
                }
            }
        }
    }
    int variant = 0;
    if (g_gameMode == GAMEMODE_TA) {
        variant = 1;
    }
    if (state != STATE_SHOWN) {
        ShowHudSprites(variant);
    }
    for (cullIndex = 0; cullIndex < 4; cullIndex++) {
        SpriteHandle_RecomputeCull(sprites[cullIndex]);
    }
    std::list<float>::iterator end = lapTimes.end();
    std::list<float>::iterator node = lapTimes.begin();
    if (totalPanel.get()) {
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
        totalPanel->number = total;
        totalPanel->Update();
    }
    node = lapTimes.begin();
    for (int i = 0; i < 5; i++, ++node) {
        if (lapPanels[i].get()) {
            float value = *node;
            if (value < 0.0f) {
                value = 0.0f;
            }
            if (value > 599.999f) {
                value = 599.999f;
            }
            lapPanels[i]->number = value;
            lapPanels[i]->Update();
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
