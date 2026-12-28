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

#include "game/types/clMenuInput.h"

extern "C" {
extern int g_cardMode;
#include "game/types/operator_new.h"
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
void CGameCoin_ProcessInput(clMenuInput *s);
void SetReverseRoundFlag(int flag);
void clRom_DumpListOverlay(void);
}

static inline void CreateInputState() { new clMenuInput; }

/* clMnSystem::state: the task the card mode root scene runs. Steps 1, 2
 * and 4 make no task and keep their numbers. */
enum MnSystemStep {
    MNSYSTEM_DONE = -1,
    MNSYSTEM_ATTRACT = 0,  /* clCSSceneAttract */
    MNSYSTEM_MENU = 3,     /* clMnSystem01 (the grand prix or battle menu) */
    MNSYSTEM_EJECT = 5     /* set while a card eject task runs */
};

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
