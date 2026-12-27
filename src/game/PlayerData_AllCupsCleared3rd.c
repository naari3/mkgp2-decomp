/* PlayerData_AllCupsCleared3rd: 1 when every cup of one cc class has cupRank 4
 * or more, that is, its fourth round (round 3) cleared. */
#include "game/PlayerDataProgressPrivate.h"
#define ALLCUPSCLEARED3RD_INT
#include "game/PlayerData_AllCupsCleared3rd.h"

int PlayerData_AllCupsCleared3rd(PlayerData *p, int cc) {
    int i;
    if (cc < 0 || cc > 2) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        if (p->cupRank[cc][i] < 4) {
            return 0;
        }
    }
    return 1;
}
