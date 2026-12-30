/* clCSResultTA, the time attack result board (0x80149D90..0x8014ADB4):
 * the race time in clock digits over the cup banner. The rank the time took
 * in the time attack records (TaRecord_GetLastInsertedRank), the staff ghost
 * notice and the name entry of that record are in steps never reached. */
#include "game/SpriteAnimIds.h"
#include "game/InputButtons.h"
#include "libc/wchar.h"
#include "game/Clamp.h"
#include "game/Backup.h"
#include "game/misc3d/Backup_Region.h"
#include "game/StrPcbDevice.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/RoundResult.h"
#include "game/InputMgr.h"
#include "game/BootDispatcher.h"
#include "game/RaceClock.h"
#include "game/GameIds.h"
#include "game/types/clRankLog.h"
#include "game/types/StrPcb.h"
#include "game/types/InputManager.h"
#include "game/speed_curves.h"
#include "game/CSParts.h"
#include "game/types/clCSPartsMsgWindow.h"
#include "game/types/clCSPartsResultTimeNum.h"
#include "game/types/clCSPartsResultStage.h"
#include "game/types/SpritePairOwner.h"
#include "game/types/clCSResultTA.h"
#include "game/types/TaEntry.h"
#include "game/types/clCSPartsGoal.h"
struct InputManager;
class clRankLog;
/* Eight row heights nothing reads (38 apart). */
static const float sUnusedRowY[8] = { 37.0f, 75.0f, 113.0f, 151.0f, 189.0f, 227.0f, 265.0f, 303.0f };

/* clCSPartsGoal: the constructor's EH cleanup deletes through the global
 * operator delete (a class operator delete would make it call a weak one
 * the target does not have). */

struct clCSPartsAppearGhost;

struct clCSPartsAppearGhost : clCSPartsMsgWindow {
    clCSPartsAppearGhost() : clCSPartsMsgWindow() {}
    virtual void DrawMessage() {
        Put(RES_GHOST_APPEAR_PICTURE, 0, 134.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        if (isEnglishVersion() == 1) {
            Print(-212.0f, -52.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "Staff ghost car");
            Print(-212.0f, -22.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "     is available !");
        } else {
            Print(-212.0f, -52.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "スタッフゴーストが出現");
            Print(-212.0f, -22.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, "するようになりました！");
        }
    }
    virtual ~clCSPartsAppearGhost();
};

inline unsigned char clCSResultTA_Pressed(int mask) {
    return GetInputManager()->GetPlayer(0)->IsPressed(mask);
}

/* The time board: "TIME" slides in from the left after 10 frames, then the
 * nine clock digits one after another, 2 frames apart; the cup banner is
 * drawn over them. */
inline void clCSResultTA::DrawTimeBoard(float alpha) {
    float t;
    LUT_SinDeg(3.0f * blinkT);
    if (slideT > 10.0f) {
        t = 1.0f - Saturate<float>((slideT - 10.0f) / 25.0f, 0.0f, 1.0f);
        Draw2D_SpriteRGBA(layer, 173.0f - 320.0f * t, 112.0f, 1.0f, 1.0f, 1.0f, alpha, RES_RESULT_TIME);
    }
    for (int i = 0; i < 9; i++) {
        if (!(slideT < 10.0f + 2.0f * (float)i)) {
            t = Saturate<float>((slideT - (8.0f + 2.0f * (float)i)) / 25.0f, 0.0f, 1.0f);
            if (t == 0.0f) {
                digits[i]->Start();
            }
            digits[i]->SetPos((40.0f * (float)i + 139.0f) - 320.0f * (1.0f - t), 155.0f);
            digits[i]->alpha = alpha;
            digits[i]->Update();
            digits[i]->Draw();
        }
    }
    slideT += 1.0f;
    blinkT += 1.0f;
    if (blinkT >= 60.0f) {
        blinkT = 0.0f;
    }
    banner->alpha = alpha;
    banner->Update();
    banner->Draw();
}

clCSResultTA::clCSResultTA(int ly, int id) : clCTaskInterface(id) {
    layer = ly;
    timer = 0.0f;
    slideT = 0.0f;
    blinkT = 0.0f;
    state = STATE_TIME;
    time = g_totalRaceTime;
    unused30 = -1.0f;
    rank = TaRecord_GetLastInsertedRank();
    cardInReader = Card_IsCardInReader();
    ghostAppeared = RoundResult_GetInstance()->firstClear;
    ghostMsg = 0;
    for (int i = 0; i < 6; i++) {
        name[i] = 0;
    }
    for (int i = 0; i < 9; i++) {
        int res = Time_GetClockDigit(8 - i, time) + RES_RESULT_TIME_DIGIT_0;
        digits[i] = new clCSPartsResultTimeNum(res);
        digits[i]->SetLayer(ly);
        digits[i]->Start();
    }
    goal = new clCSPartsGoal(ly, 0);
    banner = new clCSPartsResultStage;
    unused64 = 0;
    banner->SetLayer(ly);
    box = new SpritePairOwner(SPR_ANI_PEDAL_A, -1, RES_JOU_CAPTION_SKIP, -1, 4);
    box->Reset();
    box->SetFrontPos(286.0f, 454.0f);
    box->SetFrontHandlePos(345.0f, 450.0f);
    unused6C = 0;
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_RED);
}

clCSResultTA::~clCSResultTA() {
    StrPcb_GetInstance()->ClearStatusBits(STRPCB_LAMP_BLUE);
    if (goal != 0) {
        goal->Finish();
    }
    delete banner;
    delete box;
    if (ghostMsg != 0) {
        delete ghostMsg;
    }
    for (int i = 0; i < 9; i++) {
        delete digits[i];
    }
}

clCSPartsAppearGhost::~clCSPartsAppearGhost() {
    ReleaseResource(RES_GHOST_APPEAR_PICTURE);
}

/* Shows the time board until 450 frames pass or, after 145, the accel or
 * the item button is pressed; then waits up to 600 frames more (or for those
 * buttons) and is done. The states between (see State) are never entered. */
void clCSResultTA::run() {
    float a;
    float t;
    float x;
    switch (state) {
    case STATE_TIME:
        DrawTimeBoard(1.0f);
        if (timer == 145.0f) {
            StrPcb_GetInstance()->SetStatusBits(STRPCB_LAMP_BLUE, 0);
            box->FadeIn();
        }
        if ((timer += 1.0f) >= 450.0f ||
            (timer > 145.0f && (clCSResultTA_Pressed(INPUT_ACCEL) || clCSResultTA_Pressed(INPUT_ITEM)))) {
            box->FadeOut();
            timer = 0.0f;
            finishState = 1;
            state = STATE_WAIT;
        }
        break;
    case STATE_TIME_FADE_OUT:
        a = 1.0f - timer / 30.0f;
        DrawTimeBoard(a);
        DrawScreenFill(layer, 0.0f, 0.0f, 0.0f, 0.5f * (1.0f - a));
        if ((timer += 1.0f) >= 30.0f) {
            timer = 0.0f;
            if (ghostAppeared == 1) {
                state = STATE_GHOST;
            } else if (cardInReader == 0) {
                state = STATE_RECORD_IN;
            } else {
                state = STATE_WAIT;
            }
        }
        break;
    case STATE_GHOST:
        DrawScreenFill(layer, 0.0f, 0.0f, 0.0f, 0.5f);
        if (ghostMsg == 0) {
            clCSPartsAppearGhost *m = new clCSPartsAppearGhost;
            ghostMsg = m;
            if (m != 0) {
                ghostMsg->SetLayer(layer);
            }
        } else {
            ghostMsg->Update();
            if (ghostMsg->finished) {
                delete ghostMsg;
                ghostMsg = 0;
                timer = 0.0f;
                if (rank >= 0 && rank < 10) {
                    if (cardInReader == 0) {
                        state = STATE_RECORD_IN;
                    } else {
                        state = STATE_WAIT;
                    }
                } else {
                    finishState = 1;
                    state = STATE_DONE;
                }
            }
        }
        break;
    case STATE_RECORD_IN: {
        timer += 1.0f;
        DrawScreenFill(layer, 0.0f, 0.0f, 0.0f, 0.5f);
        t = timer;
        x = 284.0f;
        if (t < 10.0f) {
            x += 640.0f;
        } else if (t < 25.0f) {
            x += 640.0f + -660.0f * (t - 10.0f) / 15.0f;
        } else if (t < 30.0f) {
            x += -20.0f + 21.0f * (t - 25.0f) / 5.0f;
        }
        Draw2D_Sprite(layer, x, 60.0f, RES_TITLE_ENTER_NAME);
        unused6C = 0;
        TaEntry *e = TaRecord_GetEntry_Current(rank);
        wcscpy((unsigned short *)e, (const unsigned short *)name);
        clRankLog *p = teSingleton<clRankLog>::GetInstance();
        if (p != 0) {
            int ra;
            int rb;
            if (p->GetTitleResult(&ra, &rb, 0)) {
                e->title = ra;
                e->titleCount = rb;
            }
        }
        state = STATE_RECORD_OUT;
        timer = 0.0f;
        break;
    }
    case STATE_RECORD_OUT:
        timer += 1.0f;
        DrawScreenFill(layer, 0.0f, 0.0f, 0.0f, 0.5f);
        t = timer;
        if (t < 7.0f) {
            x = 50.0f * (t / 7.0f) + 284.0f;
        } else if (t < 13.0f) {
            x = 334.0f - 167.0f * ((t - 7.0f) / 6.0f);
        } else if (t < 17.0f) {
            x = 167.0f - 192.0f * ((t - 13.0f) / 4.0f);
        } else if (t < 20.0f) {
            x = -25.0f - 331.0f * ((t - 17.0f) / 3.0f);
        } else {
            x = -356.0f;
        }
        Draw2D_Sprite(layer, x, 60.0f, RES_TITLE_ENTER_NAME);
        if (timer > 20.0f) {
            state = STATE_WAIT;
            timer = 0.0f;
        }
        break;
    case STATE_WAIT:
        if (timer == 0.0f) {
            ReleaseResource(RES_TITLE_ENTER_NAME);
        }
        DrawScreenFill(layer, 0.0f, 0.0f, 0.0f, 0.5f);
        if ((timer += 1.0f) >= 600.0f || clCSResultTA_Pressed(INPUT_ACCEL) || clCSResultTA_Pressed(INPUT_ITEM)) {
            finishState = 1;
            timer = 0.0f;
            state = STATE_DONE;
        }
        break;
    }
    box->Tick();
    if (goal != 0 && goal->CanUpdate()) {
        goal->run();
    }
    if (ghostMsg != 0) {
        ghostMsg->Draw();
    }
    RumbleUpdate();
}

/* The record box, the goal sign and the ghost message. */
void clCSResultTA::Draw() {
    box->Draw();
    if (goal != 0 && goal->CanDraw()) {
        goal->Draw();
    }
    if (ghostMsg != 0) {
        ghostMsg->Render();
    }
}
