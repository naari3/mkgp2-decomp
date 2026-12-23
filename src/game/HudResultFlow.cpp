#define STRIPPED_HEADER_FUNCTION HudResultFlow_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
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
    if (g_raceEnded == 1) this->state=0;
    else if (has_title_changed() == 1) this->state=1;
    else this->state=2;
    Enter(this->state);
}
clResultType01::~clResultType01() {}
void clResultType01::Enter(unsigned int state) {
    if (!this->child) {
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        switch (state) {
        case 0:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clCSSceneAccoladeTA_Create(); break;
        case 1:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clCSSceneGetTitle_Create(); break;
        case 2:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case 4:
            FlashFx_Restart(g_flashFx);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clRsContinueTA_Create(); break;
        case 6:
            if (clStream_IsPlaying(1)) clStream_stop(1);
            RoundResult_Destroy(); this->child=new clGameOver; break;
        default: this->child=0; break;
        }
    }
}
void clResultType01::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case 0: this->state=2; break;
        case 1: this->state=2; FlashFx_Hide(g_flashFx); break;
        case 2: this->state=4; FlashFx_Hide(g_flashFx); break;
        case 4:
            if (!g_continueChosen) this->state=6; else this->state=-1;
            FlashFx_FadeOut(g_flashFx); break;
        case 6: this->state=-1; break;
        }
        if (this->state == -1 && clStream_IsPlaying(1)) clStream_stop(1);
        if (this->child) { this->child->Destroy(); this->child=0; }
    }
}
