#include "game/types/PlayerData.h"
/* Find a table row by the player-resolved ID. The special ID 0x24 has no row. */
extern PlayerData g_playerData;
extern int PlayerData_ResolveUnlockedIdByIndex(PlayerData *playerData, int index);
extern const int g_itemUnlockGrid[13][6];

int ItemUnlockGrid_FindRow(int id)
{
    PlayerData *playerData;
    int row, column;
    if (id == 0x24) return -1;
    playerData = &g_playerData;
    for (row = 0; row < 13; ++row) {
        for (column = 0; column < 6; ++column) {
            if (id == PlayerData_ResolveUnlockedIdByIndex(playerData, g_itemUnlockGrid[row][column]))
                return row;
        }
    }
    return -1;
}
