/* The program's main file: the scene table, main() and the three small
 * scenes defined with it (clTitle, clStageSelect, clSeqEnding; one header
 * each). SceneTable.c, DemoFlow_ResetTwoFlags.c, main.c and
 * GameMode_TitleSelect.cpp until 2026-12-27: the scene names and the last
 * scene's text share one run of .sdata2 (0x806D4EE8..0x806D4F3C, no 8-byte
 * boundary between them).
 *
 * Built with -sym on: each scene header gets its own .text, its inline
 * virtuals are generated after every create function, last scene first, and
 * the class data comes out in reverse. */
#include "game/sprite/Sprite.h"
#include "game/singleton.h"

#include "game/types/clSceneInterface.h"

#include "game/types/InputState.h"

#include "game/types/clJobRunner.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/FlowDispatcher.h"

extern "C" {
#include "game/main.h"
#include "game/BootDispatcher.h"
#include "game/Profiler.h"
#include "game/clFlow.h"
#include "game/ChallengeDemo_Create.h"
#include "game/clFlashViewer.h"
#include "game/RaceHudTransition.h"
#include "game/SceneCreators.h"
#include "game/clSpriteViewer.h"
#include "game/clYokome.h"
#include "game/MemoryManager_Alloc.h"
/* dolphin/demo/DEMOPuts.h needs MSL's <stdarg.h>, which is not on the game units' include path */
#include "dolphin/demo/DEMOPuts.h"
#include "game/clCSSceneCreators.h"
#include "game/SpriteHandle.h"
#include "game/clMenuInput.h"
#include "game/MenuInput.h"
#include "game/clGame.h"
}

/* The scene table main() hands to FlowDispatcher_Create: each entry is a
 * scene's constructor, its name in the debug scene list and its flags. */
extern const FlowEntry g_sceneDefs[21] = {
    { GameMode_Title_Ctor, "Title", 0x10000 },
    { GameMode_StageSelect_Ctor, "ModeSelect", 0x10000 },
    { clEzTop_Create, "Game", 0x1000000 },
    { clFlow_Create, "kart2", 0x1000000 },
    { GameMode_DispatchSceneInit, "GameMain", 0x10000 },
    { VolumeCalibration_Ctor, "Cab", 0 },
    { VSModeIntro_Ctor, "Miyoshi", 0x1000000 },
    { clMiyoshi_Create, "Miyoshi->main", 0x10000 },
    { YamanaScene_Create, "Yamana", 0 },
    { clHidaka_Create, "Hidaka", 0 },
    { clYokome_Create, "Yokome", 0 },
    { clMiyazaki_Create, "Miyazaki", 0 },
    { OpenFullServiceMenu, "TestMode", 0 },
    { clResult_Create, "result", 0x10000 },
    { ChallengeDemo_Create, "miyazaki>cdemo", 0x10000 },
    { MiniGame_CreateByCupId, "miyazaki>cmain", 0x10000 },
    { clSpriteViewer_Create, "Sprite Viewer", 0 },
    { clFlashViewer_Create, "Flash  Viewer", 0 },
    { clLiveTest_Create, "Live Test", 0 },
    { GameMode_Ending_Ctor, "Ending", 0 },
    { 0, 0, 0 }
};

extern "C" {
unsigned char g_yesNoHideButtonText;
int DemoFlow_ResetTwoFlags_bss_806D14A4; /* only ever cleared, here */

void DemoFlow_ResetTwoFlags(void)
{
    g_yesNoHideButtonText = 0;
    DemoFlow_ResetTwoFlags_bss_806D14A4 = 0;
}
}

/* 0x800AC894: boot, build the scene dispatcher (test mode when the boot
 * asked for it), run the game loop, shut down. Called from __start.
 * It returns nothing in the original; other compilers insist on int. */
#ifdef __MWERKS__
void
#else
int
#endif
main(void)
{
    unsigned char serviceMode[16]; /* BootDispatcher sets [0] to 1 for test mode */
    FlowDispatcher *dispatcher;
    int mode;

    BootDispatcher(serviceMode);
    DeadCounters_PostBootReset();
    mode = 3;
    if (serviceMode[0] == 1) {
        mode = 12;
    }
    dispatcher = FlowDispatcher_Create(g_sceneDefs, mode);
    MainGameLoop(dispatcher);
    delete dispatcher;
    Game_Shutdown();
}

static inline InputState *input_state(void)
{
    return SINGLETON_INSTANCE(g_pInputState);
}

static inline void CreateInputState(void)
{
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        *(void **)p = teSingleton_clMenuInput_vtable_803FDF28; /* the base, then the class table, as `new clMenuInput` would */
        g_pInputState = p;
        *(void **)p = clMenuInput_vtable_803FDF40; /* the base, then the class table, as `new clMenuInput` would */
        p->enabled = 0;
        p->flag5 = 1;
        p->armed = 1;
        p->notch = 0;
        p->idleTimer = 0;
        p->cooldown = 0;
        p->dir = INPUT_STEP_NONE;
        p->held = 0;
        p->edge = 0;
        p->buttons = 0;
        p->prevButtons = 0;
    }
}

#include "game/types/clTitle.h"
#include "game/types/clStageSelect.h"
#include "game/types/clSeqEnding.h"
