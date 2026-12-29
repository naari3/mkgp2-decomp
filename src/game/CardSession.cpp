/*
 * 0x8020F220..0x8020F44C: the card session of a race: flag reset and
 * getters, the step (start the card write, poll it, then eject when asked)
 * and the one print of the race results on the card face.
 */

#include "game/CardSession.h"
#include "game/types/PlayerData.h"
#include "game/Sci2CardRW.h"

extern "C" {
unsigned char g_cardSessionResultsQueued;
unsigned char g_cardSessionActive;
unsigned char g_cardSessionRwStarted;
unsigned char g_cardSessionRwDone;
unsigned char g_cardSessionEjectStarted;
unsigned char g_cardSessionEjectRequested;
unsigned char g_cardSessionFinished;
int g_cardSessionRwError;
int g_cardSessionEjectError;
}

/* Queues the results print once per session; 0 when it was already queued. */
extern "C" int CardSession_PrintResults(void) {
    if (g_cardSessionResultsQueued == 1) {
        return 0;
    }
    if (g_playerData.cardState != CARDVER_CURRENT) {
        return 1;
    }
    g_cardSessionResultsQueued = 1;
    CardPrint_QueueResults();
    return 1;
}

/* Starts a session when a card is in: a current-format card with plays
 * left, or any card with force set. */
extern "C" void CardSession_Start(unsigned char force) {
    if (Sci2Card_IsCardInReader()) {
        if (force || (Sci2Card_GetUnpackStatusCode() != CARDREAD_NO_PLAYS &&
                      g_playerData.cardState == CARDVER_CURRENT)) {
            g_cardSessionActive = 1;
        }
    }
}

/* Asks for the eject at the end of the session; only with a card in. */
extern "C" void CardSession_RequestEject(void) {
    if (Sci2Card_IsCardInReader()) {
        g_cardSessionEjectRequested = 1;
    }
}

/* Runs each frame while a session is active: writes the card and prints
 * its face with the card staying in (card_rw_state_machine_short), the
 * result in g_cardSessionRwError; then, once CardSession_RequestEject asked
 * for it, ejects the card (result in g_cardSessionEjectError) and ends the
 * session. */
extern "C" void CardSession_Step(void) {
    if (g_cardSessionActive && g_cardSessionFinished != 1) {
        if (!g_cardSessionRwStarted) {
            if (card_rw_kick_state_machine()) {
                g_cardSessionRwStarted = 1;
            }
        } else if (!g_cardSessionRwDone) {
            if (card_rw_state_machine_short() == 1) {
                g_cardSessionRwError = Sci2Card_GetJobResult();
                g_cardSessionRwDone = 1;
            }
        } else if (g_cardSessionEjectRequested == 1) {
            if (!g_cardSessionEjectStarted) {
                g_cardSessionEjectStarted = 1;
                card_eject_init();
            }
            if (Sci2Card_EjectAndFinalize_Step() == 1) {
                g_cardSessionEjectError = Sci2Card_GetJobResult();
                g_cardSessionFinished = 1;
            }
        }
    }
}

extern "C" unsigned char CardSession_IsRwStarted(void) {
    return g_cardSessionRwStarted;
}

extern "C" unsigned char CardSession_IsRwDone(void) {
    return g_cardSessionRwDone;
}

extern "C" unsigned char CardSession_IsFinished(void) {
    return g_cardSessionFinished;
}

extern "C" int CardSession_GetRwError(void) {
    return g_cardSessionRwError;
}

extern "C" int CardSession_GetEjectError(void) {
    return g_cardSessionEjectError;
}

/* Forgets the card session: no results queued, nothing read, written or
 * ejected, both results pending, and no longer waiting for a card. */
extern "C" void CardSession_Reset(void) {
    g_cardSessionResultsQueued = 0;
    g_cardSessionActive = 0;
    g_cardSessionRwDone = 0;
    g_cardSessionRwStarted = 0;
    g_cardSessionFinished = 0;
    g_cardSessionEjectRequested = 0;
    g_cardSessionEjectStarted = 0;
    g_cardSessionRwError = CARDRW_PENDING;
    g_cardSessionEjectError = CARDRW_PENDING;
    card_clear_insert_waiting();
}
