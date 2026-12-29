/* clResultType01, the time-attack result flow:
 * TA accolade, new title, coin mileage, continue (clRsContinueTA), game over. */
#include "game/GameIds.h"
/* Deferred generation emits definitions in reverse target-address order.
 * The compiler emits the primary/secondary vtables and destructor thunk. */
#include "game/ResultBgm.h"
#include "game/types/clResultType01.h"
#include "game/clCSSceneAccoladeTA.h"
#include "game/SceneRoleTransitions.h"
#include "game/CoinMilage.h"
#include "game/clsound/ClSound.h"
/* Counts the earned coins, then starts with the accolade after a finished
 * race, else the new title or the coin mileage. */
clResultType01::clResultType01() {
    CalcEarnedCoins();
    if (g_raceEnded == 1) {
        state = RESULT_ACCOLADE;
    } else if (has_title_changed() == 1) {
        state = RESULT_GET_TITLE;
    } else {
        state = RESULT_COIN_MILAGE;
    }
    Enter(state);
}
clResultType01::~clResultType01() {}
/* Starts the child scene of a step, as clResultType00::Enter does. */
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
            clSound::stopStreamIfPlaying(BGM_SYS_SLT);
            RoundResult_Destroy();
            child = new clGameOver;
            break;
        default:
            child = 0;
            break;
        }
    }
}

/* Picks the step after the one that ended (the accolade and the title lead
 * to the coin mileage, then the continue, then game over unless continued)
 * and destroys its scene. */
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
        if (this->state == RESULT_NONE && clSound::isStreamPlaying(BGM_SYS_SLT)) {
            clSound::stopStream(BGM_SYS_SLT);
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}
