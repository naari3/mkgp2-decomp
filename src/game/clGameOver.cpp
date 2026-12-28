/*
 * clGameOver, the GAME OVER scene. The constructor ends the play session and clears
 * the display contexts; the destructor resets the game for the next player.
 * fade is a full-screen black sprite that fades in over 30 frames.
 */
#include "game/sprite/Sprite.h"
#include "game/InputButtons.h"
#include "game/GameIds.h"
#include "game/singleton.h"
#include "game/types/clButtonLamp.h"
#include "game/SpritePairOwner.h"
#include "game/types/clGameOver.h"
#include "game/types/clInputInterface.h"
#include "game/RankLog.h"
#include "game/clGame.h"
extern "C" {
#include "game/RoundResult.h"
extern int g_gameMode;
extern unsigned char g_gameOverReturned;
class clRankLog;
struct InputManager;
#include "game/InputMgr.h"
#include "game/SpriteHandle.h"
#include "game/CardSession.h"
#include "game/clRom.h"
#include "game/StrPcbDevice.h"
#include "game/types/teSingleton.h"
#include "game/types/clRankLog.h"
class clRankLog;
#include "game/types/clMenuInput.h"
#include "game/MenuInputReset.h"
#include "game/PlayStats.h"
#include "game/types/mem_fns.h"
}

clGameOver::clGameOver() : state(STATE_PLAY), sprite(0), fade(-1), timer(0) {
    SetSyncTarget(SYNC_PLAY_END);
    g_gameOverReturned = 1;
    ProcessSystemTick(0);
    PlayStats_EndPlaySession();
    ProcessSystemTick(0);
    clButtonLamp::GetInstance()->SetLamp0(1);
    clButtonLamp::GetInstance()->SetLamp1(0);
    MenuInput_Disable();
    sprite = new Sprite(0x147, 1, 0);
    Sprite *positioned = sprite;
    positioned->SetPos(0.0f, 0.0f);
    ResCtrl res;
    res.mode = RESCTRL_TEV_COLOR;
    res.SetSize(640.0f, 480.0f);
    res.Show(320.0f, 240.0f, 1.0f);
    res.SetColor(0);
    fade = res.CreateHandle(5);
    SpriteHandle_SetActiveFlag(fade, 0);
    SpriteHandle_RecomputeCull(fade);
    int i;
    for (i = 0; i <= 3; ++i) {
        memset(GetDisplayContext(i), (char)GetDisplayBufferIndex(), 0x8000);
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
    if (teSingleton<clRankLog>::GetInstance()) {
        teSingleton<clRankLog>::GetInstance()->Reset();
    }
    g_pendingEnding = -1;
    g_cc150RaceCount = 0;
    SpriteHandle_Destroy(fade);
    SpriteHandle_ResetAll();
    ResEntry_ReleaseAll();
    clRom_PurgeAll();
    SpriteSystem_End(0);
    StrPcb_GetInstance()->WaitForState1();
    clButtonLamp::GetInstance()->SetLamp0(0);
}

/* "GAME OVER": plays the animation, waits 40 frames (the item button or the
 * accelerator skips), fades to black over 30 frames and finishes. */
void clGameOver::Update() {
    if (done == 1) {
        return;
    }
    unsigned char pressed;
    clInputInterface *input = GetInputManager()->GetPlayer(0);
    pressed = 1;
    if (!input->GetPressed(INPUT_ITEM) && !(input->GetAccelerator() >= 0.5f)) {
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
            clButtonLamp::GetInstance()->SetLamp0(0);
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
