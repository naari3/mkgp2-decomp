/* Deferred emission follows reverse target address order. The secondary
 * clCardErrCheck is a private base, so its RTTI is absent from the public
 * base list while MWCC still emits its deleting-destructor adjustment. */
#include "game/singleton.h"
#include "game/types/clMnSystem.h"

extern "C" {
extern const unsigned int CardMenuRoot_RTTI_806D0310[2];
extern const unsigned int SceneBase_RTTI_806D0308[2];
void *__dynamic_cast(void *object, int offset, const void *toType, const void *fromType, int isReference);
}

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
        lbl_806D1A30 = 0;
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
            lbl_806D1A30 = SelectCardMode(cfg);
            if (GetInput() == 0) {
                CreateInputState();
            }
            if (!clStream_IsPlaying(1)) {
                ClSound_PlayBgmStream(1, 0);
                clStream_setVolume(1, ClSound_GetBgmVolume());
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
    fn_8011F86C();
    clRom_DumpListOverlay();
    if (clStream_IsPlaying(1)) {
        clStream_stop(1);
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
            clMnSystem01 *menu = static_cast<clMnSystem01 *>(__dynamic_cast(task, 0, CardMenuRoot_RTTI_806D0310, SceneBase_RTTI_806D0308, 0));
            mode = clMnSetting_GetInstance()->mode;
            chara = clMnSetting_GetInstance()->chara;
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
            if (clMnSetting_GetInstance()->flag194) {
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
