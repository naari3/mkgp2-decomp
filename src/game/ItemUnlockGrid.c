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
