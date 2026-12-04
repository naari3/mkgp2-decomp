/* ---- ItemUnlockGridResolve.c ---- */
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

/* ---- ItemUnlockGrid.c ---- */
#pragma push
#pragma exceptions off
#pragma use_lmw_stmw off
/* Raw item-unlock table queries. The 13 rows each contain six item IDs. */
extern const int g_itemUnlockGrid[13][6];

int ItemUnlock_FindColumn(int id)
{
    int row, column;
    for (row = 0; row < 13; ++row) {
        for (column = 0; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) return column;
        }
    }
    return 0;
}

int ItemUnlock_Get(int row, int column)
{
    return g_itemUnlockGrid[row][column];
}

unsigned char ItemUnlock_Contains(int id)
{
    int row, column;
    for (row = 0; row < 13; ++row) {
        for (column = 1; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) return 1;
        }
    }
    return id == g_itemUnlockGrid[0][0];
}
#pragma pop
