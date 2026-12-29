#ifndef GAME_UISEHELPERS_H
#define GAME_UISEHELPERS_H

extern "C" {

void UiSE_CountdownTick(int t);
void UiSE_CursorMove(void);
void UiSE_Decide(void);
void UiSE_Decide2(void);
void UiSE_KeyPress(void);
void UiSE_PanelOpen(void);
void UiSE_SelectChange(void);
void UI_StopRouletteSpinSE(void);

}

extern "C" {
extern const int g_cardMenuTimeouts[];
extern const int g_cardMenuRetryTimeouts[];
}

extern "C" {

void UI_PlayRouletteSpinSE(void);
void UI_PlayRouletteStopSE(int);
void UiSE_Backspace(void);
void UiSE_NameRejected(void);
void UiSE_PanelClose(void);
void UiSE_TimeVoice(int time);
void UiSE_NamCamDone(void);

}

#endif /* GAME_UISEHELPERS_H */
