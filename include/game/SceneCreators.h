#ifndef GAME_SCENECREATORS_H
#define GAME_SCENECREATORS_H

#include "game/MiniGame.h"

/* The scene constructors g_sceneDefs (main.cpp) names. Most definitions
 * still return their own class derived from clJobRunner, so the C++ units
 * that define them do not include this header (main.cpp's three do). */

struct clJobRunner;
clJobRunner *clMiyazaki_Create();

struct clJobRunner *clEzTop_Create(void);
struct clJobRunner *clLiveTest_Create(void);
struct clJobRunner *clMiyoshi_Create(void);
struct clJobRunner *clHidaka_Create(void);
struct clJobRunner *OpenFullServiceMenu(void);
struct clJobRunner *VolumeCalibration_Ctor(void);
struct clJobRunner *VSModeIntro_Ctor(void);
struct clJobRunner *YamanaScene_Create(void);
struct clJobRunner *GameMode_DispatchSceneInit(void);
extern "C" {

struct clJobRunner *GameMode_Ending_Ctor(void);
struct clJobRunner *GameMode_StageSelect_Ctor(void);
struct clJobRunner *GameMode_Title_Ctor(void);

}

#endif /* GAME_SCENECREATORS_H */
