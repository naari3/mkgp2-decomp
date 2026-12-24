#include "game/clFlow.h"
/* The scene table main() hands to FlowDispatcher_Create: each entry is a
 * scene's constructor, its name in the debug scene list and its flags.
 * A data-only TU between HitMessageOverlay.cpp and DemoFlow_ResetTwoFlags.c;
 * MWCC puts the names of up to 8 bytes in .sdata2, the longer ones in
 * .rodata ahead of the table. */

#include "game/types/FlowEntry.h"

#include "game/ChallengeDemo_Create.h"
extern struct FlowObject *DbgScene00_SpriteViewer_Ctor(void);
extern struct FlowObject *GameMode_CharacterSelect_Ctor(void);
extern struct FlowObject *GameMode_DispatchSceneInit(void);
extern struct FlowObject *GameMode_StageSelect_Ctor(void);
extern struct FlowObject *GameMode_Title_Ctor(void);
extern struct FlowObject *MiniGame_CreateByCourseid(void);
extern struct FlowObject *OpenFullServiceMenu(void);
extern struct FlowObject *VSModeIntro_Ctor(void);
extern struct FlowObject *VolumeCalibration_Ctor(void);
extern struct FlowObject *YamanaScene_Create(void);
extern struct FlowObject *clEzTop_Create(void);
extern struct FlowObject *clFlashViewer_Create(void);
extern struct FlowObject *clLiveTest_Create(void);
extern struct FlowObject *clMiyazaki_Create(void);
extern struct FlowObject *clMiyoshiCardCreate_Ctor(void);
extern struct FlowObject *clResult_Create(void);
extern struct FlowObject *clSpriteViewer_Create(void);
extern struct FlowObject *clYokome_Create(void);

const FlowEntry g_sceneDefs[21] = {
    { GameMode_Title_Ctor, "Title", 0x10000 },
    { GameMode_StageSelect_Ctor, "ModeSelect", 0x10000 },
    { clEzTop_Create, "Game", 0x1000000 },
    { clFlow_Create, "kart2", 0x1000000 },
    { GameMode_DispatchSceneInit, "GameMain", 0x10000 },
    { VolumeCalibration_Ctor, "Cab", 0 },
    { VSModeIntro_Ctor, "Miyoshi", 0x1000000 },
    { clMiyoshiCardCreate_Ctor, "Miyoshi->main", 0x10000 },
    { YamanaScene_Create, "Yamana", 0 },
    { DbgScene00_SpriteViewer_Ctor, "Hidaka", 0 },
    { clYokome_Create, "Yokome", 0 },
    { clMiyazaki_Create, "Miyazaki", 0 },
    { OpenFullServiceMenu, "TestMode", 0 },
    { clResult_Create, "result", 0x10000 },
    { ChallengeDemo_Create, "miyazaki>cdemo", 0x10000 },
    { MiniGame_CreateByCourseid, "miyazaki>cmain", 0x10000 },
    { clSpriteViewer_Create, "Sprite Viewer", 0 },
    { clFlashViewer_Create, "Flash  Viewer", 0 },
    { clLiveTest_Create, "Live Test", 0 },
    { GameMode_CharacterSelect_Ctor, "Ending", 0 },
    { 0, 0, 0 }
};
