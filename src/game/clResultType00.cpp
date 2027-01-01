/* clResultType00, the GP result flow after a race. It runs one child scene at a
 * time: accolade (when the race ended normally), new title, coin mileage, new
 * race unlocked, ending, continue, and game over when the player does not
 * continue. */
#include "game/TitleDisplay.h"
#include "game/GameIds.h"
#include "game/types/clResultType00.h"
#include "game/clsound/ClSound.h"
/* The first step: the accolade after a finished race, else (challenge
 * games, or a race that did not reach the goal) the new title or the coin
 * mileage. A race that did not reach the goal also selects lap bonus set 1. */
clResultType00::clResultType00() {
    int cup = g_cupId;
    AI_SetLapBonusSet(0);
    if (cup >= CUP_MR_CHALLENGE) {
        if (has_title_changed() == 1) {
            state = RESULT_GET_TITLE;
        } else {
            state = RESULT_COIN_MILAGE;
        }
    } else if (!g_raceEnded) {
        if (has_title_changed() == 1) {
            state = RESULT_GET_TITLE;
        } else {
            state = RESULT_COIN_MILAGE;
        }
        AI_SetLapBonusSet(1);
    } else {
        state = RESULT_ACCOLADE;
    }
    Enter(state);
}
clResultType00::~clResultType00() {}
/* Starts the child scene of a step (the result music is made sure of for
 * all but the ending and game over; the backdrop shows behind the title and
 * coin mileage and restarts for the continue). */
void clResultType00::Enter(unsigned int state) {
    if (!child) {
        RoundResult_GetInstance()->UpdateShowResult();
        switch (state) {
        case RESULT_ACCOLADE:
            ResultBgm_Ensure();
            child = clCSSceneAccolade_Create();
            break;
        case RESULT_GET_TITLE:
            ResultBgm_Ensure();
            g_flashFx->Show();
            child = clCSSceneGetTitle_Create();
            break;
        case RESULT_COIN_MILAGE:
            ResultBgm_Ensure();
            g_flashFx->Show();
            child = clCSSceneCoinMilage_Create();
            break;
        case RESULT_GET_RACE:
            ResultBgm_Ensure();
            child = clCSSceneGetRace_Create();
            break;
        case RESULT_CONTINUE:
            ResultBgm_Ensure();
            g_flashFx->Restart();
            child = clRsContinueGP_Create();
            break;
        case RESULT_ENDING:
            child = clCSSceneEnding_Create(RoundResult_GetInstance()->ending);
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

/* Picks the step after the one that ended and destroys its scene: after
 * the coin mileage, the new race when the rank improved before the last
 * round, the ending when there is one, else the continue. The new-race
 * branch asks for the backdrop's fade-out, but the coin mileage scene hid it
 * a frame before, and the Hide after it would clear it too
 * (original_bugs.md). */
void clResultType00::Leave(unsigned int state) {
    if (child) {
        switch (state) {
        case RESULT_ACCOLADE:
            if (RoundResult_GetInstance()->challengeShown) {
                this->state = RESULT_NONE;
            } else {
                this->state = RESULT_COIN_MILAGE;
            }
            break;
        case RESULT_GET_TITLE:
            this->state = RESULT_COIN_MILAGE;
            break;
        case RESULT_COIN_MILAGE:
            this->state = RESULT_CONTINUE;
            if (RoundResult_GetInstance()->rankImproved == 1 && g_roundIndex != ROUND_INDEX_LAST_NORMAL && g_roundIndex != ROUND_INDEX_LAST &&
                g_cupId < CUP_MR_CHALLENGE) {
                g_flashFx->FadeOut();
                this->state = RESULT_GET_RACE;
            }
            if (RoundResult_GetInstance()->HasEnding() == 1) {
                clSound::stopStreamIfPlaying(BGM_SYS_SLT);
                this->state = RESULT_ENDING;
            }
            g_flashFx->Hide();
            break;
        case RESULT_GET_RACE:
            this->state = RESULT_CONTINUE;
            g_flashFx->Show();
            break;
        case RESULT_CONTINUE:
            g_flashFx->FadeOut();
            TitleDisplay_GetOrCreate()->Stop();
            if (!g_continueChosen) {
                this->state = RESULT_GAME_OVER;
            } else {
                this->state = RESULT_NONE;
            }
            break;
        case RESULT_ENDING:
            clSound::playBgm(BGM_SYS_SLT);
            this->state = RESULT_CONTINUE;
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
