extern unsigned char ServiceLatch_CheckTriggered(void);

extern int g_abortReceiptStep;
extern unsigned char g_cardInReader;
extern unsigned char g_abortReceiptPending;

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
