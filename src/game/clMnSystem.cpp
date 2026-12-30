/* The card menu scenes: clMnSystem, clMnSystem01 and its battle and grand
 * prix menus. Built with -inline deferred,auto, so the definitions are in the
 * reverse of their .text order. The secondary clCardErrCheck base of
 * clMnSystem is private, so its RTTI is absent from the public base list while
 * MWCC still emits its deleting-destructor adjustment. */
#include "game/clMnSystem.h"
#include "game/singleton.h"
#include "game/types/StrPcb.h"
#include "game/types/ResCtrl.h"
#include "game/CardRwResult.h"
#include "game/GameIds.h"
#include "game/types/clMenuInput.h"
#include "game/FlowScene.h"
#include "game/types/clMnSystem01.h"
#include "game/clMnSetting.h"
#include "game/clMnLabel.h"
#include "game/ModelBank.h"
#include "game/PCBCheck.h"
#include "game/types/clMnSystem01Single.h"
#include "game/types/clMnSystem01Battle.h"
#include "game/clGame.h"
#include "game/clsound/ClSound.h"
#include "game/MenuFade.h"
#include "game/MenuInputReset.h"

int g_cardMode;

/* The card mode for the next menu: 2 when another round follows, else 1. */
inline int clRsInfomation::SelectCardMode() {
    int mode = 1;
    if (hasNext) {
        mode = 2;
    }
    return mode;
}

/* Starts in attract mode, or, when a round result asks for it, goes
 * straight to the menu (playing its music) or to state 1. */
clMnSystem::clMnSystem() : task(0), state(MNSYSTEM_ATTRACT) {
    clButtonLamp::GetInstance();
    clButtonLamp::GetInstance()->SetEnabled(1);
    clMnSetting_GetInstance();
    clRsInfomation *cfg = RoundResult_GetInstance();
    if (cfg->flagE == 0) {
        g_cardMode = 0;
        g_playConfirmed = 0;
        state = MNSYSTEM_ATTRACT;
    } else {
        clMnSetting_GetInstance()->Reset();
        if (clMnSetting_GetInstance()->mode == GAMEMODE_GP) {
            g_ccClass = CCCLASS_150;
        }
        role = g_localPcbRole;
        g_playConfirmed = 1;
        if (cfg->flagF) {
            state = 1;
        } else {
            state = MNSYSTEM_MENU;
            g_cardMode = cfg->SelectCardMode();
            if (teSingleton<clMenuInput>::GetInstance() == 0) {
                CreateInputState();
            }
            if (!clSound::isStreamPlaying(BGM_SYS_SLT)) {
                clSound::playBgm(BGM_SYS_SLT);
            }
        }
    }
    StartTask(state);
}

clMnSystem::~clMnSystem() {
    g_cupId = cup;
    g_longRoundFlag = longRound;
    SetReverseRoundFlag(reverse);
    g_courseVariantIdx = variant;
    g_roundIndex = roundIndex;
    for (int i = 0; i < 3; i++) {
        g_roundItemChoices[i] = items[i];
    }
    SpriteHandle_TeardownHook();
    clRom_DumpListOverlay();
    clSound::stopStreamIfPlaying(BGM_SYS_SLT);
    SpriteHandle_ResetAll();
    clButtonLamp::Destroy();
    teSingleton<clMenuInput>::DeleteInstance();
}

clSceneInterface *clMnSystem_Create(void) { return new clMnSystem; }

void clMnSystem::Destroy() { delete this; }

/* Reads the menu input, starts the task of the current step, runs it and
 * moves on when it is done; a card eject task interrupts any step. */
void clMnSystem::Update() {
    if (teSingleton<clMenuInput>::GetInstance()) {
        SINGLETON_INSTANCE(teSingleton<clMenuInput>::ms_instance)->ProcessInput();
    }
    if (task == 0) {
        if (state == MNSYSTEM_DONE) {
            done = true;
        } else if (state != MNSYSTEM_EJECT) {
            StartTask(state);
        }
    }
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            OnTaskDone(state);
        }
    }
    if (HasEjectTask()) {
        if (task != 0) {
            OnTaskDone(state);
        }
        state = MNSYSTEM_EJECT;
    }
    UpdateScenes();
    clButtonLamp::GetInstance()->Update();
}

void clMnSystem::Draw() {
    if (task != 0) {
        task->Draw();
    }
    DrawScenes();
    SpriteHandle_DrawAllLayersThunk2();
}

/* Makes the task of step st: the attract scene (resetting the race state
 * and the menu settings) or the menu; steps 1, 2 and 4 make none. */
void clMnSystem::StartTask(int st) {
    if (task == 0) {
        Frame_PostDrawOverlay();
        Frame_UpdatePerFrameState();
        switch (st) {
        case MNSYSTEM_ATTRACT:
            DemoFlow_ResetTwoFlags();
            if (g_localPcbRole != PCBROLE_NONE) {
                role = 0;
                SetLocalPcbRole(PCBROLE_NONE);
            }
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            clMnSetting_GetInstance()->Reset();
            task = clCSSceneAttract_Create();
            break;
        case 1:
            DemoFlow_ResetTwoFlags();
            break;
        case 2:
            DemoFlow_ResetTwoFlags();
            break;
        case MNSYSTEM_MENU:
            MenuInput_Enable();
            task = clMnSystem01_Create();
            break;
        case 4:
            break;
        default:
            task = 0;
            break;
        }
    }
}

/* Keeps the menu's choices, destroys the task and picks the next step:
 * after the attract the menu (standalone) or step 1, after steps 1 and 2
 * the menu once play is confirmed (versus with a role), after the menu step
 * 4, then done. */
void clMnSystem::OnTaskDone(int st) {
    if (task != 0) {
        if (st == MNSYSTEM_MENU) {
            clMnSystem01 *menu = static_cast<clMnSystem01 *>(dynamic_cast<clEzTopInterface *>(task));
            mode = clMnSetting_GetInstance()->mode;
            character = clMnSetting_GetInstance()->chara;
            cup = menu->cup;
            longRound = menu->longRound;
            variant = menu->variant;
            reverse = menu->reverse;
            roundIndex = menu->roundIndex;
        }
        task->Destroy();
        task = 0;
        switch (st) {
        case MNSYSTEM_ATTRACT:
            CreditHud_Load();
            ServiceMode_UpdateScheduleGate();
            if (teSingleton<clMenuInput>::GetInstance() == 0) {
                CreateInputState();
            }
            if (clMnSetting_GetInstance()->standalone) {
                role = 0;
                SetLocalPcbRole(PCBROLE_NONE);
                clMnSetting *setting = clMnSetting_GetInstance();
                setting->role = 0;
                StrPcb_GetInstance()->ForceRunNeutral();
                StrPcb_GetInstance()->ResetCommandsNeutral(1);
                state = MNSYSTEM_MENU;
            } else {
                state = 1;
            }
            break;
        case 1:
            role = clMnSetting_GetInstance()->role;
            if (g_playConfirmed) {
                if (role > 0) {
                    mode = GAMEMODE_VS;
                    clMnSetting_GetInstance()->mode = mode;
                }
                state = MNSYSTEM_MENU;
            } else {
                state = MNSYSTEM_ATTRACT;
            }
            break;
        case 2:
            role = clMnSetting_GetInstance()->role;
            if (g_playConfirmed) {
                state = MNSYSTEM_MENU;
            } else {
                state = MNSYSTEM_ATTRACT;
            }
            break;
        case MNSYSTEM_MENU: {
            for (int i = 0; i < 3; i++) {
                items[i] = clMnSetting_GetInstance()->items[i];
            }
            state = 4;
            break;
        }
        case 4:
            state = MNSYSTEM_DONE;
            break;
        }
    }
}

clSceneInterface *clMnSystem01Battle_Create(void);
clSceneInterface *clMnSystem01Single_Create(void);
extern "C" {
}

clMnSystem01::clMnSystem01() : task(0) {
    ModelBank_GetInstance();
    ItemModelSet_GetInstance();
    if (g_localPcbRole > 1 || PcbSyncTable_MyFlagIsSet() > 1) {
        mode = GAMEMODE_VS;
        clMnSetting_GetInstance()->mode = mode;
    } else {
        mode = GAMEMODE_GP;
        clMnSetting_GetInstance()->mode = mode;
    }
    if (clMnSetting_GetInstance()->mode == GAMEMODE_VS) {
        task = clMnSystem01Battle_Create();
    } else {
        task = clMnSystem01Single_Create();
    }
}

clMnSystem01::~clMnSystem01() {
    ItemModelSet_Destroy();
    ModelBank_Destroy();
}

clMnSystem01 *clMnSystem01_Create(void) { return new clMnSystem01; }

void clMnSystem01::Destroy() { delete this; }

/* Runs the grand prix or battle menu and, when it is done, copies the
 * settings it made. */
void clMnSystem01::Update() {
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            mode = clMnSetting_GetInstance()->mode;
            character = clMnSetting_GetInstance()->chara;
            cup = clMnSetting_GetInstance()->cup;
            longRound = clMnSetting_GetInstance()->longRound;
            variant = clMnSetting_GetInstance()->variant;
            reverse = clMnSetting_GetInstance()->reverse;
            roundIndex = clMnSetting_GetInstance()->roundIndex;
            for (int i = 0; i < 3; i++) {
                items[i] = clMnSetting_GetInstance()->items[i];
            }
            delete task;
            task = 0;
            done = true;
        }
    }
}

void clMnSystem01::Draw() {
    clMnLabelManager_Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}

inline void clMnTaskManager::AddInitialTask() { Add(clMnBackTask_Create(0), 2); }

clMnSystem01Single::clMnSystem01Single() : list(new clMnTaskManager), fade(new clIntCounter), task(0), state(0) {
    clMnLabelManager_Load(0);
    clMnLabel_Add(0);
    switch (g_cardMode) {
    case 1:
        KeepMode();
        break;
    case 2:
        KeepMode();
        SetCup(g_cupId);
        break;
    default:
        SelectFirstState();
        break;
    }
    fade->Set(255, 0, 15);
    clSound::playBgm(BGM_SYS_SLT);
    list->AddInitialTask();
    int id = state;
    if (task == 0) {
        int mode = clMnSetting_GetInstance()->mode;
        int chara = clMnSetting_GetInstance()->chara;
        Factory(id, mode, chara);
    }
}

clMnSystem01Single::~clMnSystem01Single() {
    list->KillAll();
    clMnLabelManager_Free();
}

clSceneInterface *clMnSystem01Single_Create(void) { return new clMnSystem01Single; }

void clMnSystem01Single::Destroy() { delete this; }

/* The grand prix menu's next step: card, then the card browser (a valid
 * card) or the character and name, then the face photo when the camera is
 * on, then the class, step 12 and the end. */
void clMnSystem01Single::OnTaskDone(int st) {
    if (task != 0) {
        PlayerData *pd = &g_playerData;
        switch (st) {
        case 0:
            state = MNFACTORY_CLASS;
            break;
        case MNFACTORY_CARD:
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_VALID ||
                Sci2Card_GetUnpackStatusCode() == CARDREAD_REWRITTEN) {
                state = MNFACTORY_CARD_BROWSE;
            } else {
                state = MNFACTORY_CHARA;
            }
            break;
        case MNFACTORY_CHARA:
            pd->lastCharacter = clMnSetting_GetInstance()->chara;
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NEW_CARD) {
                state = MNFACTORY_NAME;
            } else if (g_playerData.camera == 0) {
                state = 0;
            } else {
                fade->Set(0, 255, 15);
                state = MNFACTORY_NAMCAM;
            }
            break;
        case MNFACTORY_NAME:
            clMnSetting_GetInstance()->CopyName(pd);
            state = MNFACTORY_CARD_BROWSE;
            card_force_backup_now();
            break;
        case 4:
            if (!Sci2Card_IsCardInReader()) {
                if (g_playerData.camera == 0) {
                    state = 0;
                } else {
                    fade->Set(0, 255, 15);
                    state = MNFACTORY_NAMCAM;
                }
            } else {
                state = MNFACTORY_CARD_BROWSE;
            }
            break;
        case MNFACTORY_CARD_BROWSE:
            if (pd->camera == 0) {
                state = 0;
            } else {
                fade->Set(0, 255, 15);
                state = MNFACTORY_NAMCAM;
            }
            break;
        case MNFACTORY_NAMCAM:
            fade->Set(255, 0, 15);
            state = 0;
            break;
        case 6:
            state = MNFACTORY_CLASS;
            break;
        case MNFACTORY_CLASS:
            state = 12;
            break;
        case 12:
            state = MNFACTORY_END;
            fade->Set(0, 255, 15);
            break;
        }
        if (task != 0) {
            task->Destroy();
            task = 0;
        }
    }
}

/* Makes the step's sub scene when there is none (the end waits for the
 * fade to black), runs it, and moves on when it is done. */
void clMnSystem01Single::Update() {
    clMnLabelManager_Update();
    list->Update();
    if (task == 0) {
        if (state == MNFACTORY_END && fade->Value() == 0xFF) {
            list->Kill(0);
            done = true;
        } else {
            int id = state;
            if (task == 0) {
                int mode = clMnSetting_GetInstance()->mode;
                int chara = clMnSetting_GetInstance()->chara;
                Factory(id, mode, chara);
            }
        }
    }
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            OnTaskDone(state);
        }
    }
    DrawFade(fade);
}

static inline void DrawTasks(std::auto_ptr<clMnTaskManager> &list, clSceneInterface *&task) {
    list->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}

void clMnSystem01Single::Draw() {
    DrawTasks(list, task);
}

/* The battle menu starts with the card, or without a card reader with the
 * character. */

clMnSystem01Battle::clMnSystem01Battle() : list(new clMnTaskManager), fade(new clIntCounter), task(0), state(0) {
    clMnLabelManager_Load(0);
    clMnLabel_Add(0);
    if (teSingleton<clMenuInput>::GetInstance() == 0) {
        CreateInputState();
    }
    if (CardRwAvailable_Get() && !CardRwOff_Get()) {
        state = MNFACTORY_CARD;
    } else {
        state = MNFACTORY_CHARA;
    }
    fade->Set(255, 0, 15);
    if (SyncSlot_GetHostSend() != 0) {
        SyncSlot_GetHostSend()->choice.bytes.phase = LINKPHASE_MENU;
    }
    bgmStarted = false;
    list->AddInitialTask();
    Factory();
}

clMnSystem01Battle::~clMnSystem01Battle() {
    list->KillAll();
    clMnLabelManager_Free();
}

clSceneInterface *clMnSystem01Battle_Create(void) { return new clMnSystem01Battle; }

void clMnSystem01Battle::Destroy() { delete this; }

/* The battle menu's next step: card, character, name, then the face photo,
 * the class, step 12 and the end. */
void clMnSystem01Battle::OnTaskDone(int st) {
    if (task != 0) {
        PlayerData *pd = &g_playerData;
        switch (st) {
        case 0:
            if (CardRwAvailable_Get() && !CardRwOff_Get()) {
                if (Sci2Card_IsCardInReader()) {
                    state = 4;
                } else {
                    state = MNFACTORY_CARD;
                }
            } else {
                state = 4;
            }
            break;
        case MNFACTORY_CARD:
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_VALID ||
                Sci2Card_GetUnpackStatusCode() == CARDREAD_REWRITTEN ||
                Sci2Card_GetUnpackStatusCode() == CARDREAD_NO_PLAYS) {
                state = 4;
            } else {
                state = MNFACTORY_CHARA;
            }
            break;
        case MNFACTORY_CHARA:
            pd->lastCharacter = clMnSetting_GetInstance()->chara;
            if (Sci2Card_GetUnpackStatusCode() == CARDREAD_NEW_CARD) {
                state = MNFACTORY_NAME;
            } else {
                state = 4;
            }
            break;
        case MNFACTORY_NAME:
            clMnSetting_GetInstance()->CopyName(pd);
            state = 4;
            break;
        case 4:
        case 5:
            fade->Set(0, 255, 15);
            state = MNFACTORY_NAMCAM;
            break;
        case MNFACTORY_NAMCAM:
            fade->Set(255, 0, 15);
            state = MNFACTORY_CLASS;
            break;
        case MNFACTORY_CLASS:
            state = 12;
            break;
        case 12:
            state = MNFACTORY_END;
            fade->Set(0, 255, 15);
            break;
        }
        if (task != 0) {
            task->Destroy();
            task = 0;
        }
    }
}

/* As clMnSystem01Single::Update, starting the menu music once the link
 * reaches the menu phase. */
void clMnSystem01Battle::Update() {
    if (!bgmStarted && SyncSlot_GetRecv()->choice.bytes.phase == LINKPHASE_MENU) {
        clSound::playBgm(BGM_SYS_SLT);
        bgmStarted = true;
    }
    clMnLabelManager_Update();
    list->Update();
    if (task == 0) {
        if (state == MNFACTORY_END && fade->Value() == 0xFF) {
            list->Kill(0);
            done = true;
        } else {
            Factory();
        }
    }
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            OnTaskDone(state);
        }
    }
    DrawFade(fade);
}

void clMnSystem01Battle::Draw() {
    DrawTasks(list, task);
}
