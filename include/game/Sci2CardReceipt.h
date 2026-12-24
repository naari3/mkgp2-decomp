#ifndef GAME_SCI2CARDRECEIPT_H
#define GAME_SCI2CARDRECEIPT_H
#include "game/types/PlayerData.h"

/* Receipt print flow shared by the card session ticks. The out-of-line
 * copies live in Sci2Card_PrintReceipt.c; the session ticks inline them. */

extern struct Sci2Card *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_IsIdleOrExhausted(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatusOkNonTerm(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus3Five(struct Sci2Card *card);
extern unsigned char Sci2Card_IsRetryExhausted(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus2Two(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus2One(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus2Three(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus2Five(struct Sci2Card *card);
extern unsigned char Sci2Card_IsStatus2A(struct Sci2Card *card);
extern unsigned char Sci2Card_GetResponseStatus(struct Sci2Card *card, unsigned char *a, unsigned char *b, unsigned char *c);
extern unsigned char ServiceLatch_CheckTriggered(void);
extern unsigned char Sci2Card_IsStatus3Zero(struct Sci2Card *card);
extern int Sci2Card_BuildScoreReceiptLine(int line);
extern int Sci2Card_BuildRetryReceiptLine(int line);
unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);

extern int g_cardPrintErrorCode;
extern int g_registerReceiptStep;
extern int g_abortReceiptStep;
extern int g_cardCmdRetriesLeft;
extern int g_receiptErrorSource;
extern int g_cardReceiptMode;
extern int g_cardUnpackStatus;
extern int g_cardReceiptLine;
extern unsigned char g_cardCmdResult;
extern unsigned char g_abortReceiptPending;
extern unsigned char g_registerReceiptPending;
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
extern int g_receiptHighlightLine;
extern PlayerData g_playerData;

/* Map the card's failure status to an error code (0 = not determined). */
static inline void Sci2Card_SetFailCode(void)
{
    struct Sci2Card *card = Sci2Card_Singleton_Get();
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;

    g_cardPrintErrorCode = 0;
    if (Sci2Card_IsStatus3Five(card) == 1) {
        g_cardPrintErrorCode = 2;
    }
    if (Sci2Card_IsRetryExhausted(card) == 1) {
        g_cardPrintErrorCode = 101;
    }
    if (Sci2Card_IsStatus2Two(card) == 1) {
        g_cardPrintErrorCode = 102;
    }
    if (Sci2Card_IsStatus2One(card) == 1) {
        g_cardPrintErrorCode = 103;
    }
    if (Sci2Card_IsStatus2Three(card) == 1) {
        g_cardPrintErrorCode = 104;
    }
    if (Sci2Card_IsStatus2Five(card) == 1) {
        g_cardPrintErrorCode = 105;
    }
    if (Sci2Card_IsStatus2A(card) == 1) {
        g_cardPrintErrorCode = 106;
    }
    if (g_cardPrintErrorCode == 0) {
        Sci2Card_GetResponseStatus(card, &status1, &status2, &status3);
        if (status3 == 50) {
            g_cardPrintErrorCode = 100;
        } else {
            g_cardPrintErrorCode = 1;
        }
    }
}

static inline unsigned char Receipt_IsDone(int line)
{
    unsigned char done = 0;

    if (line >= 9 && g_cardReceiptMode == 1) {
        done = 1;
    } else if (line >= 10) {
        done = 1;
    } else if (line >= 2 && g_cardReceiptMode == 0) {
        done = 1;
    }
    return done;
}

static inline void Receipt_BuildLine(int line)
{
    int next;

    if (g_cardReceiptRetry == 0) {
        next = Sci2Card_BuildScoreReceiptLine(line);
    } else {
        next = Sci2Card_BuildRetryReceiptLine(line);
    }
    g_cardReceiptLine = next;
}

static inline unsigned char Receipt_Advance(void)
{
    int line = g_cardReceiptLine;

    if (Receipt_IsDone(line) == 1) {
        g_cardCmdBusy = 0;
        g_cardPrintErrorCode = 1;
        g_cardReceiptRetry = 0;
        return 1;
    }
    Receipt_BuildLine(line);
    return 0;
}

static inline unsigned char Receipt_StartFlow(int mode, unsigned char header, unsigned char retry)
{
    g_cardReceiptRetry = retry;
    if (!ServiceLatch_CheckTriggered()) {
        g_cardCmdBusy = 1;
        g_cardCmdResult = 0;
        g_cardCmdRetriesLeft = 5;
        g_cardPrintErrorCode = 1;
        return 1;
    }
    g_cardReceiptMode = mode;
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    g_cardReceiptLine = 0;
    g_receiptHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == 0 || g_cardReceiptMode == 3) {
        if (header == 1) {
            Receipt_BuildLine(-3);
        } else {
            Receipt_BuildLine(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == 2 ? 9 : 2;
        if (Receipt_Advance() == 1) {
            return 1;
        }
    }
    return 1;
}

static inline unsigned char Receipt_PollState(void)
{
    void *card;
    unsigned char status1;
    unsigned char status2;
    unsigned char status3;

    if (!ServiceLatch_CheckTriggered()) {
        g_cardPrintErrorCode = 1;
        return 1;
    }
    if (g_cardPrintErrorCode != 0) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsStatusOkNonTerm(card)) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (Sci2Card_IsStatus3Zero(card) == 1) {
            if (Receipt_Advance() == 1) {
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = 1;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}

#endif
