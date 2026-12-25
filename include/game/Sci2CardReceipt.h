#ifndef GAME_SCI2CARDRECEIPT_H
#define GAME_SCI2CARDRECEIPT_H
#include "game/types/PlayerData.h"

/* Receipt print flow shared by the card session ticks. The out-of-line
 * copies live in Sci2Card_PrintReceipt.c; the session ticks inline them. */

extern struct Sci2Card *Sci2Card_Singleton_Get(void);
#include "game/Sci2Card_Status.h"
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
extern unsigned char Sci2Card_IsCommandDone(struct Sci2Card *card);
extern int Sci2Card_BuildScoreReceiptLine(int line);
extern int Sci2Card_BuildRetryReceiptLine(int line);
unsigned char Sci2Card_PrintReceipt_PollState(void);
unsigned char Sci2Card_PrintReceipt_StartFlow(int mode, unsigned char header, unsigned char retry);

extern int g_cardPrintErrorCode;
extern int g_registerReceiptStep;
extern int g_abortReceiptStep;
extern int g_cardCmdRetriesLeft;
extern int g_receiptPartAtSave;
extern int g_cardReceiptMode;
extern int g_cardUnpackStatus;
extern int g_cardReceiptLine;
extern unsigned char g_cardCmdResult;
extern unsigned char g_abortReceiptPending;
extern unsigned char g_registerReceiptPending;
extern unsigned char g_cardCmdBusy;
extern unsigned char g_cardReceiptRetry;
extern int g_receiptHighlightLine;

#include "game/Sci2CardFailCode.h"

static inline unsigned char Receipt_IsDone(int line)
{
    unsigned char done = 0;

    if (line >= 9 && g_cardReceiptMode == RECEIPT_BODY) {
        done = 1;
    } else if (line >= 10) {
        done = 1;
    } else if (line >= 2 && g_cardReceiptMode == RECEIPT_HEADER) {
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
        g_cardPrintErrorCode = CARDRW_OK;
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
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    g_cardReceiptMode = mode;
    g_cardPrintErrorCode = CARDRW_PENDING;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    g_cardReceiptLine = 0;
    g_receiptHighlightLine = 0;
    Sci2Card_Singleton_Get();
    if (g_cardReceiptMode == RECEIPT_HEADER || g_cardReceiptMode == RECEIPT_FULL) {
        if (header == 1) {
            Receipt_BuildLine(-3);
        } else {
            Receipt_BuildLine(0);
        }
    } else {
        g_cardReceiptLine = g_cardReceiptMode == RECEIPT_RECORDS ? 9 : 2;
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
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    if (g_cardPrintErrorCode != CARDRW_PENDING) {
        return 1;
    }
    card = Sci2Card_Singleton_Get();
    Sci2Card_GetResponseStatus(Sci2Card_Singleton_Get(), &status1, &status2, &status3);
    if (Sci2Card_IsIdleOrExhausted(card) == 1) {
        if (!Sci2Card_IsReplyOk(card)) {
            Sci2Card_SetFailCode();
            return 1;
        }
        if (Sci2Card_IsCommandDone(card) == 1) {
            if (Receipt_Advance() == 1) {
                g_cardCmdBusy = 0;
                g_cardPrintErrorCode = CARDRW_OK;
                g_cardReceiptRetry = 0;
                return 1;
            }
        }
    }
    return 0;
}

#endif
