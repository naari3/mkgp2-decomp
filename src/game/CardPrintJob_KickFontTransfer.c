extern unsigned char ServiceLatch_CheckTriggered(void);

extern int g_cardCmdRetriesLeft;
extern int lbl_806CF0E8;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardCmdResult;
extern int g_cardCmdStep;
extern unsigned char g_cardCmdBusy;
extern int CardPrintJob_bss_806D1240;

static inline void CardPrintJob_ResetCommand(void)
{
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
}

/* 0x800948D4: start the font transfer of a print job. */
unsigned char CardPrintJob_KickFontTransfer(void)
{
    if (!ServiceLatch_CheckTriggered()) {
        CardPrintJob_ResetCommand();
        g_cardPrintErrorCode = 1;
        return 1;
    }
    lbl_806CF0E8 = 3;
    CardPrintJob_ResetCommand();
    g_cardCmdStep = 0;
    CardPrintJob_bss_806D1240 = 0;
    return 1;
}
