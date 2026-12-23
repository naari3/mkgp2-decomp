#define STRIPPED_HEADER_FUNCTION HudFlow_StrippedHeaderFunction
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
#include "game/types/clResultType00.h"
clResultType00::clResultType00() {
    int cup=g_cupId;
    SetTableVariant(0);
    if (cup >= 9) {
        if (has_title_changed() == 1) state=1; else state=2;
    } else if (!g_raceEnded) {
        if (has_title_changed() == 1) state=1; else state=2;
        SetTableVariant(1);
    } else state=0;
    Enter(state);
}
clResultType00::~clResultType00() {}
void clResultType00::Enter(unsigned int state) {
    clResultType00 *self=this;
    if (!self->child) {
        RoundResult_UpdateShowResult(RoundResult_GetInstance());
        switch (state) {
        case 0:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            self->child=clCSSceneAccolade_Create(); break;
        case 1:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            FlashFx_Show(g_flashFx); self->child=clCSSceneGetTitle_Create(); break;
        case 2:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            FlashFx_Show(g_flashFx); self->child=clCSSceneCoinMilage_Create(); break;
        case 3:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            self->child=clCSSceneGetRace_Create(); break;
        case 4:
            if (!clStream_IsPlaying(1)) { ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); }
            FlashFx_Restart(g_flashFx); self->child=clRsContinueGP_Create(); break;
        case 5: self->child=clCSSceneEnding_Create(RoundResult_GetInstance()->ending); break;
        case 6:
            if (clStream_IsPlaying(1)) clStream_stop(1);
            RoundResult_Destroy(); self->child=new clGameOver; break;
        default: self->child=0; break;
        }
    }
}
void clResultType00::Leave(unsigned int state) {
    clResultType00 *self=this;
    if (self->child) {
        switch (state) {
        case 0: if (RoundResult_GetInstance()->challengeShown) self->state=-1; else self->state=2; break;
        case 1: self->state=2; break;
        case 2:
            self->state=4;
            if (RoundResult_GetInstance()->rankImproved == 1 && g_roundIndex != 3 && g_roundIndex != 7 && g_cupId < CUP_MR_CHALLENGE) {
                FlashFx_FadeOut(g_flashFx); self->state=3;
            }
            if ((unsigned char)(RoundResult_GetInstance()->ending >= 0) == 1) {
                if (clStream_IsPlaying(1)) clStream_stop(1);
                self->state=5;
            }
            FlashFx_Hide(g_flashFx); break;
        case 3: self->state=4; FlashFx_Show(g_flashFx); break;
        case 4:
            FlashFx_FadeOut(g_flashFx); ItemDisplay_Stop(ItemDisplay_GetOrCreate());
            if (!g_continueChosen) self->state=6; else self->state=-1; break;
        case 5:
            ClSound_PlayBgmStream(1,0); clStream_setVolume(1,ClSound_GetBgmVolume()); self->state=4; break;
        case 6: self->state=-1; break;
        }
        if (self->state == -1 && clStream_IsPlaying(1)) clStream_stop(1);
        if (self->child) { self->child->Destroy(); self->child=0; }
    }
}
