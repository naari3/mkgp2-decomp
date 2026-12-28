/*
 * UI sound-effect helpers @ 0x801FE150..0x801FE3BC: small SoundMgr_Play
 * wrappers used by the menu and result scenes, one unit.
 */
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

void UiSE_SelectChange(void) { SoundMgr_Play(5); }

void UiSE_CursorMove(void) { SoundMgr_Play(6); }

void UiSE_Decide2(void) { SoundMgr_Play(8); }

void UiSE_KeyPress(void) { SoundMgr_Play(9); }

void UiSE_Decide(void) { SoundMgr_Play(8); }

/* One character erased in the name entry. */
void UiSE_Backspace(void) { SoundMgr_Play(0xB); }

/* The entered card name is not allowed. */
void UiSE_NameRejected(void) { SoundMgr_Play(0xC); }

void UiSE_CountdownTick(int time) {
    if (time == 180 || time == 120 || time == 60) {
        SoundMgr_Play(3);
    }
}

/* The time-left voice at 300, 180, 120 and 60 (the first in two languages);
 * nothing at other values. */
extern "C" void UiSE_TimeVoice(int time) {
    if (time == 300) {
        if (isEnglishVersion() == 0) {
            SoundMgr_Play(0x12);
        } else {
            SoundMgr_Play(0x11);
        }
    } else if (time == 180) {
        SoundMgr_Play(0x13);
    } else if (time == 120) {
        SoundMgr_Play(0x14);
    } else if (time == 60) {
        SoundMgr_Play(0x15);
    }
}

extern "C" void UiSE_NamCamDone(void) { SoundMgr_Play(0x16); }

extern "C" void UiSE_PanelOpen(void) {}

/* Hooks with no sound left in them. */
void UiSE_PanelClose(void) {}

void UI_PlayRouletteSpinSE(void) { SoundMgr_Play(0x4D); }

void UI_StopRouletteSpinSE(void) { ClSound_Stop(0x4D); }

/* The item roulette (clFlowRoulette): the reels' spin loop, started while
 * the reels drop in and stopped with the first reel, and the click of a reel
 * stopping (clFlowRoulette passes 0; 1 plays the other click). */
void UI_PlayRouletteStopSE(int other) {
    if (other == 0) {
        SoundMgr_Play(0x4E);
    } else {
        SoundMgr_Play(0x4F);
    }
}
