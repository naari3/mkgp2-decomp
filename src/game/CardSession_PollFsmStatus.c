#include "game/Sci2Card.h"
#include "game/Sci2Card_Status.h"
#include "game/Sci2CardRW.h"
#include "game/CardSession_PollFsmStatus.h"


#include "game/Sci2CardFailCode.h"

/* 0x80092F4C: step the card read/write state machine; once it finishes,
 * keep a success code or record the failure code. */
unsigned char CardSession_PollFsmStatus(void)
{
    if (!card_rw_state_machine()) {
        return 0;
    }
    if (g_cardPrintErrorCode == CARDRW_OK) {
        g_cardPrintErrorCode = CARDRW_OK;
        return 1;
    }
    Sci2Card_SetFailCode();
    return 1;
}
