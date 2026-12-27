/*
 * clGameOver, the GAME OVER scene (the file name is a leftover: nothing here
 * is about kart choice). The constructor ends the play session and clears
 * the display contexts; the destructor resets the game for the next player.
 * fade is a full-screen black sprite that fades in over 30 frames.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/singleton.h"
#include "game/types/clButtonLamp.h"
#include "game/SpritePairOwner.h"
#include "game/types/clGameOver.h"
#include "game/types/clInputInterface.h"
#include "game/RankLog.h"
extern "C" {
#include "game/RoundResult.h"
extern int g_gameMode;
extern unsigned char g_gameOverReturned;
class clRankLog;
struct InputManager;
#include "game/InputMgr.h"
#define SPRITEHANDLE_ALPHA_INT /* as SpritePairOwner.h above */
#include "game/SpriteHandle.h"
void SetKartVariant(int);
void CardSession_Reset();
void ResEntry_ReleaseAll();
#include "game/clRom.h"
#include "game/StrPcbDevice.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
#include "game/singleton/RankLog.h"
#include "game/MenuInputEnable.h"
/* clGame.cpp functions, declared here because this file does not include clGame.h (GetDisplayBufferIndex below) */
void SetSyncTarget(int);
void ProcessSystemTick(const char *msg);
#include "game/PlayStats.h"
signed char
GetDisplayBufferIndex(); /* clGame.h says int, but the caller takes the byte without a sign extension of its own, so this file keeps its own declarations instead of clGame.h */
void *GetDisplayContext(int);
#include "game/types/mem_fns.h"
}

clGameOver::clGameOver() : state(STATE_PLAY), sprite(0), fade(-1), timer(0) {
    SetSyncTarget(0x34);
    g_gameOverReturned = 1;
    ProcessSystemTick(0);
    PlayStats_EndPlaySession();
    ProcessSystemTick(0);
    clButtonLamp_GetInstance()->SetLamp0(1);
    clButtonLamp_GetInstance()->SetLamp1(0);
    if (MenuInput_Get()) {
        MenuInput_SetEnabled(0);
    }
    sprite = new Sprite(0x147, 1, 0);
    Sprite *positioned = sprite;
    positioned->x = 0.0f;
    positioned->y = 0.0f;
    ResCtrl res;
    res.mode = 2;
    res.width = 640.0f;
    res.height = 480.0f;
    res.flag = 1;
    res.x = 320.0f;
    res.y = 240.0f;
    res.z = 1.0f;
    res.SetColor(0);
    fade = SpriteHandle_CreateDefault(&res, 5);
    SpriteHandle_SetActiveFlag(fade, 0);
    SpriteHandle_RecomputeCull(fade);
    int buffer;
    int i;
    for (i = 0; i <= 3; ++i) {
        buffer = GetDisplayBufferIndex();
        memset(GetDisplayContext(i), buffer, 0x8000);
    }
    ProcessSystemTick(0);
}

clGameOver::~clGameOver() {
    if (sprite) {
        delete sprite;
    }
    SetKartVariant(0);
    g_gameMode = GAMEMODE_GP;
    CardSession_Reset();
    if (RankLog_Get()) {
        (RankLog_Get())->Reset();
    }
    g_pendingEnding = -1;
    g_cc150RaceCount = 0;
    SpriteHandle_Destroy(fade);
    SpriteHandle_ResetAll();
    ResEntry_ReleaseAll();
    clRom_PurgeAll();
    SpriteSystem_End(0);
    StrPcb_WaitForState1(StrPcb_GetInstance());
    clButtonLamp_GetInstance()->SetLamp0(0);
}

void clGameOver::Update() {
    if (done == 1) {
        return;
    }
    unsigned char pressed;
    clInputInterface *input = InputMgr_GetPlayer(GetInputManager(), 0);
    pressed = 1;
    if (!input->GetPressed(0x2000) && !(input->GetAccelerator() >= 0.5f)) {
        pressed = 0;
    }
    switch (state) {
    case STATE_PLAY:
        if (!sprite->IsPlaying()) {
            state = STATE_WAIT;
            timer = 0;
        }
        if (pressed) {
            state = STATE_FADE;
            timer = 0;
            SpriteHandle_SetActiveFlag(fade, 1);
        }
        break;
    case STATE_WAIT:
        if (timer >= 40 || pressed) {
            timer = 0;
            state = STATE_FADE;
            SpriteHandle_SetActiveFlag(fade, 1);
            clButtonLamp_GetInstance()->SetLamp0(0);
        }
        break;
    case STATE_FADE:
        SpriteHandle_SetCornerAlpha(fade, 255.0f * (timer / 30.0f));
        if (timer >= 30) {
            state = STATE_FINISH;
        }
        break;
    case STATE_FINISH:
        done = 1;
        state = STATE_DONE;
        break;
    }
    ++timer;
    sprite->AdvanceAnim(0.0165f);
    SpriteHandle_RecomputeCull(fade);
}

void clGameOver::Draw() {
    if (done != 1) {
        sprite->Draw();
        SpriteHandle_DrawAllLayersThunk2();
    }
}
