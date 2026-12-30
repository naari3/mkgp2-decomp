/*
 * UI sound-effect helpers: small SoundMgr_Play wrappers used by the menu and
 * result scenes, one unit.
 */
#include "game/SoundIds.h"
#include "game/UISeHelpers.h"
#include "game/clsound/ClSound.h"
#include "game/BootDispatcher.h"

/* .rodata 0x803BFF40..0x803BFF68: the card menus' countdowns in frames, by
 * menu (clMnCardT0 reads [0], clMnCardT01 [1]; the retry timeouts are read
 * by clMnCardT00 [0] and clMnCardT01 [1]). The table starts this unit's
 * .rodata (8-aligned after clCardErrCheck's). */
const int g_cardMenuTimeouts[5] = {
    1200, 1200, 600, 600, 1200
};
const int g_cardMenuRetryTimeouts[5] = {
    1200, 1200, 1200, 600, 1200
};

void UiSE_SelectChange(void) { SoundMgr_Play(SE_MENU_SELECT_CHANGE); }

void UiSE_CursorMove(void) { SoundMgr_Play(SE_MENU_CURSOR); }

void UiSE_Decide2(void) { SoundMgr_Play(SE_MENU_DECIDE); }

void UiSE_KeyPress(void) { SoundMgr_Play(SE_MENU_KEY); }

void UiSE_Decide(void) { SoundMgr_Play(SE_MENU_DECIDE); }

/* One character erased in the name entry. */
void UiSE_Backspace(void) { SoundMgr_Play(SE_NAME_BACKSPACE); }

/* The entered card name is not allowed. */
void UiSE_NameRejected(void) { SoundMgr_Play(SE_NAME_REJECTED); }

/* The time warning sound at 180, 120 and 60; nothing at other values. */
void UiSE_CountdownTick(int time) {
    if (time == 180 || time == 120 || time == 60) {
        SoundMgr_Play(SE_TIME_WARNING);
    }
}

/* The time-left voice at 300, 180, 120 and 60 (the first in two languages);
 * nothing at other values. */
void UiSE_TimeVoice(int time) {
    if (time == 300) {
        if (isEnglishVersion() == 0) {
            SoundMgr_Play(SE_TIME_VOICE_300);
        } else {
            SoundMgr_Play(SE_TIME_VOICE_300_E);
        }
    } else if (time == 180) {
        SoundMgr_Play(SE_TIME_VOICE_180);
    } else if (time == 120) {
        SoundMgr_Play(SE_TIME_VOICE_120);
    } else if (time == 60) {
        SoundMgr_Play(SE_TIME_VOICE_60);
    }
}

void UiSE_NamCamDone(void) { SoundMgr_Play(SE_NAMCAM_CONFIRM); }

/* A message panel (FlowPanel) opens or closes: no sound. */
void UiSE_PanelOpen(void) {}

void UiSE_PanelClose(void) {}

/* The item roulette (clFlowRoulette): the reels' spin loop, started while
 * the reels drop in and stopped with the first reel. */
void UI_PlayRouletteSpinSE(void) { SoundMgr_Play(SE_ROULETTE_SPIN); }

void UI_StopRouletteSpinSE(void) { clSound::stop(SE_ROULETTE_SPIN); }

/* The click of a reel stopping (clFlowRoulette passes 0; 1 plays the other
 * click). */
void UI_PlayRouletteStopSE(int other) {
    if (other == 0) {
        SoundMgr_Play(SE_ROULETTE_STOP);
    } else {
        SoundMgr_Play(SE_ROULETTE_STOP_ALT);
    }
}
