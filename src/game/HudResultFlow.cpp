/* Deferred generation emits definitions in reverse target-address order.
 * The compiler emits the primary/secondary vtables and destructor thunk. */
#include "game/HudFlowPrivate.h"
#include "game/types/clResultType01.h"
extern "C" {
HudChild *clCSSceneAccoladeTA_Create();
HudChild *clRsContinueTA_Create();
void CalcEarnedCoins();
}
void clResultType01::Destroy() { delete this; }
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
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clCSSceneAccoladeTA_Create(); break;
        case 1:
            FlashFx_Show(lbl_806D1A60);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clCSSceneGetTitle_Create(); break;
        case 2:
            FlashFx_Show(lbl_806D1A60);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clCSSceneCoinMilage_Create(); break;
        case 4:
            FlashFx_Restart(lbl_806D1A60);
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,fn_801932F8()); }
            this->child=clRsContinueTA_Create(); break;
        case 6:
            if (clStream_IsPlaying(1)) clStream_stop(1);
            RoundResult_Destroy(); this->child=(HudChild *)new HudSmall; break;
        default: this->child=0; break;
        }
    }
}
void clResultType01::Leave(unsigned int state) {
    if (this->child) {
        switch (state) {
        case 0: this->state=2; break;
        case 1: this->state=2; FlashFx_Hide(lbl_806D1A60); break;
        case 2: this->state=4; FlashFx_Hide(lbl_806D1A60); break;
        case 4:
            if (!lbl_806D17F0) this->state=6; else this->state=-1;
            FlashFx_FadeOut(lbl_806D1A60); break;
        case 6: this->state=-1; break;
        }
        if (this->state == -1 && clStream_IsPlaying(1)) clStream_stop(1);
        if (this->child) { this->child->Stop(); this->child=0; }
    }
}
