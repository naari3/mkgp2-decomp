#include "game/BootDispatcher.h"

extern int g_abortReceiptStep;
#include "game/Sci2CardRW.h"
#include "game/CardSession_OnServiceTriggerAbort.h"

/* 0x80092408: abort a pending card session when the service latch fires. */
unsigned char CardSession_OnServiceTriggerAbort(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        return 1;
    }
    if (g_cardInReader == 0) {
        return 1;
    }
    g_abortReceiptPending = 1;
    g_abortReceiptStep = 0;
    return 1;
}
