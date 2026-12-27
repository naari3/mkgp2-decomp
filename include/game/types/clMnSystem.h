#ifndef GAME_TYPES_CLMNSYSTEM_H
#define GAME_TYPES_CLMNSYSTEM_H

#include "game/clsound/ClSound.h"
#include "game/StrPcbDevice.h"
/*
 * 0x8020C974..0x8020D1C0: card mode root scene. Runs the card attract /
 * entry / menu tasks in turn and writes the chosen race settings back to the
 * globals when it goes away.
 */

#include "game/FlowScene.h"

#include "game/types/clMnSetting.h"

#include "game/types/RoundResult.h"

#include "game/types/clButtonLamp.h"

#include "game/types/clMnSystem01.h"

#include "game/types/clCardErrCheck.h"

#include "game/types/InputState.h"

extern "C" {
extern int g_cardMode;
extern void *teSingleton_clMenuInput_vtable_803FDF28[];
extern void *clMenuInput_vtable_803FDF40[];
#include "game/MemoryManager_Alloc.h"
#include "game/clMnSetting.h"
#include "game/SpriteHandle.h"
void SpriteHandle_TeardownHook(void);
void CreditHud_Load(void);
void ServiceMode_UpdateScheduleGate(void);
#include "game/clGame.h"
#include "game/BootDispatcher.h"
#include "game/main.h"
#include "game/Backup.h"
clSceneInterface *clCSSceneAttract_Create(void);
clMnSystem01 *clMnSystem01_Create(void);
void CGameCoin_ProcessInput(InputState *in);
void SetReverseRoundFlag(int flag);
void clRom_DumpListOverlay(void);
}

/* Builds the clMenuInput by hand: `new clMenuInput` here gets
 * clMnSystem01Battle's constructor inlined into clMnSystem01Battle_Create,
 * which the target calls (docs/open_work.md). */
static inline void CreateInputState() {
    InputState *p = (InputState *)Alloc(0x28);
    if (p != 0) {
        *(void **)p = teSingleton_clMenuInput_vtable_803FDF28;
        g_pInputState = p;
        *(void **)p = clMenuInput_vtable_803FDF40;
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

struct clMnSystem : clEzTopInterface, private clCardErrCheck {
    clSceneInterface *task;
    int state;
    clMnSystem();
    ~clMnSystem();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    void OnTaskDone(int st);
    void StartTask(int st);
};

#endif
