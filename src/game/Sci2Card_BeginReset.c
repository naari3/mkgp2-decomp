typedef struct Sci2Card Sci2Card; /* game/types/Sci2Card.h */
extern Sci2Card *Sci2Card_Singleton_Get(void);
extern unsigned char Sci2Card_SendCmdReset(Sci2Card *self);

extern int g_cardCmdRetriesLeft;
extern int g_cardPrintErrorCode;
extern unsigned char g_cardCmdResult;
#include "game/Sci2CardRW.h"

/* 0x80092D04: start a reset command and remember whether it was sent. */
unsigned char Sci2Card_BeginReset(void)
{
    g_cardPrintErrorCode = 0;
    g_cardCmdBusy = 1;
    g_cardCmdResult = 0;
    g_cardCmdRetriesLeft = 5;
    g_cardCmdResult = Sci2Card_SendCmdReset(Sci2Card_Singleton_Get());
    return g_cardCmdResult;
}
