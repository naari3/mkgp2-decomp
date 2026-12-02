/*
 * 0x8020F220: card session flag reset.
 */

extern "C" {
extern unsigned char g_cardSessionAborted;
extern unsigned char g_cardSessionActive;
extern unsigned char g_cardSessionRwStarted;
extern unsigned char g_cardSessionRwDone;
extern unsigned char g_cardSessionEjectStarted;
extern unsigned char g_cardSessionEjectRequested;
extern unsigned char g_cardSessionFinished;
extern int g_cardSessionRwError;
extern int g_cardSessionEjectError;
void card_ping_clear_pending_flag(void);

void CardSession_Reset(void) {
    g_cardSessionAborted = 0;
    g_cardSessionActive = 0;
    g_cardSessionRwDone = 0;
    g_cardSessionRwStarted = 0;
    g_cardSessionFinished = 0;
    g_cardSessionEjectRequested = 0;
    g_cardSessionEjectStarted = 0;
    g_cardSessionRwError = 0;
    g_cardSessionEjectError = 0;
    card_ping_clear_pending_flag();
}
}
