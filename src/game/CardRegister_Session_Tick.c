#include "game/Sci2CardReceipt.h"
#include "game/types/PlayerData.h"

extern unsigned char card_rw_state_machine_short(void);
extern unsigned char g_receiptSkipHeader;
extern unsigned char g_cardRegisterWaitRw;

/* 0x80092460: print the registration receipt after a card session.
 * NonMatching: receipt polling uses r30 where the target reuses r31. */
void CardRegister_Session_Tick(void)
{
    if (!ServiceLatch_CheckTriggered() || g_abortReceiptPending == 1 ||
        g_registerReceiptStep < 0 || g_registerReceiptPending == 0) {
        return;
    }
    if (g_registerReceiptStep == 0) {
        g_cardRegisterWaitRw = 1;
    }
    if (g_cardRegisterWaitRw == 1 && !card_rw_state_machine_short()) {
        return;
    }
    if (g_playerData.cardState != 2) {
        return;
    }
    if (++g_registerReceiptStep == 5) {
        int saved = g_cardUnpackStatus;
        int flag;

        flag = g_receiptSkipHeader != 1;
        Receipt_StartFlow(0, flag, 0);
        g_cardUnpackStatus = saved;
        g_cardRegisterWaitRw = 0;
    } else if (g_registerReceiptStep > 5) {
        if (Receipt_PollState() == 1) {
            if (g_cardPrintErrorCode == 1) {
                g_receiptErrorSource = 1;
            }
            g_registerReceiptStep = 0;
            g_registerReceiptPending = 0;
        }
    }
}
