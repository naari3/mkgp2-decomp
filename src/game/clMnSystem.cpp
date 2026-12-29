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
#include "game/types/clMnSystem.h"
#include "game/types/clMenuInput.h"
#include "game/FlowScene.h"
#include "game/types/clMnSystem01.h"
#include "game/types/clMnSetting.h"
#include "game/clMnLabel.h"
#include "game/ModelBank.h"
#include "game/PCBCheck.h"
#include "game/types/clMnSystem01Single.h"
#include "game/types/clMnSystem01Battle.h"
#include "game/clGame.h"

int g_cardMode;

inline int RoundResult::SelectCardMode() {
    int mode = 1;
    if (hasNext) {
        mode = 2;
    }
    return mode;
}

clMnSystem::clMnSystem() : task(0), state(MNSYSTEM_ATTRACT) {
    clButtonLamp::GetInstance();
    clButtonLamp *d = clButtonLamp::GetInstance();
    d->enabled = 1;
    clMnSetting_GetInstance();
    RoundResult *cfg = RoundResult_GetInstance();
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
            if (!clStream_IsPlaying(BGM_SYS_SLT)) {
                ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
                clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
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
    g_roundItemChoices[0] = items[0];
    g_roundItemChoices[1] = items[1];
    g_roundItemChoices[2] = items[2];
    SpriteHandle_TeardownHook();
    clRom_DumpListOverlay();
    if (clStream_IsPlaying(BGM_SYS_SLT)) {
        clStream_stop(BGM_SYS_SLT);
    }
    SpriteHandle_ResetAll();
    clButtonLamp::Destroy();
    teSingleton<clMenuInput>::DeleteInstance();
}

extern "C" clSceneInterface *clMnSystem_Create(void) { return new clMnSystem; }

void clMnSystem::Destroy() { delete this; }

void clMnSystem::Update() {
    if (teSingleton<clMenuInput>::GetInstance()) {
        SINGLETON_INSTANCE(teSingleton<clMenuInput>::ms_instance)->ProcessInput();
    }
    if (task == 0) {
        int st = state;
        if (st == MNSYSTEM_DONE) {
            done = true;
        } else if (st != MNSYSTEM_EJECT) {
            StartTask(st);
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
            if (teSingleton<clMenuInput>::GetInstance()) {
                teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
            }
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
                {
                    clMnSetting *setting = clMnSetting_GetInstance(); /* the scope matters */
                    setting->role = 0;
                }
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

extern "C" {
clSceneInterface *clMnSystem01Battle_Create(void);
clSceneInterface *clMnSystem01Single_Create(void);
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

extern "C" clMnSystem01 *clMnSystem01_Create(void) { return new clMnSystem01; }

void clMnSystem01::Destroy() { delete this; }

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
    fade->Set(0xFF, 0, 0xF);
    ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
    list->AddInitialTask();
    int id = state;
    int mode;
    int chara;
    if (task == 0) {
        mode = clMnSetting_GetInstance()->mode;
        chara = clMnSetting_GetInstance()->chara;
        Factory(id, mode, chara);
    }
}

clMnSystem01Single::~clMnSystem01Single() {
    list->KillAll();
    clMnLabelManager_Free();
}

extern "C" clSceneInterface *clMnSystem01Single_Create(void) { return new clMnSystem01Single; }

void clMnSystem01Single::Destroy() { delete this; }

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
                fade->Set(0, 0xFF, 0xF);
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
                    fade->Set(0, 0xFF, 0xF);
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
                fade->Set(0, 0xFF, 0xF);
                state = MNFACTORY_NAMCAM;
            }
            break;
        case MNFACTORY_NAMCAM:
            fade->Set(0xFF, 0, 0xF);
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
            fade->Set(0, 0xFF, 0xF);
            break;
        }
        if (task != 0) {
            task->Destroy();
            task = 0;
        }
    }
}

/* The black fade over the screen, one step a frame. */
static inline void DrawFade(std::auto_ptr<clIntCounter> &fade) {
    ResCtrl ctrl;
    unsigned char a = fade->Value();
    ctrl.mode = RESCTRL_TEV_COLOR;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(a);
    ctrl.DrawOnce(7);
    fade->Step();
}

void clMnSystem01Single::Update() {
    clMnLabelManager_Update();
    list->Update();
    if (task == 0) {
        if (state == MNFACTORY_END && fade->Value() == 0xFF) {
            list->Kill(0);
            done = true;
        } else {
            int id = state;
            int mode;
            int chara;
            if (task == 0) {
                mode = clMnSetting_GetInstance()->mode;
                chara = clMnSetting_GetInstance()->chara;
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

void clMnSystem01Single::Draw() {
    list->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}

/* Same menuFactory machine for the battle menu. */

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
    fade->Set(0xFF, 0, 0xF);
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

extern "C" clSceneInterface *clMnSystem01Battle_Create(void) { return new clMnSystem01Battle; }

void clMnSystem01Battle::Destroy() { delete this; }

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
            fade->Set(0, 0xFF, 0xF);
            state = MNFACTORY_NAMCAM;
            break;
        case MNFACTORY_NAMCAM:
            fade->Set(0xFF, 0, 0xF);
            state = MNFACTORY_CLASS;
            break;
        case MNFACTORY_CLASS:
            state = 12;
            break;
        case 12:
            state = MNFACTORY_END;
            fade->Set(0, 0xFF, 0xF);
            break;
        }
        if (task != 0) {
            task->Destroy();
            task = 0;
        }
    }
}

void clMnSystem01Battle::Update() {
    if (!bgmStarted) {
        if (SyncSlot_GetRecv()->choice.bytes.phase == LINKPHASE_MENU) {
            ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
            clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
            bgmStarted = true;
        }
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
    list->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}
