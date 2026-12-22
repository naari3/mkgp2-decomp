#define STRIPPED_HEADER_FUNCTION HudAlternate_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
/* Deferred generation: definitions are in reverse target-address order. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType02.h"
extern "C" {
extern unsigned char g_continueAsBattleGuest, g_continueAfterGpClear;
clSceneInterface *clRsContinueBT_Create();
}
clResultType02::clResultType02() {
    state=0;
    Enter(state);
}
clResultType02::~clResultType02() {}
void clResultType02::Enter(unsigned int state) {
    if (!this->child) {
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        switch (state) {
        case 0:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clCSSceneAccolade_Create(); break;
        case 2:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case 4:
            FlashFx_Show(g_flashFx);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            this->child=clRsContinueBT_Create(); break;
        case 6:
            if (clStream_IsPlaying(1)) clStream_stop(1);
            RoundResult_Destroy(); this->child=new clGameOver; break;
        default: this->child=0; break;
        }
    }
}
void clResultType02::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case 0: this->state=2; break;
        case 2: this->state=4; FlashFx_Hide(g_flashFx); break;
        case 4:
            FlashFx_FadeOut(g_flashFx);
            if (g_continueChosen) {
                if (clStream_IsPlaying(1)) clStream_stop(1);
                this->state=-1;
            } else this->state=6;
            FlashFx_FadeOut(g_flashFx); break;
        case 6:
            g_continueChosen=0; g_continueAsBattleGuest=0; g_continueAfterGpClear=0;
            this->state=-1; break;
        }
        if (this->child) { this->child->Destroy(); this->child=0; }
    }
}
