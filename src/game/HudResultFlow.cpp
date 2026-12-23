#define STRIPPED_HEADER_FUNCTION HudResultFlow_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
/* Deferred generation emits definitions in reverse target-address order.
 * The compiler emits the primary/secondary vtables and destructor thunk. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType01.h"
extern "C" {
clSceneInterface *clCSSceneAccoladeTA_Create();
clSceneInterface *clRsContinueTA_Create();
#include "game/CoinMilage.h"
}
clResultType01::clResultType01() {
    CalcEarnedCoins();
    if (g_raceEnded == 1) this->state=RESULT_ACCOLADE;
    else if (has_title_changed() == 1) this->state=RESULT_GET_TITLE;
    else this->state=RESULT_COIN_MILAGE;
    Enter(this->state);
}
clResultType01::~clResultType01() {}
void clResultType01::Enter(unsigned int state) {
    if (!this->child) {
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        switch (state) {
        case RESULT_ACCOLADE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clCSSceneAccoladeTA_Create(); break;
        case RESULT_GET_TITLE:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clCSSceneGetTitle_Create(); break;
        case RESULT_COIN_MILAGE:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case RESULT_CONTINUE:
            FlashFx_Restart(g_flashFx);
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            this->child=clRsContinueTA_Create(); break;
        case RESULT_GAME_OVER:
            if (clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
            RoundResult_Destroy(); this->child=new clGameOver; break;
        default: this->child=0; break;
        }
    }
}
void clResultType01::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case RESULT_ACCOLADE: this->state=RESULT_COIN_MILAGE; break;
        case RESULT_GET_TITLE: this->state=RESULT_COIN_MILAGE; FlashFx_Hide(g_flashFx); break;
        case RESULT_COIN_MILAGE: this->state=RESULT_CONTINUE; FlashFx_Hide(g_flashFx); break;
        case RESULT_CONTINUE:
            if (!g_continueChosen) this->state=RESULT_GAME_OVER; else this->state=RESULT_NONE;
            FlashFx_FadeOut(g_flashFx); break;
        case RESULT_GAME_OVER: this->state=RESULT_NONE; break;
        }
        if (this->state == RESULT_NONE && clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
        if (this->child) { this->child->Destroy(); this->child=0; }
    }
}
