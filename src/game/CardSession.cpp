/*
 * 0x8020F220..0x8020F44C: card session flag reset and getters, the
 * session steps (read/write kick, print and eject) and the service trigger
 * checks.
 */

#include "game/types/PlayerData.h"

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
extern PlayerData g_playerData;
unsigned char card_rw_kick_state_machine(void);
unsigned char card_rw_state_machine_short(void);
unsigned char Sci2Card_EjectAndFinalize_Step(void);
int Sci2Card_GetPrintErrorCode(void);
int Sci2Card_GetUnpackStatusCode(void);
unsigned char Sci2Card_IsCardInReader(void);
void card_eject_init(void);
void CardSession_OnServiceTriggerAbort(void);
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

int CardSession_GetEjectError(void) {
    return g_cardSessionEjectError;
}

int CardSession_GetRwError(void) {
    return g_cardSessionRwError;
}

unsigned char CardSession_IsFinished(void) {
    return g_cardSessionFinished;
}

unsigned char CardSession_IsRwDone(void) {
    return g_cardSessionRwDone;
}

unsigned char CardSession_IsRwStarted(void) {
    return g_cardSessionRwStarted;
}

void CardSession_Step(void) {
    if (g_cardSessionActive && g_cardSessionFinished != 1) {
        if (!g_cardSessionRwStarted) {
            if (card_rw_kick_state_machine()) {
                g_cardSessionRwStarted = 1;
            }
        } else if (!g_cardSessionRwDone) {
            if (card_rw_state_machine_short() == 1) {
                g_cardSessionRwError = Sci2Card_GetPrintErrorCode();
                g_cardSessionRwDone = 1;
            }
        } else if (g_cardSessionEjectRequested == 1) {
            if (!g_cardSessionEjectStarted) {
                g_cardSessionEjectStarted = 1;
                card_eject_init();
            }
            if (Sci2Card_EjectAndFinalize_Step() == 1) {
                g_cardSessionEjectError = Sci2Card_GetPrintErrorCode();
                g_cardSessionFinished = 1;
            }
        }
    }
}

void CardSession_RequestEject(void) {
    if (Sci2Card_IsCardInReader()) {
        g_cardSessionEjectRequested = 1;
    }
}

void CardSession_Start(unsigned char force) {
    if (Sci2Card_IsCardInReader()) {
        if (force || (Sci2Card_GetUnpackStatusCode() != 5 && g_playerData.cardState == 2)) {
            g_cardSessionActive = 1;
        }
    }
}

int CardSession_AbortForService(void) {
    if (g_cardSessionAborted == 1) {
        return 0;
    }
    if (g_playerData.cardState != 2) {
        return 1;
    }
    g_cardSessionAborted = 1;
    CardSession_OnServiceTriggerAbort();
    return 1;
}
}
