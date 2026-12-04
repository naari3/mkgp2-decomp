#include "game/singleton.h"
#include "game/types/clButtonLamp.h"
#include "game/SpritePairOwner.h"
#include "game/types/clGameOver.h"
#include "game/types/clInputInterface.h"
extern "C" {
extern const float lbl_806DB9A8, lbl_806DB9AC, lbl_806DB9B0, lbl_806DB9B4;
extern const float lbl_806DB9C0, lbl_806DB9C4, lbl_806DB9C8, lbl_806DB9CC, lbl_806DB9D0, lbl_806DB9D4;
extern int g_gameMode, g_pendingEnding, g_cc150RaceCount;
extern unsigned char g_gameOverReturned;
extern void *g_rankLog;
void *GetInputManager();
clInputInterface *InputMgr_GetPlayer(void *, int);
void SpriteHandle_DrawAllLayersThunk2();
unsigned char SpriteAnim_IsPlaying(Sprite *);
void SetKartVariant(int);
void CardSession_Reset();
void RankLog_Reset(void *);
void SpriteHandle_ResetAll();
void ResEntry_ReleaseAll();
void clRom_PurgeAll();
void SpriteSystem_End(int);
void *StrPcb_GetInstance();
void StrPcb_WaitForState1(void *);
void SetSyncTarget(int);
void ProcessSystemTick(int);
void PlayStats_EndPlaySession();
signed char GetDisplayBufferIndex();
void *GetDisplayContext(int);
void *memset(void *, int, unsigned long);
}

clGameOver::clGameOver() : state(0), sprite(0), handle(-1), timer(0) {
    SetSyncTarget(0x34);
    g_gameOverReturned = 1;
    ProcessSystemTick(0);
    PlayStats_EndPlaySession();
    ProcessSystemTick(0);
    PcbLink_GetInstance()->SetLamp0(1);
    PcbLink_GetInstance()->SetLamp1(0);
    if (GetInput()) {
        InputState *input = GetInput();
        input->enabled = 0;
        input->held = 0;
        input->edge = 0;
    }
    sprite = new Sprite(0x147, 1, 0);
    Sprite *positioned = sprite;
    positioned->x = lbl_806DB9C0;
    positioned->y = lbl_806DB9C0;
    ResCtrl res;
    res.mode = 2;
    res.width = lbl_806DB9C4;
    res.height = lbl_806DB9C8;
    res.flag = 1;
    res.x = lbl_806DB9CC;
    res.y = lbl_806DB9D0;
    res.z = lbl_806DB9D4;
    res.colors[0] = 0;
    res.colors[1] = 0;
    res.colors[2] = 0;
    res.colors[3] = 0;
    handle = SpriteHandle_CreateDefault(&res, 5);
    SpriteHandle_SetActiveFlag(handle, 0);
    SpriteHandle_RecomputeCull(handle);
    int buffer;
    int i;
    for (i = 0; i <= 3; ++i) {
        buffer = GetDisplayBufferIndex();
        memset(GetDisplayContext(i), buffer, 0x8000);
    }
    ProcessSystemTick(0);
}

clGameOver::~clGameOver() {
    if (sprite) delete sprite;
    SetKartVariant(0);
    g_gameMode = 0;
    CardSession_Reset();
    if (SINGLETON_INSTANCE(g_rankLog))
        RankLog_Reset(SINGLETON_INSTANCE(g_rankLog));
    g_pendingEnding = -1;
    g_cc150RaceCount = 0;
    SpriteHandle_Destroy(handle);
    SpriteHandle_ResetAll();
    ResEntry_ReleaseAll();
    clRom_PurgeAll();
    SpriteSystem_End(0);
    StrPcb_WaitForState1(StrPcb_GetInstance());
    PcbLink_GetInstance()->SetLamp0(0);
}

void clGameOver::Update() {
    if (done == 1) return;
    unsigned char pressed;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    pressed = 1;
    if (!input->GetPressed(0x2000) && !(input->GetAccelerator() >= lbl_806DB9A8)) pressed = 0;
    switch (state) {
    case 0:
        if (!SpriteAnim_IsPlaying(sprite)) { state = 1; timer = 0; }
        if (pressed) {
            state = 2;
            timer = 0;
            SpriteHandle_SetActiveFlag(handle, 1);
        }
        break;
    case 1:
        if (timer >= 40 || pressed) {
            timer = 0;
            state = 2;
            SpriteHandle_SetActiveFlag(handle, 1);
            PcbLink_GetInstance()->SetLamp0(0);
        }
        break;
    case 2:
        SpriteHandle_SetCornerAlpha(handle, lbl_806DB9AC * (timer / lbl_806DB9B0));
        if (timer >= 30) state = 3;
        break;
    case 3:
        done = 1;
        state = -1;
        break;
    }
    ++timer;
    Sprite_AdvanceAnim(sprite, lbl_806DB9B4);
    SpriteHandle_RecomputeCull(handle);
}

void clGameOver::Draw() {
    if (done != 1) { SpriteAnim_Draw(sprite); SpriteHandle_DrawAllLayersThunk2(); }
}
