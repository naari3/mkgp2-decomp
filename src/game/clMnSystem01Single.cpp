#include "game/types/clMnSystem01Single.h"

void clMnSystem01Single::Draw() {
    list.p->Draw();
    if (task != 0) {
        task->Draw();
    }
    SpriteHandle_DrawAllLayersThunk2();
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
            if (!Sci2Card_GetByteFlag1224()) {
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

void clMnSystem01Single::Destroy() {
    delete this;
}

extern "C" clMnSystem01Single *clMnSystem01Single_Create(void) {
    return new clMnSystem01Single;
}

clMnSystem01Single::~clMnSystem01Single() {
    MnTaskManager_KillAll(list.p);
    clMnLabelManager_Free();
}


static inline void AddInitialTask(FlowSceneList *l) {
    MnTaskManager_Add(l, clMnBackTask_Create(0), 2);
}

clMnSystem01Single::clMnSystem01Single() : list(new clMnTaskManager), fade(new clIntCounter), task(0), state(0) {
    clMnLabelManager_Load(0);
    clMnLabel_Add(0);
    switch (lbl_806D1A30) {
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
    ClSound_PlayBgmStream(1, 0);
    clStream_setVolume(1, ClSound_GetBgmVolume());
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
