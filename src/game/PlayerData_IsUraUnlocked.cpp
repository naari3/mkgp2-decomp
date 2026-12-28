/* PlayerData_IsUraUnlocked (0x801D5C88..0x801D5D68): 1 when every cup of
 * one cc class has cupRank 4 or more, that is, its fourth round (round 3)
 * cleared, which opens the class's reverse (URA) rounds: FlowCardCheck then
 * counts the URA stars and shows RES_CARDINFO_URA_STAR, RoundResult passes
 * it on as the ura flag. */
#include "game/PlayerDataProgressPrivate.h"
#include "game/PlayerData_IsUraUnlocked.h"

bool PlayerData_IsUraUnlocked(const PlayerData *p, int cc) {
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
