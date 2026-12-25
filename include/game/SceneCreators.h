#ifndef GAME_SCENECREATORS_H
#define GAME_SCENECREATORS_H

/* The scene constructors g_sceneDefs (SceneTable.c) names, as that C unit
 * sees them. Each definition returns its own class derived from FlowObject,
 * so the C++ units that define them do not include this header. */

struct FlowObject;

#ifdef __cplusplus
extern "C" {
#endif

struct FlowObject *clEzTop_Create(void);
struct FlowObject *clLiveTest_Create(void);
struct FlowObject *clMiyazaki_Create(void);
struct FlowObject *clMiyoshiCardCreate_Ctor(void);
struct FlowObject *DbgScene00_SpriteViewer_Ctor(void);
struct FlowObject *GameMode_CharacterSelect_Ctor(void);
struct FlowObject *GameMode_DispatchSceneInit(void);
struct FlowObject *GameMode_StageSelect_Ctor(void);
struct FlowObject *GameMode_Title_Ctor(void);
struct FlowObject *MiniGame_CreateByCourseid(void);
struct FlowObject *OpenFullServiceMenu(void);
struct FlowObject *VolumeCalibration_Ctor(void);
struct FlowObject *VSModeIntro_Ctor(void);
struct FlowObject *YamanaScene_Create(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SCENECREATORS_H */
