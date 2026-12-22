/* The scene table main() hands to FlowDispatcher_Create: each entry is a
 * scene's constructor, its name in the debug scene list and its flags.
 * A data-only TU between HitMessageOverlay.cpp and DemoFlow_ResetTwoFlags.c;
 * MWCC puts the names of up to 8 bytes in .sdata2, the longer ones in
 * .rodata ahead of the table. */

typedef struct SceneDef {
    void (*create)(void);
    const char *name;
    unsigned int flags;
} SceneDef;

extern void ChallengeDemo_Create(void);
extern void DbgScene00_SpriteViewer_Ctor(void);
extern void GameMode_CharacterSelect_Ctor(void);
extern void GameMode_DispatchSceneInit(void);
extern void GameMode_StageSelect_Ctor(void);
extern void GameMode_Title_Ctor(void);
extern void MiniGame_CreateByCourseid(void);
extern void OpenFullServiceMenu(void);
extern void VSModeIntro_Ctor(void);
extern void VolumeCalibration_Ctor(void);
extern void YamanaScene_Create(void);
extern void clEzTop_Create(void);
extern void clFlashViewer_Create(void);
extern void clFlow_Create(void);
extern void clLiveTest_Create(void);
extern void clMiyazaki_Create(void);
extern void clMiyoshiCardCreate_Ctor(void);
extern void clResult_Create(void);
extern void clSpriteViewer_Create(void);
extern void clYokome_Create(void);

const SceneDef main_rodata_80328C94[21] = {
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
