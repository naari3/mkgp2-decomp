extern void *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdSpace(void *self);

extern int g_cardCmdRetriesLeft;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardCmdResult;
extern unsigned char g_cardCmdBusy;

/* 0x80092B18: start a space command and remember whether it was sent. */
unsigned char Sci2Card_BeginSpace(void)
{
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    g_cardCmdResult = Sci2Card_SendCmdSpace(Sci2Card_Singleton_Get());
    return g_cardCmdResult;
}
