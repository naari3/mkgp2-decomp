#ifndef GAME_UISEHELPERS_H
#define GAME_UISEHELPERS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void UiSE_CountdownTick(int t);
void UiSE_CursorMove(void);
void UiSE_Decide(void);
void UiSE_Decide2(void);
void UiSE_KeyPress(void);
void UiSE_SelectChange(void);
void UI_PlaySeClSound4D(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern const int g_cardMenuTimeouts[];
extern const int g_cardMenuRetryTimeouts[];
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void UI_PlaySeDecide(void);
void UI_PlaySeToggle(int);
void UiSE_Backspace(void);
void UiSE_NameRejected(void);
void UiSE_PanelClose(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_UISEHELPERS_H */
