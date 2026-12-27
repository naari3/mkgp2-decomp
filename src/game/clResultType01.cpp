/* clResultType01, the time-attack result flow (the file name is a leftover):
 * TA accolade, new title, coin mileage, continue (clRsContinueTA), game over. */
#define STRIPPED_HEADER_FUNCTION HudResultFlow_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
/* Deferred generation emits definitions in reverse target-address order.
 * The compiler emits the primary/secondary vtables and destructor thunk. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType01.h"
#include "game/clCSSceneAccoladeTA.h"
#include "game/SceneRoleTransitions.h"
#include "game/CoinMilage.h"
clResultType01::clResultType01() {
    CalcEarnedCoins();
    if (g_raceEnded == 1) {
        this->state = RESULT_ACCOLADE;
    } else if (has_title_changed() == 1) {
        this->state = RESULT_GET_TITLE;
    } else {
        this->state = RESULT_COIN_MILAGE;
    }
    Enter(this->state);
}
clResultType01::~clResultType01() {}
void clResultType01::Enter(unsigned int state) {
    if (!child) {
        RoundResult_GetInstance()->UpdateShowResult();
        switch (state) {
        case RESULT_ACCOLADE:
            ResultBgm_Ensure();
            child = clCSSceneAccoladeTA_Create();
            break;
        case RESULT_GET_TITLE:
            g_flashFx->Show();
            ResultBgm_Ensure();
            child = clCSSceneGetTitle_Create();
            break;
        case RESULT_COIN_MILAGE:
            g_flashFx->Show();
            ResultBgm_Ensure();
            child = clCSSceneCoinMilage_Create();
            break;
        case RESULT_CONTINUE:
            g_flashFx->Restart();
            ResultBgm_Ensure();
            child = clRsContinueTA_Create();
            break;
        case RESULT_GAME_OVER:
            if (clStream_IsPlaying(BGM_SYS_SLT)) {
                clStream_stop(BGM_SYS_SLT);
            }
            RoundResult_Destroy();
            child = new clGameOver;
            break;
        default:
            child = 0;
            break;
        }
    }
}
void clResultType01::Leave(unsigned int state) {
    if (child) {
        switch (state) {
        case RESULT_ACCOLADE:
            this->state = RESULT_COIN_MILAGE;
            break;
        case RESULT_GET_TITLE:
            this->state = RESULT_COIN_MILAGE;
            g_flashFx->Hide();
            break;
        case RESULT_COIN_MILAGE:
            this->state = RESULT_CONTINUE;
            g_flashFx->Hide();
            break;
        case RESULT_CONTINUE:
            if (!g_continueChosen) {
                this->state = RESULT_GAME_OVER;
            } else {
                this->state = RESULT_NONE;
            }
            g_flashFx->FadeOut();
            break;
        case RESULT_GAME_OVER:
            this->state = RESULT_NONE;
            break;
        }
        if (this->state == RESULT_NONE && clStream_IsPlaying(BGM_SYS_SLT)) {
            clStream_stop(BGM_SYS_SLT);
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}
