#include "game/PlayerDataProgressPrivate.h"
extern int lbl_806D09C8;
void PlayerData_RecordCupClear(PlayerData *self, int cup, int mode, unsigned char update) {
    int pending = lbl_806D09C8;
    RoundResult *result = RoundResult_GetInstance();
    result->ending = pending;
    lbl_806D09C8 = -1;
    if (update) {
        PlayerData old = *self;
        int normalized = cup;
        int cc = g_ccClass;
        if (cup >= 9 && cup <= 16) normalized = cup - 8;
        if (mode == 0) {
            if (CupRank(&old, cc, normalized) < 5) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < 5) self->cupRank[cc][normalized - 1] = 5;
        } else {
            if (CupRank(&old, cc, normalized) < 10) {
                RoundResult *p = RoundResult_GetInstance(); p->rankImproved = 1;
            }
            if (self->cupRank[cc][normalized - 1] < 10) self->cupRank[cc][normalized - 1] = 10;
        }
    }
}
