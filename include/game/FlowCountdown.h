#ifndef GAME_FLOWCOUNTDOWN_H
#define GAME_FLOWCOUNTDOWN_H

/* Declarations shared by the countdown timer tasks (0x801FEBD8..0x80200044);
 * the classes are in game/types/clMnTimeSprTask.h and clMnPedalTasks.h. */

#include "game/FlowScene.h"

extern "C" {
extern const int kCountdownDigitResIds[10];
extern const int kCountdownLightResIds[15];
unsigned char SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
unsigned char PreloadResource(int id);
#include "game/types/tween_set_order.h"
#include "game/clFloatCntScheduler.h"
extern const float kCountdownLightOffsets[15][2];
extern const float kCountdownDigitOffsets[2][2];
void ResCtrl_Clear(ResCtrl *ctrl);
}

#include "game/types/CountdownResStep.h"

extern "C" {
extern const CountdownResStep kPedalAnimSteps[14];
}

#endif
