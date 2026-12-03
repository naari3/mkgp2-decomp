#include "game/ContinueScene_private.h"

void CoinCounter::Draw() {
    const char *base = lbl_803EFEA0;
    char buf[0x80];
    int idx;
    int credits = CreditMgr_GetCreditCount(slot);
    FlowPanel_Update(window, GetInput()->held == 1);
    if (done != 1) {
        idx = g_backupData.coin ? 1 : 0;
        if (isJapanese() == 0) {
            sprintf(buf, g_continueCreditFormats[idx], credits);
            FlowPanel_SetText(window, buf, 1);
            FlowPanel_SetText(window, base + 0x984, 2);
        } else {
            sprintf(buf, base + 0x998, credits);
            FlowPanel_SetText(window, base + 0x768, 1);
            FlowPanel_SetText(window, buf, 2);
        }
        if (credits <= 0 || window->state == 0) {
            FlowPanel_Close(window);
            done = 1;
        }
    }
}
