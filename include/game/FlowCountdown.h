#ifndef GAME_FLOWCOUNTDOWN_H
#define GAME_FLOWCOUNTDOWN_H

/* Declarations shared by the countdown timer tasks (0x801FEBD8..0x80200044);
 * the classes are in game/types/clMnTimeSprTask.h and clMnPedalTasks.h. */

#include "game/FlowScene.h"

extern "C" {
extern const float lbl_806DA878;
extern const float lbl_806DA87C;
extern const float lbl_806DA880;
extern const float lbl_806DA88C;
extern const float lbl_806DA890;
extern const float lbl_806DA894;
extern const float lbl_806DA898;
extern const float lbl_806DA884;
extern const float lbl_806DA888;
extern const int kCountdownDigitResIds[10];
extern const int kCountdownLightResIds[15];
void SpriteHandle_DrawOnce(ResCtrl *ctrl, int layer);
void PreloadResource(int id);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
void TweenI_Set(clCounterInterface *fader, int a, int b, int c);
float Tween_GetValue(clCounterInterface *fader);
int TweenI_GetValue(clCounterInterface *fader);
extern const float kCountdownLightOffsets[15][2];
extern const float kCountdownDigitOffsets[2][2];
void ResCtrl_Clear(ResCtrl *ctrl);
int Fraction_GetDigit(int value, int digit);
}

#include "game/types/CountdownResStep.h"

extern "C" {
extern const CountdownResStep kPedalAnimSteps[14];
}

#endif
