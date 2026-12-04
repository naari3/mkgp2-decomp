#pragma cplusplus on
extern "C" { int g_figurePeerAnimIds[5] = {6936, 6937, 6938, 6939, 7874}; }
/* Attract-mode flow constructor. */
#include "game/os_time.h"

#include "game/types/Sprite.h"

#include "game/types/InputState.h"

#include "game/types/clFlowProcess.h"
#include "game/singleton.h"

struct clFlowFigure : clFlowProcess {
    unsigned char pad_4;
    signed char peerCount;
    unsigned char phase;
    char pad_7;
    float syncValue;
    float coins;
    int unk10;
    char pad_14[4];
    OSTime startTime;
    Sprite *sprites[5];

    clFlowFigure();
    virtual ~clFlowFigure();
    virtual int Update();
    virtual void Draw();
};

extern "C" {
extern InputState *g_pInputState;
extern int g_figurePeerAnimIds[];
extern const float lbl_806DA200;
extern const float lbl_806DA210;
extern const float lbl_806DA214;
extern const float lbl_806DA238;
extern const float lbl_806DA23C;
extern const float lbl_806DA240;
extern const float lbl_806DA244;
extern const float lbl_806DA248;
extern const float lbl_806DA24C;
int CountPeersWithRole(int role);
int CreditMgr_GetCoinCount(int a, int b);
void InitRumbleController(int arg);
float PcbSyncTable_GetMyValue(void);
void PreloadResource(int id);
void SetLocalPcbRole(int role);
void SetSyncTarget(int target);
void Sprite_SetAnimParam(void *sprite, short a, short b);
void SetRumbleOutput(int a, int b);
}

extern "C" {
extern void SpriteAnim_Draw(void *obj);
extern void SprSlot_Create(int id, int a, int b, int c, int d);
extern void SprSlot_SetPos(float x, float y);
extern void SprSlot_Commit(void);

extern const float lbl_806DA210;
extern const float lbl_806DA214;
extern const float lbl_806DA218;
extern const float lbl_806DA21C;
extern const float lbl_806DA220;
extern const float lbl_806DA224;

extern void RumbleUpdate(void);
extern void PlaySoundDSP(int id);
extern unsigned char Sprite_AdvanceAnim(void *spr, float dt);
extern void Sprite_Destroy(void *spr, int flag);

extern void Sprite_SetAnimTime(void *spr, float time);
extern int CountPeersWithRole(int role);
extern float PcbSyncTable_GetMyValue(void);
extern void FlowTimer_Set(float timeLeft);
extern int AttractJoin_Poll(void *self);
extern int g_figurePeerAnimIds[];

extern const float lbl_806DA234;
extern void FlowTimer_Set(float level);
extern void Sprite_Destroy(void *sprite, int flag);

extern void ReleaseResource(int id);
extern void SetRumbleOutput(int a, int b);
extern void DestroyRumbleController(void);

}

static inline InputState *input_state() { return SINGLETON_INSTANCE(g_pInputState); }

clFlowFigure::clFlowFigure() {
    SetSyncTarget(6);
    SetLocalPcbRole(0);
    PreloadResource(0x1B4C);
    PreloadResource(0x1E86);
    sprites[0] = new Sprite(0x1E2, 1, 0);
    sprites[1] = new Sprite(0x1E4, 1, lbl_806DA238, lbl_806DA23C, lbl_806DA240, lbl_806DA240, lbl_806DA200, lbl_806DA240);
    sprites[2] = new Sprite(0x5B, 0, lbl_806DA210, lbl_806DA244, lbl_806DA240, lbl_806DA240, lbl_806DA200, lbl_806DA240);
    sprites[3] = new Sprite(0x10, 0, lbl_806DA210, lbl_806DA214, lbl_806DA240, lbl_806DA240, lbl_806DA200, lbl_806DA240);
    sprites[4] = new Sprite(0x14, 1, lbl_806DA248, lbl_806DA24C, lbl_806DA240, lbl_806DA240, lbl_806DA200, lbl_806DA240);
    peerCount = CountPeersWithRole(1);
    unk10 = -1;
    syncValue = PcbSyncTable_GetMyValue();
    coins = CreditMgr_GetCoinCount(0, -1);
    startTime = OSGetTime();
    phase = 2;
    InitRumbleController(1);
    SetRumbleOutput(0, 1);
    SetRumbleOutput(1, 1);
    Sprite_SetAnimParam(sprites[1], 0x1B18, g_figurePeerAnimIds[peerCount]);
    if (input_state()) {
        InputState *input = input_state();
        input->enabled = 1;
        input->held = 0;
        input->edge = 0;
    }
}

clFlowFigure::~clFlowFigure() {
        if (input_state()) {
            InputState *input = input_state();
            input->enabled = 0;
            input->held = 0;
            input->edge = 0;
        }
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
        DestroyRumbleController();
        ReleaseResource(0x1B4C);
        ReleaseResource(0x1E86);
        Sprite_SetAnimParam(sprites[1], g_figurePeerAnimIds[peerCount], 0x1B18);
        Sprite_Destroy(sprites[0], 1);
        Sprite_Destroy(sprites[1], 1);
        Sprite_Destroy(sprites[2], 1);
        Sprite_Destroy(sprites[3], 1);
        Sprite_Destroy(sprites[4], 1);
        FlowTimer_Set(lbl_806DA234);
}

int clFlowFigure::Update() {
    OSTime now;
    int peers;

    RumbleUpdate();
    now = OSGetTime();
    if ((float)OSTicksToMilliseconds(now - startTime) / 1000.0f >= 4.0f) {
        startTime = now;
        PlaySoundDSP(0x271);
    }
    if (sprites[0] != 0) {
        Sprite_AdvanceAnim(sprites[0], 0.0165f);
    }
    if (sprites[3] != 0 && Sprite_AdvanceAnim(sprites[3], 0.0165f) == 0) {
        Sprite_Destroy(sprites[3], 1);
        sprites[3] = 0;
    }
    if (sprites[4] != 0) {
        Sprite_AdvanceAnim(sprites[4], 0.0165f);
    }
    peers = CountPeersWithRole(1);
    if (peerCount != peers) {
        if (sprites[1] != 0) {
            Sprite_SetAnimParam(sprites[1], g_figurePeerAnimIds[peerCount], g_figurePeerAnimIds[peers]);
        }
        peerCount = peers;
    }
    syncValue = PcbSyncTable_GetMyValue();
    FlowTimer_Set(syncValue);
    if (syncValue < 6.0f && sprites[2] != 0) {
        Sprite_SetAnimTime(sprites[2], 6.0f - syncValue);
    }
    return AttractJoin_Poll(this);
}

void clFlowFigure::Draw() {
    if (sprites[0] != 0) {
        SpriteAnim_Draw(sprites[0]);
    }
    if (sprites[3] != 0) {
        SpriteAnim_Draw(sprites[3]);
    } else {
        SprSlot_Create(0x1E86, 4, 0, 0, 0);
        SprSlot_SetPos(lbl_806DA210, lbl_806DA214);
        SprSlot_Commit();
        SprSlot_Create(0x1B4C, 4, 0, 0, 0);
        SprSlot_SetPos(lbl_806DA210, lbl_806DA218);
        SprSlot_Commit();
        if (sprites[4] != 0) {
            SprSlot_Create(0x1597, 4, 0, 0, 0);
        SprSlot_SetPos(lbl_806DA21C, lbl_806DA220);
        SprSlot_Commit();
            SpriteAnim_Draw(sprites[4]);
        }
    }
    if (sprites[1] != 0) {
        SpriteAnim_Draw(sprites[1]);
    }
    if (syncValue < lbl_806DA224 && sprites[2] != 0) {
        SpriteAnim_Draw(sprites[2]);
    }
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- AttractJoinInput (first in .text: -inline deferred emits in reverse order) ---- */
#pragma cplusplus on
#include "game/FlowScene.h"
#include "game/TestMenuPage.h"
struct AttractJoinState {
    char pad00[6];
    signed char inputDelay;
    char pad07;
    float brightness, coins;
    int next;
};
extern "C" {
extern unsigned char g_noCreditAtTitle;
extern int g_pcbCreditChanged, g_gameMode;
extern const float lbl_806DA200, lbl_806DA204;
void SetRumbleMode(int, int, int);
int CountPeersWithRole(int);
unsigned char CreditMgr_AcceptorIsAbsent();
unsigned char CreditMgr_TryConfirmPlay(int);
void PlayStats_IncSinglePlayJoin();
void PlayStats_BeginPlaySession();
void SetTimerModeEnabled(int);
void SetLocalPcbRole(int);
void SetSyncTarget(int);
int AttractJoin_Poll(void *figure) {
    AttractJoinState *self = (AttractJoinState *)figure;
    if (self->next != -1) return self->next;
    InputPlayer *player = InputMgr_GetPlayer(GetInputManager(), 0);
    if (player->IsHeld(0x400)) SetRumbleMode(1, 1, 1);
    unsigned char pressed = 0;
    if (self->inputDelay != 0) self->inputDelay--;
    else if (GetInput()->held == 1) pressed = 1;
    if (g_noCreditAtTitle == 0) {
        if (self->coins != (float)CreditMgr_GetCoinCount(0, -1)) pressed = 1;
    }
    if (self->brightness <= lbl_806DA200 || CountPeersWithRole(1) == 0) {
        self->next = 2;
    } else if (pressed) {
        unsigned char confirmed = 0;
        if (CreditMgr_AcceptorIsAbsent()) {
            confirmed = 1;
            PlayStats_IncSinglePlayJoin();
            PlayStats_BeginPlaySession();
        } else if (CreditMgr_TryConfirmPlay(0)) confirmed = 1;
        if (confirmed) {
            SetRumbleMode(0, 1, 1);
            if (self->brightness <= lbl_806DA204 || player->GetHeld(0x400) != 0) {
                g_gameMode = 0;
                SetTimerModeEnabled(0);
                self->next = 9;
            } else {
                g_pcbCreditChanged = 1;
                SetLocalPcbRole(1);
                self->next = 7;
            }
            SetSyncTarget(self->next);
        } else {
            if (self->coins != (float)CreditMgr_GetCoinCount(0, -1)) g_pcbCreditChanged = 1;
        }
    } else {
        if (self->coins != (float)CreditMgr_GetCoinCount(0, -1)) g_pcbCreditChanged = 1;
    }
    self->coins = (float)CreditMgr_GetCoinCount(0, -1);
    return self->next;
}
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif
