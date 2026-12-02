extern unsigned char ServiceLatch_CheckTriggered(void);

extern unsigned char g_registerReceiptPending;

/* 0x80092918: arm the card registration once the service latch fires. */
void CardRegister_KickoffArm(void)
{
    if (ServiceLatch_CheckTriggered()) {
        g_registerReceiptPending = 1;
    }
}
