#ifndef GAME_FLOWCOUNTDOWN_H
#define GAME_FLOWCOUNTDOWN_H

#include "game/types/Vec2.h"
#include "game/SpriteHandle.h"
#include "game/FlowScene.h"
#include "game/clFloatCntScheduler.h"
#include "game/types/AnimResStep.h"

/* Declarations shared by the countdown timer tasks (0x801FEBD8..0x80200044);
 * the classes are in game/types/clMnTimeSprTask.h and clMnPedalTasks.h. */

extern "C" {
extern const int kCountdownDigitResIds[10];
extern const int kCountdownLightResIds[15];
extern const float kCountdownLightOffsets[15][2];
extern const Vec2 kCountdownDigitOffsets[2];

extern const AnimResStep kPedalAnimSteps[14];
}

#endif
