/* clResultType02, the battle result flow:
 * accolade, coin mileage, continue (clRsContinueBT), game over. */
#include "game/GameIds.h"
/* Deferred generation: definitions are in reverse target-address order. */
#include "game/ResultBgm.h"
#include "game/types/clResultType02.h"
#include "game/clFlow.h"
#include "game/SceneRoleTransitions.h"
#include "game/clsound/ClSound.h"
/* Always starts with the accolade. */
clResultType02::clResultType02() {
    state = RESULT_ACCOLADE;
    Enter(state);
}
clResultType02::~clResultType02() {}
/* Starts the child scene of a step, as clResultType00::Enter does. */
void clResultType02::Enter(unsigned int state) {
    if (!child) {
        RoundResult_GetInstance()->UpdateShowResult();
        switch (state) {
        case RESULT_ACCOLADE:
            ResultBgm_Ensure();
            child = clCSSceneAccolade_Create();
            break;
        case RESULT_COIN_MILAGE:
            g_flashFx->Show();
            ResultBgm_Ensure();
            child = clCSSceneCoinMilage_Create();
            break;
        case RESULT_CONTINUE:
            g_flashFx->Show();
            ResultBgm_Ensure();
            child = clRsContinueBT_Create();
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

/* Picks the step after the one that ended (accolade, coin mileage,
 * continue, game over unless continued; the game over clears the continue
 * flags) and destroys its scene. The continue step fades the backdrop out
 * twice. */
void clResultType02::Leave(unsigned int state) {
    if (child) {
        switch (state) {
        case RESULT_ACCOLADE:
            this->state = RESULT_COIN_MILAGE;
            break;
        case RESULT_COIN_MILAGE:
            this->state = RESULT_CONTINUE;
            g_flashFx->Hide();
            break;
        case RESULT_CONTINUE:
            g_flashFx->FadeOut();
            if (g_continueChosen) {
                clSound::stopStreamIfPlaying(BGM_SYS_SLT);
                this->state = RESULT_NONE;
            } else {
                this->state = RESULT_GAME_OVER;
            }
            g_flashFx->FadeOut();
            break;
        case RESULT_GAME_OVER:
            g_continueChosen = 0;
            g_continueAsBattleGuest = 0;
            g_continueAfterGpClear = 0;
            this->state = RESULT_NONE;
            break;
        }
        if (child) {
            child->Destroy();
            child = 0;
        }
    }
}
