/* Deferred generation: definitions are in reverse target-address order. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType02.h"
extern "C" {
extern unsigned char lbl_806D17F1, lbl_806D17F2;
HudChild *clRsContinueBT_Create();
}
void clResultType02::Destroy() { delete this; }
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
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clCSSceneAccolade_Create(); break;
        case 2:
            FlashFx_Show(lbl_806D1A60);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case 4:
            FlashFx_Show(lbl_806D1A60);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clRsContinueBT_Create(); break;
        case 6:
            if (clStream_IsPlaying(1)) clStream_stop(1);
            RoundResult_Destroy(); this->child=(HudChild *)new HudSmall; break;
        default: this->child=0; break;
        }
    }
}
void clResultType02::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case 0: this->state=2; break;
        case 2: this->state=4; FlashFx_Hide(lbl_806D1A60); break;
        case 4:
            FlashFx_FadeOut(lbl_806D1A60);
            if (lbl_806D17F0) {
                if (clStream_IsPlaying(1)) clStream_stop(1);
                this->state=-1;
            } else this->state=6;
            FlashFx_FadeOut(lbl_806D1A60); break;
        case 6:
            lbl_806D17F0=0; lbl_806D17F1=0; lbl_806D17F2=0;
            this->state=-1; break;
        }
        if (this->child) { this->child->Stop(); this->child=0; }
    }
}
