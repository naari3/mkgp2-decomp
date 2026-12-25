/* Searching ItemStateBlock's item tables, and CarObject_GetWallPoint.
 * Included by car.cpp. */
int ItemTable_FindBossGrabItem(ItemCatEntry16 *tbl, int count, int itemId) { /* 0x80051CB8 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindTornadoItem(ItemCatEntry12 *tbl, int count, int itemId) { /* 0x80051CF0 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindExplosionItem(ItemCatEntry12 *tbl, int count, int itemId) { /* 0x80051D28 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindTrapItem(ItemCatEntry24 *tbl, int count, int itemId) { /* 0x80051D60 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

int ItemTable_FindProjectileItem(ItemCatEntry20 *tbl, int count, int itemId) { /* 0x80051D98 size:0x38 */
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

Vec3 CarObject_GetWallPoint(KartMovement *car) { /* 0x80051DD0 size:0x1C */
    return car->wallPoint;
}
