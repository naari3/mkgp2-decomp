/* clResultType02, the battle result flow (the file name is a leftover):
 * accolade, coin mileage, continue (clRsContinueBT), game over. */
#define STRIPPED_HEADER_FUNCTION HudAlternate_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
/* Deferred generation: definitions are in reverse target-address order. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType02.h"
#include "game/clFlow.h"
#include "game/SceneRoleTransitions.h"
clResultType02::clResultType02() {
    state = RESULT_ACCOLADE;
    Enter(state);
}
clResultType02::~clResultType02() {}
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
                if (clStream_IsPlaying(BGM_SYS_SLT)) {
                    clStream_stop(BGM_SYS_SLT);
                }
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
