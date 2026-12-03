/* Deferred definitions follow reverse target order. The canonical scene base
 * uses its existing shared RTTI/name through the per-TU bridges. */
#include "game/types/clMnSystem01Battle.h"

static inline void AddInitialTask(FlowSceneList *l) {
    MnTaskManager_Add(l, clMnBackTask_Create(0), 2);
}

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

extern "C" clMnSystem01Battle *clMnSystem01Battle_Create(void) {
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
                if (Sci2Card_GetByteFlag1224()) {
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
            ClSound_PlayBgmStream(1, 0);
            clStream_setVolume(1, ClSound_GetBgmVolume());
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
