/*
 * ItemHitRegistry: registry of items currently colliding/registered against
 * a kart, with per-kind counters.
 *
 * .text 0x800D8840..0x800D8E20 (dtk group auto_03_800D8840_text)
 *
 * Data:
 *   g_itemHitRegistry (.bss 0x300): 64-entry registry, stride 0xc
 *   ItemHitRegistry_AddEntry_rodata_8032DE00 (.rodata):    kind table, stride 0x18, first field = kind id
 *   g_itemHitTotal (.sbss):      total count
 *   ItemHitRegistry_bss_806D14DC/E0/E4 (.sbss): per-kind counters (kinds 0x46/0x82, 0x62, 0x69)
 */

#include "game/types/HitItem.h"

typedef struct ItemHitEntry {
    HitItem *item;       /* 0x0 */
    unsigned char flag;  /* 0x4 */
    int kind;            /* 0x8 */
} ItemHitEntry;

typedef struct ItemKindDef {
    int kind;                /* 0x0 */
    unsigned char pad[0x14]; /* 0x4 */
} ItemKindDef;

extern ItemHitEntry g_itemHitRegistry[64];
extern const ItemKindDef ItemHitRegistry_AddEntry_rodata_8032DE00[24];

extern int g_itemHitTotal;
extern int ItemHitRegistry_bss_806D14DC;
extern int ItemHitRegistry_bss_806D14E0;
extern int ItemHitRegistry_bss_806D14E4;

int ItemHitRegistry_RemoveEntry(HitItem *item, int unused, int *outTotal) {
    int i;
    int j;

    if (outTotal != 0) {
        *outTotal = g_itemHitTotal;
    }

    for (i = 0; i < 64; i++) {
        if (g_itemHitRegistry[i].item == item) {
            if (g_itemHitRegistry[i].flag == 0) {
                return 0;
            }
            for (j = i; j < 63; j++) {
                g_itemHitRegistry[j].item = g_itemHitRegistry[j + 1].item;
                g_itemHitRegistry[j].flag = g_itemHitRegistry[j + 1].flag;
                g_itemHitRegistry[j].kind = g_itemHitRegistry[j + 1].kind;
            }
            g_itemHitRegistry[63].item = 0;
            g_itemHitRegistry[63].flag = 0;
            g_itemHitRegistry[63].kind = -1;
            return 1;
        }
    }
    return 1;
}

int ItemHitRegistry_AddEntry(HitItem *item) {
    int i;
    int found;

    found = -1;
    for (i = 0; i < 24; i++) {
        if (item->kind == ItemHitRegistry_AddEntry_rodata_8032DE00[i].kind) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return 0;
    }

    for (i = 0; i < 64; i++) {
        if (g_itemHitRegistry[i].item == item) {
            return 1;
        }
        if (g_itemHitRegistry[i].item == 0) {
            g_itemHitRegistry[i].item = item;
            g_itemHitRegistry[i].flag = 0;
            g_itemHitRegistry[i].kind = item->kind;
            if (item->kind == 0x46 || item->kind == 0x82) {
                ItemHitRegistry_bss_806D14DC++;
                if (ItemHitRegistry_bss_806D14DC % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == 0x62) {
                ItemHitRegistry_bss_806D14E0++;
                if (ItemHitRegistry_bss_806D14E0 % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == 0x69) {
                ItemHitRegistry_bss_806D14E4++;
                if (ItemHitRegistry_bss_806D14E4 % 5 == 0) {
                    g_itemHitTotal++;
                }
            } else {
                g_itemHitTotal++;
            }
            return 1;
        }
    }
    return 0;
}

void ItemHitRegistry_PruneStale(void) {
    int i;

    for (i = 0; i < 64; i++) {
        HitItem *it = g_itemHitRegistry[i].item;
        unsigned char stale;

        if (it == 0) {
            continue;
        }
        stale = 1;
        if (it->state != 0) {
            if (it->kind == g_itemHitRegistry[i].kind) {
                stale = 0;
            }
        }
        if (g_itemHitTotal > 3 || stale == 1) {
            g_itemHitRegistry[i].flag = 1;
            if (it->kind == 0x46 || it->kind == 0x82) {
                ItemHitRegistry_bss_806D14DC--;
                if (ItemHitRegistry_bss_806D14DC % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == 0x62) {
                ItemHitRegistry_bss_806D14E0--;
                if (ItemHitRegistry_bss_806D14E0 % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == 0x69) {
                ItemHitRegistry_bss_806D14E4--;
                if (ItemHitRegistry_bss_806D14E4 % 5 == 0) {
                    g_itemHitTotal--;
                }
            } else {
                g_itemHitTotal--;
            }
            if (stale == 1) {
                g_itemHitRegistry[i].item = 0;
            }
        }
    }
}

void ItemHitRegistry_Reset(void) {
    int i;

    for (i = 0; i < 64; i++) {
        g_itemHitRegistry[i].item = 0;
        g_itemHitRegistry[i].flag = 0;
        g_itemHitRegistry[i].kind = -1;
    }
    g_itemHitTotal = 0;
    ItemHitRegistry_bss_806D14DC = 0;
    ItemHitRegistry_bss_806D14E0 = 0;
    ItemHitRegistry_bss_806D14E4 = 0;
}
