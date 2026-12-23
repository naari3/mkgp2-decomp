extern struct Sci2Card *Sci2Card_Singleton_Get(void);
#include "game/Sci2Card_Status.h"

extern int g_cardCmdRetriesLeft;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardCmdResult;
#include "game/Sci2CardRW.h"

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
