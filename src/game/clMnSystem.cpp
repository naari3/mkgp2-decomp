/* The card menu scenes: clMnSystem, clMnSystem01 and its battle and grand
 * prix menus. Built with -inline deferred,noauto, so the definitions are in the
 * reverse of their .text order. The secondary clCardErrCheck base of
 * clMnSystem is private, so its RTTI is absent from the public base list while
 * MWCC still emits its deleting-destructor adjustment. */
#include "game/singleton.h"
#include "game/GameIds.h"
#include "game/types/clMnSystem.h"

int g_cardMode;


static inline int SelectCardMode(RoundResult *cfg) {
    int mode = 1;
    if (cfg->hasNext) mode = 2;
    return mode;
}

clMnSystem::clMnSystem() : task(0), state(0) {
    RoundResult *cfg;
    PcbLink_GetInstance();
    clButtonLamp *d = PcbLink_GetInstance();
    d->enabled = 1;
    clMnSetting_GetInstance();
    cfg = RoundResult_GetInstance();
    if (cfg->flagE == 0) {
        g_cardMode = 0;
        g_playConfirmed = 0;
        state = 0;
    } else {
        clMnCardInfo_Reset(clMnSetting_GetInstance());
        if (clMnSetting_GetInstance()->mode == 0) {
            g_ccClass = 2;
        }
        role = g_localPcbRole;
        g_playConfirmed = 1;
        if (cfg->flagF) {
            state = 1;
        } else {
            state = 3;
            g_cardMode = SelectCardMode(cfg);
            if (GetInput() == 0) {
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
    PcbLink_Destroy();
    delete (VObject *)g_pInputState;
    g_pInputState = 0;
}

extern "C" clMnSystem *clMnSystem_Create(void) {
    return new clMnSystem;
}

void clMnSystem::Destroy() {
    delete this;
}

void clMnSystem::Update() {
    if (GetInput()) {
        InputState *in = g_pInputState;
        CGameCoin_ProcessInput(SINGLETON_INSTANCE(in));
    }
    if (task == 0) {
        int st = state;
        if (st == -1) {
            done = true;
        } else if (st != 5) {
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
        state = 5;
    }
    UpdateScenes();
    StatusOutput_Update(PcbLink_GetInstance());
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
        case 0:
            DemoFlow_ResetTwoFlags();
            if (g_localPcbRole != 0) {
                role = 0;
                SetLocalPcbRole(0);
            }
            OperationClock_Commit();
            RaceFlow_ResetState_FullColdInit();
            clMnCardInfo_Reset(clMnSetting_GetInstance());
            task = clCSSceneAttract_Create();
            break;
        case 1:
            DemoFlow_ResetTwoFlags();
            break;
        case 2:
            DemoFlow_ResetTwoFlags();
            break;
        case 3:
            if (GetInput()) {
                InputState *in = GetInput();
                in->enabled = 1;
                in->held = 0;
                in->edge = 0;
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
        if (st == 3) {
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
        case 0:
            CreditHud_Load();
            ServiceMode_UpdateScheduleGate();
            if (GetInput() == 0) {
                CreateInputState();
            }
            if (clMnSetting_GetInstance()->standalone) {
                role = 0;
                SetLocalPcbRole(0);
                {
                    clMnSetting *st = clMnSetting_GetInstance();
                    st->role = 0;
                }
                StrPcb_ForceRun_Neutral(StrPcb_GetInstance());
                StrPcb_ResetCommands_Neutral(StrPcb_GetInstance(), 1);
                state = 3;
            } else {
                state = 1;
            }
            break;
        case 1:
            role = clMnSetting_GetInstance()->role;
            if (g_playConfirmed) {
                if (role > 0) {
                    mode = 2;
                    clMnSetting_GetInstance()->mode = mode;
                }
                state = 3;
            } else {
                state = 0;
            }
            break;
        case 2:
            role = clMnSetting_GetInstance()->role;
            if (g_playConfirmed) {
                state = 3;
            } else {
                state = 0;
            }
            break;
        case 3: {
            int i;
            for (i = 0; i < 3; i++) {
                items[i] = clMnSetting_GetInstance()->items[i];
            }
            state = 4;
            break;
        }
        case 4:
            state = -1;
            break;
        }
    }
}

#include "game/FlowScene.h"

#include "game/types/clMnSystem01.h"

#include "game/types/clMnSetting.h"

extern "C" {
void clMnLabelManager_Draw(void);
void ModelBank_Destroy(void);
void ModelBank_GetInstance(void);
void ItemModelSet_Destroy(void);
void ItemModelSet_GetInstance(void);
unsigned char PcbSyncTable_MyFlagIsSet(void);
clSceneInterface *clMnSystem01Battle_Create(void);
clSceneInterface *clMnSystem01Single_Create(void);
}

clMnSystem01::clMnSystem01() : task(0) {
    ModelBank_GetInstance();
    ItemModelSet_GetInstance();
    if (g_localPcbRole > 1 || PcbSyncTable_MyFlagIsSet() > 1) {
        mode = 2;
        clMnSetting_GetInstance()->mode = mode;
    } else {
        mode = 0;
        clMnSetting_GetInstance()->mode = mode;
    }
    if (clMnSetting_GetInstance()->mode == 2) {
        task = clMnSystem01Battle_Create();
    } else {
        task = clMnSystem01Single_Create();
    }
}

clMnSystem01::~clMnSystem01() {
    ItemModelSet_Destroy();
    ModelBank_Destroy();
}

extern "C" clMnSystem01 *clMnSystem01_Create(void) {
    return new clMnSystem01;
}

void clMnSystem01::Destroy() {
    delete this;
}

void clMnSystem01::Update() {
    if (task != 0) {
        if (!task->done) {
            task->Update();
        } else {
            int i;
            mode = clMnSetting_GetInstance()->mode;
            character = clMnSetting_GetInstance()->chara;
            cup = clMnSetting_GetInstance()->cup;
            longRound = clMnSetting_GetInstance()->longRound;
            variant = clMnSetting_GetInstance()->variant;
            reverse = clMnSetting_GetInstance()->reverse;
            roundIndex = clMnSetting_GetInstance()->roundIndex;
            for (i = 0; i < 3; i++) {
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

#include "game/types/clMnSystem01Single.h"

static inline void AddInitialTask(FlowSceneList *l) {
    MnTaskManager_Add(l, clMnBackTask_Create(0), 2);
}

clMnSystem01Single::clMnSystem01Single() : list(new clMnTaskManager), fade(new clIntCounter), task(0), state(0) {
    clMnLabelManager_Load(0);
    clMnLabel_Add(0);
    switch (g_cardMode) {
    case 1:
        state = 0xB;
        SetMode(g_gameMode);
        break;
    case 2: {
        state = 0xB;
        SetMode(g_gameMode);
        SetCup(g_cupId);
        break;
    }
    default:
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            state = 1;
        } else {
            state = 2;
        }
        break;
    }
    TweenI_Set(fade.p, 0xFF, 0, 0xF);
    ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
    clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
    AddInitialTask(list.p);
    {
        /* Keep the initial dispatch in this constructor: its locals share
         * registers with the earlier mode and cup selections. */
        int id;
        int mode;
        int chara;
        id = state;
        if (task == 0) {
            mode = clMnSetting_GetInstance()->mode;
            chara = clMnSetting_GetInstance()->chara;
            switch (id) {
            case 0:
            case 2:
            case 3:
            case 4:
            case 6:
            case 12:
                break;
            case 1:
                task = clMnCard_Create();
                break;
            case 5:
                clMnLabel_Select(0xF);
                task = clCSSceneCardBrowse_Create();
                break;
            case 7:
                if (TweenI_GetValue(fade.p) == 0xFF) {
                    TweenI_Set(fade.p, 0, 0, 1);
                    task = clEzNamCam2_Create(chara, 0);
                }
                break;
            case 11:
                if (PlayerData_AllCupsCleared3rd(&g_playerData, g_ccClass) == 1) {
                    SetCC(true);
                } else {
                    SetCC(false);
                }
                break;
            default:
                task = 0;
                break;
            }
        }
    }
}

clMnSystem01Single::~clMnSystem01Single() {
    MnTaskManager_KillAll(list.p);
    clMnLabelManager_Free();
}

extern "C" clSceneInterface *clMnSystem01Single_Create(void) {
    return new clMnSystem01Single;
}

void clMnSystem01Single::Destroy() {
    delete this;
}

void clMnSystem01Single::OnTaskDone(int st) {
    if (task != 0) {
        PlayerData *pd = &g_playerData;
        switch (st) {
        case 0:
            state = 0xB;
            break;
        case 1:
            if (Sci2Card_GetUnpackStatusCode() == 2 || Sci2Card_GetUnpackStatusCode() == 4) {
                state = 5;
            } else {
                state = 2;
            }
            break;
        case 2:
            pd->variant = clMnSetting_GetInstance()->chara;
            if (Sci2Card_GetUnpackStatusCode() == 1) {
                state = 3;
            } else if (g_playerData.camera == 0) {
                state = 0;
            } else {
                TweenI_Set(fade.p, 0, 0xFF, 0xF);
                state = 7;
            }
            break;
        case 3:
            clMnCardInfo_CopyName(clMnSetting_GetInstance(), pd);
            state = 5;
            card_force_backup_now();
            break;
        case 4:
            if (!Sci2Card_IsCardInReader()) {
                if (g_playerData.camera == 0) {
                    state = 0;
                } else {
                    TweenI_Set(fade.p, 0, 0xFF, 0xF);
                    state = 7;
                }
            } else {
                state = 5;
            }
            break;
        case 5:
            if (pd->camera == 0) {
                state = 0;
            } else {
                TweenI_Set(fade.p, 0, 0xFF, 0xF);
                state = 7;
            }
            break;
        case 7:
            TweenI_Set(fade.p, 0xFF, 0, 0xF);
            state = 0;
            break;
        case 6:
            state = 0xB;
            break;
        case 11:
            state = 0xC;
            break;
        case 12:
            state = -1;
            TweenI_Set(fade.p, 0, 0xFF, 0xF);
            break;
        }
        if (task != 0) {
            task->Destroy();
            task = 0;
        }
    }
}

void clMnSystem01Single::Update() {
    clMnLabelManager_Update();
    list.p->Update();
    if (task == 0) {
        if (state == -1 && TweenI_GetValue(fade.p) == 0xFF) {
            clMnTaskManager_Kill(list.p, 0);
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
    ResCtrl ctrl;
    unsigned char a = TweenI_GetValue(fade.p);
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(a);
    SpriteHandle_DrawOnce(&ctrl, 7);
    fade.p->Step();
}

void clMnSystem01Single::Draw() {
    list.p->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}

/* Same menuFactory machine for the battle menu. */
#include "game/types/clMnSystem01Battle.h"
#include "game/clGame.h"

clMnSystem01Battle::clMnSystem01Battle() : list(new clMnTaskManager), fade(new clIntCounter), task(0), state(0) {
    clMnLabelManager_Load(0);
    clMnLabel_Add(0);
    if (GetInput() == 0) {
        CreateInputState();
    }
    if (ServiceEnable_Get() && !ServiceValue_Get()) {
        state = 1;
    } else {
        state = 2;
    }
    TweenI_Set(fade.p, 0xFF, 0, 0xF);
    if (SyncSlot_GetHostSend() != 0) {
        SyncSlot_GetHostSend()->kind = 1;
    }
    bgmStarted = false;
    AddInitialTask(list.p);
    Factory();
}

clMnSystem01Battle::~clMnSystem01Battle() {
    MnTaskManager_KillAll(list.p);
    clMnLabelManager_Free();
}

extern "C" clSceneInterface *clMnSystem01Battle_Create(void) {
    return new clMnSystem01Battle;
}

void clMnSystem01Battle::Destroy() {
    delete this;
}

void clMnSystem01Battle::OnTaskDone(int st) {
    if (task != 0) {
        PlayerData *pd = &g_playerData;
        switch (st) {
        case 0:
            if (ServiceEnable_Get() && !ServiceValue_Get()) {
                if (Sci2Card_IsCardInReader()) {
                    state = 4;
                } else {
                    state = 1;
                }
            } else {
                state = 4;
            }
            break;
        case 1:
            if (Sci2Card_GetUnpackStatusCode() == 2 || Sci2Card_GetUnpackStatusCode() == 4 ||
                Sci2Card_GetUnpackStatusCode() == 5) {
                state = 4;
            } else {
                state = 2;
            }
            break;
        case 2:
            pd->variant = clMnSetting_GetInstance()->chara;
            if (Sci2Card_GetUnpackStatusCode() == 1) {
                state = 3;
            } else {
                state = 4;
            }
            break;
        case 3:
            clMnCardInfo_CopyName(clMnSetting_GetInstance(), pd);
            state = 4;
            break;
        case 4:
        case 5:
            TweenI_Set(fade.p, 0, 0xFF, 0xF);
            state = 7;
            break;
        case 7:
            TweenI_Set(fade.p, 0xFF, 0, 0xF);
            state = 0xB;
            break;
        case 11:
            state = 0xC;
            break;
        case 12:
            state = -1;
            TweenI_Set(fade.p, 0, 0xFF, 0xF);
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
        if (SyncSlot_GetRecv()->kind == 1) {
            ClSound_PlayBgmStream(BGM_SYS_SLT, 0);
            clStream_setVolume(BGM_SYS_SLT, ClSound_GetBgmVolume());
            bgmStarted = true;
        }
    }
    clMnLabelManager_Update();
    list.p->Update();
    if (task == 0) {
        if (state == -1 && TweenI_GetValue(fade.p) == 0xFF) {
            clMnTaskManager_Kill(list.p, 0);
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
    ResCtrl ctrl;
    unsigned char a = TweenI_GetValue(fade.p);
    ctrl.mode = 2;
    ctrl.SetSize(640.0f, 480.0f);
    ctrl.Show(320.0f, 240.0f, 1.0f);
    ctrl.SetColor(a);
    SpriteHandle_DrawOnce(&ctrl, 7);
    fade.p->Step();
}

void clMnSystem01Battle::Draw() {
    list.p->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
}
