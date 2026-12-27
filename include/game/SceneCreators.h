#ifndef GAME_SCENECREATORS_H
#define GAME_SCENECREATORS_H

/* The scene constructors g_sceneDefs (main.cpp) names. Most definitions
 * still return their own class derived from clJobRunner, so the C++ units
 * that define them do not include this header (main.cpp's three do). */

struct clJobRunner;

#ifdef __cplusplus
extern "C" {
#endif

struct clJobRunner *clEzTop_Create(void);
struct clJobRunner *clLiveTest_Create(void);
struct clJobRunner *clMiyazaki_Create(void);
struct clJobRunner *clMiyoshi_Create(void);
struct clJobRunner *clHidaka_Create(void);
struct clJobRunner *GameMode_Ending_Ctor(void);
struct clJobRunner *GameMode_DispatchSceneInit(void);
struct clJobRunner *GameMode_StageSelect_Ctor(void);
struct clJobRunner *GameMode_Title_Ctor(void);
struct clJobRunner *MiniGame_CreateByCupId(void);
struct clJobRunner *OpenFullServiceMenu(void);
struct clJobRunner *VolumeCalibration_Ctor(void);
struct clJobRunner *VSModeIntro_Ctor(void);
struct clJobRunner *YamanaScene_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENECREATORS_H */
