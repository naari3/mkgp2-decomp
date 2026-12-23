#define STRIPPED_HEADER_FUNCTION HudFlow_StrippedHeaderFunction
#include "game/ItemDisplay.h"
#include "game/types/StrippedHeaderFunction.h"
#include "game/GameIds.h"
#include "game/types/clResultType00.h"
clResultType00::clResultType00() {
    int cup=g_cupId;
    SetTableVariant(0);
    if (cup >= CUP_MR_CHALLENGE) {
        if (has_title_changed() == 1) state=RESULT_GET_TITLE; else state=RESULT_COIN_MILAGE;
    } else if (!g_raceEnded) {
        if (has_title_changed() == 1) state=RESULT_GET_TITLE; else state=RESULT_COIN_MILAGE;
        SetTableVariant(1);
    } else state=RESULT_ACCOLADE;
    Enter(state);
}
clResultType00::~clResultType00() {}
void clResultType00::Enter(unsigned int state) {
    clResultType00 *self=this;
    if (!self->child) {
        (RoundResult_GetInstance())->UpdateShowResult();
        switch (state) {
        case RESULT_ACCOLADE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            self->child=clCSSceneAccolade_Create(); break;
        case RESULT_GET_TITLE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            g_flashFx->Show(); self->child=clCSSceneGetTitle_Create(); break;
        case RESULT_COIN_MILAGE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            g_flashFx->Show(); self->child=clCSSceneCoinMilage_Create(); break;
        case RESULT_GET_RACE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            self->child=clCSSceneGetRace_Create(); break;
        case RESULT_CONTINUE:
            if (!clStream_IsPlaying(BGM_SYS_SLT)) { ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); }
            g_flashFx->Restart(); self->child=clRsContinueGP_Create(); break;
        case RESULT_ENDING: self->child=clCSSceneEnding_Create(RoundResult_GetInstance()->ending); break;
        case RESULT_GAME_OVER:
            if (clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
            RoundResult_Destroy(); self->child=new clGameOver; break;
        default: self->child=0; break;
        }
    }
}
void clResultType00::Leave(unsigned int state) {
    clResultType00 *self=this;
    if (self->child) {
        switch (state) {
        case RESULT_ACCOLADE: if (RoundResult_GetInstance()->challengeShown) self->state=RESULT_NONE; else self->state=RESULT_COIN_MILAGE; break;
        case RESULT_GET_TITLE: self->state=RESULT_COIN_MILAGE; break;
        case RESULT_COIN_MILAGE:
            self->state=RESULT_CONTINUE;
            if (RoundResult_GetInstance()->rankImproved == 1 && g_roundIndex != 3 && g_roundIndex != 7 && g_cupId < CUP_MR_CHALLENGE) {
                g_flashFx->FadeOut(); self->state=RESULT_GET_RACE;
            }
            if ((unsigned char)(RoundResult_GetInstance()->ending >= 0) == 1) {
                if (clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
                self->state=RESULT_ENDING;
            }
            g_flashFx->Hide(); break;
        case RESULT_GET_RACE: self->state=RESULT_CONTINUE; g_flashFx->Show(); break;
        case RESULT_CONTINUE:
            g_flashFx->FadeOut(); ItemDisplay_GetOrCreate()->Stop();
            if (!g_continueChosen) self->state=RESULT_GAME_OVER; else self->state=RESULT_NONE; break;
        case RESULT_ENDING:
            ClSound_PlayBgmStream(BGM_SYS_SLT,0); clStream_setVolume(BGM_SYS_SLT,ClSound_GetBgmVolume()); self->state=RESULT_CONTINUE; break;
        case RESULT_GAME_OVER: self->state=RESULT_NONE; break;
        }
        if (self->state == RESULT_NONE && clStream_IsPlaying(BGM_SYS_SLT)) clStream_stop(BGM_SYS_SLT);
        if (self->child) { self->child->Destroy(); self->child=0; }
    }
}
