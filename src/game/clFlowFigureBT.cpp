/*
 * 0x8020D1C0..0x8020DAA0: card attract flow. Shows the "insert card / press
 * start" screen, waits for a credit and picks the next sync target.
 */

#include "game/FlowScene.h"
#include "game/os_time.h"

#include "game/types/Sprite.h"

#include "game/types/clInputInterface.h"
typedef clInputInterface InputPlayer;

/* Flow base (ctor InitializeFrameSelection, dtor __dt__13clFlowProcessFv). */
#include "game/types/clFlowProcess.h"

extern "C" {
extern unsigned char g_noCreditAtTitle;
extern int g_pcbCreditChanged;
extern int g_gameMode;
int g_figureBTPeerCountFrames[5] = {
    6936, 6937, 6938, 6939, 7874
};
void *GetInputManager(void);
InputPlayer *InputMgr_GetPlayer(void *mgr, int index);
void SetRumbleMode(int a, int b, int c);
void RumbleUpdate(void);
void InitRumbleController(int arg);
int PcbSync_CountPeersAtSyncTargetPair_1_or_2(void);
signed char PcbSync_AnyPeerAtState5(void);
int CountPeersInBattleWithRole(int role);
float PcbSyncTable_GetMyValue(void);
void SetSyncTarget(int target);
void SetLocalPcbRole(int role);
void SetTimerModeEnabled(int on);
unsigned char CreditMgr_AcceptorIsAbsent(void);
unsigned char CreditMgr_TryConfirmPlay(int slot);
void PlayStats_IncSinglePlayJoin(void);
void PlayStats_BeginPlaySession(void);
void PlaySoundDSP(int id);
void FlowTimer_Set(float v);
void PreloadResource(int id);
void ReleaseResource(int id);
void SetRumbleOutput(int a, int b);
void DestroyRumbleController(void);
void SpriteAnim_Draw(Sprite *sprite);
void SprSlot_Create(int id, int a, int b, int c, int d);
void SprSlot_SetPos(float x, float y);
void SprSlot_Commit(void);
unsigned char Sprite_AdvanceAnim(Sprite *sprite, float dt);
void Sprite_SetAnimParam(Sprite *sprite, short id, short value);
void Sprite_SetAnimTime(Sprite *sprite, float t);
void Sprite_Destroy(Sprite *sprite, int del);
}

#include "game/types/clFlowFigureBT.h"

inline void clFlowFigureBT::CheckCoins() {
    if (coins != CreditMgr_GetCoinCount(0, -1)) {
        g_pcbCreditChanged = 1;
    }
}

int clFlowFigureBT::Step() {
    InputPlayer *in;
    unsigned char go;

    if (state != -1) {
        return state;
    }
    in = InputMgr_GetPlayer(GetInputManager(), 0);
    if (in->IsHeld(0x400)) {
        SetRumbleMode(1, 1, 1);
    }
    go = 0;
    if (wait != 0) {
        wait--;
    } else if (GetInput()->held == 1) {
        go = 1;
    }
    if (!g_noCreditAtTitle) {
        if (coins != CreditMgr_GetCoinCount(0, -1)) {
            go = 1;
        }
    }
    if (sync <= 0.0f || PcbSync_CountPeersAtSyncTargetPair_1_or_2() == 0) {
        state = 2;
        SetSyncTarget(state);
        SetLocalPcbRole(0);
    } else if (go) {
        unsigned char ok = 0;
        if (CreditMgr_AcceptorIsAbsent()) {
            ok = 1;
            PlayStats_IncSinglePlayJoin();
            PlayStats_BeginPlaySession();
        } else if (CreditMgr_TryConfirmPlay(0)) {
            ok = 1;
        }
        if (ok) {
            SetRumbleMode(0, 1, 1);
            if (sync <= 0.5f || in->GetHeld(0x400)) {
                SetLocalPcbRole(0);
                g_gameMode = 0;
                SetTimerModeEnabled(0);
                state = 9;
            } else {
                g_pcbCreditChanged = 1;
                SetLocalPcbRole(role);
                state = 0x31;
            }
            SetSyncTarget(state);
        } else {
            CheckCoins();
        }
    } else {
        CheckCoins();
    }
    coins = CreditMgr_GetCoinCount(0, -1);
    return state;
}

void clFlowFigureBT::Draw() {
    if (sprites[0] != 0) {
        SpriteAnim_Draw(sprites[0]);
    }
    if (sprites[3] != 0) {
        SpriteAnim_Draw(sprites[3]);
    } else {
        SprSlot_Create(0x1E86, 4, 0, 0, 0);
        SprSlot_SetPos(320.0f, 223.0f);
        SprSlot_Commit();
        SprSlot_Create(0x1B4C, 4, 0, 0, 0);
        SprSlot_SetPos(320.0f, 226.0f);
        SprSlot_Commit();
        if (sprites[4] != 0) {
            SprSlot_Create(0x1597, 4, 0, 0, 0);
            SprSlot_SetPos(160.0f, 403.0f);
            SprSlot_Commit();
            SpriteAnim_Draw(sprites[4]);
        }
    }
    if (sprites[1] != 0) {
        SpriteAnim_Draw(sprites[1]);
    }
    if (sync < 6.0f && sprites[2] != 0) {
        SpriteAnim_Draw(sprites[2]);
    }
}

int clFlowFigureBT::Update() {
    OSTime now;
    int n;

    RumbleUpdate();
    now = OSGetTime();
    if (OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (sprites[0] != 0) {
        Sprite_AdvanceAnim(sprites[0], 0.0165f);
    }
    if (sprites[3] != 0) {
        if (!Sprite_AdvanceAnim(sprites[3], 0.0165f)) {
            Sprite_Destroy(sprites[3], 1);
            sprites[3] = 0;
        }
    }
    if (sprites[4] != 0) {
        Sprite_AdvanceAnim(sprites[4], 0.0165f);
    }
    n = CountPeersInBattleWithRole(role);
    if (peerCount != n) {
        if (sprites[1] != 0) {
            Sprite_SetAnimParam(sprites[1], g_figureBTPeerCountFrames[peerCount], g_figureBTPeerCountFrames[n]);
        }
        peerCount = n;
    }
    sync = PcbSyncTable_GetMyValue();
    FlowTimer_Set(sync);
    {
        float s = sync;
        if (s < 6.0f && sprites[2] != 0) {
            Sprite_SetAnimTime(sprites[2], 6.0f - s);
        }
    }
    return Step();
}

clFlowFigureBT::~clFlowFigureBT() {
    if (GetInput()) {
        InputState *in = GetInput();
        in->enabled = 0;
        in->held = 0;
        in->edge = 0;
    }
    SetRumbleOutput(0, 0);
    SetRumbleOutput(1, 0);
    DestroyRumbleController();
    ReleaseResource(0x1B4C);
    ReleaseResource(0x1E86);
    Sprite_SetAnimParam(sprites[1], g_figureBTPeerCountFrames[peerCount], 0x1B18);
    Sprite_Destroy(sprites[0], 1);
    Sprite_Destroy(sprites[1], 1);
    Sprite_Destroy(sprites[2], 1);
    Sprite_Destroy(sprites[3], 1);
    Sprite_Destroy(sprites[4], 1);
    FlowTimer_Set((-1.0f));
}

clFlowFigureBT::clFlowFigureBT() {
    SetSyncTarget(0x30);
    role = PcbSync_AnyPeerAtState5();
    SetLocalPcbRole(role);
    PreloadResource(0x1B4C);
    PreloadResource(0x1E86);
    sprites[0] = new Sprite(0x1E2, 1, 0);
    sprites[1] = new Sprite(0x1E4, 1, 180.0f, 56.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[2] = new Sprite(0x5B, 0, 320.0f, 240.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[3] = new Sprite(0x10, 0, 320.0f, 223.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    sprites[4] = new Sprite(0x14, 1, 57.0f, 402.0f, 1.0f, 1.0f, 0.0f, 1.0f);
    state = -1;
    peerCount = CountPeersInBattleWithRole(role);
    sync = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0, -1);
    wait = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    Sprite_SetAnimParam(sprites[1], 0x1B18, g_figureBTPeerCountFrames[peerCount]);
    if (GetInput()) {
        InputState *in = GetInput();
        in->enabled = 1;
        in->held = 0;
        in->edge = 0;
    }
}
