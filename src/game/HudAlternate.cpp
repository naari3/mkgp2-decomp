#define STRIPPED_HEADER_FUNCTION HudAlternate_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
/* Deferred generation: definitions are in reverse target-address order. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType02.h"
extern "C" {
extern unsigned char g_continueAsBattleGuest, g_continueAfterGpClear;
clSceneInterface *clRsContinueBT_Create();
}
clResultType02::clResultType02() {
    state=RESULT_ACCOLADE;
    Enter(state);
}
clResultType02::~clResultType02() {}
void clResultType02::Enter(unsigned int state) {
    if (!this->child) {
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        switch (state) {
        case RESULT_ACCOLADE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clCSSceneAccolade_Create(); break;
        case RESULT_COIN_MILAGE:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case RESULT_CONTINUE:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clRsContinueBT_Create(); break;
        case RESULT_GAME_OVER:
            if (clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
            RoundResult_Destroy(); this->child=new clGameOver; break;
        default: this->child=0; break;
        }
    }
}
void clResultType02::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case RESULT_ACCOLADE: this->state=RESULT_COIN_MILAGE; break;
        case RESULT_COIN_MILAGE: this->state=RESULT_CONTINUE; FlashFx_Hide(g_flashFx); break;
        case RESULT_CONTINUE:
            FlashFx_FadeOut(g_flashFx);
            if (g_continueChosen) {
                if (clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
                this->state=RESULT_NONE;
            } else this->state=RESULT_GAME_OVER;
            FlashFx_FadeOut(g_flashFx); break;
        case RESULT_GAME_OVER:
            g_continueChosen=0; g_continueAsBattleGuest=0; g_continueAfterGpClear=0;
            this->state=RESULT_NONE; break;
        }
        if (this->child) { this->child->Destroy(); this->child=0; }
    }
}
