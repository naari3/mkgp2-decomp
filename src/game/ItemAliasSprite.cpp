/* The item tables (descriptor, names, descriptions in both languages, the
 * unlock grid) open the unit's .rodata; their short strings and the
 * floats below make its .sdata2 (-rostr). */
#include "game/ItemAliasSprite.h"
#include "game/ItemRes_LookupDatPathByKey.h"
#include "game/GameIds.h"
#include "game/types/ResCtrl.h"
#include "game/ItemAlias.h"
#include "game/types/PlayerData.h"
#include "game/PlayerData.h"
#include "game/BootDispatcher.h"
extern "C" {
#include "src/game/ItemAliasSprite_tables.inc"
} /* extern "C" */

/* The ids the lookups below take, and the descriptor (the last) that the
 * ids outside them get. */
enum { ITEM_LOOKUP_COUNT = 0x147, ITEM_DESC_UNKNOWN = 0x146 };

/*
 * The same lookup for the icon sprite. outAliasByte, when given, receives the
 * alias flag byte that ItemAlias_DestToSource writes (0 for item id 0).
 */
extern "C" int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte) {
    unsigned int descriptorIndex;
    signed char aliasScratch;

    if (outAliasByte != 0) {
        *outAliasByte = 0;
    }
    if ((itemDestId < 0) || (itemDestId >= ITEM_LOOKUP_COUNT)) {
        descriptorIndex = ITEM_DESC_UNKNOWN;
    } else {
        int aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        if ((outAliasByte != 0) && (itemDestId != 0)) {
            *outAliasByte = aliasScratch;
        }
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].spriteId;
}

/* The same lookup for the item's resource. */
extern "C" int Item_GetResourceId(int itemDestId) {
    unsigned int descriptorIndex;
    signed char aliasScratch;

    if ((itemDestId < 0) || (itemDestId >= ITEM_LOOKUP_COUNT)) {
        descriptorIndex = ITEM_DESC_UNKNOWN;
    } else {
        int aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].resourceId;
}

/* The same lookup for the item's tier. */
extern "C" int Item_GetTier(int itemDestId) {
    unsigned int descriptorIndex;
    signed char aliasScratch;

    if ((itemDestId < 0) || (itemDestId >= ITEM_LOOKUP_COUNT)) {
        descriptorIndex = ITEM_DESC_UNKNOWN;
    } else {
        int aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].tier;
}

/*
 * Item descriptor fields, looked up by item id. An id outside 0..0x146 reads
 * the last row (0x146); other ids are first mapped from alias to source item
 * (ItemAlias_DestToSource), then through g_itemIdToIndexTable to a row.
 */
extern "C" unsigned int Item_GetOverlayIcon(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    signed char aliasScratch;

    if (((int)itemDestId < 0) || ((int)itemDestId >= ITEM_LOOKUP_COUNT)) {
        descriptorIndex = ITEM_DESC_UNKNOWN;
    } else {
        int aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].overlayIcon;
}

/* The item's name in the board's language (no alias mapping here). */
extern "C" const char *Item_GetLocalizedName(int id) {
    int index;
    if (id < 0 || id >= ITEM_LOOKUP_COUNT) {
        index = ITEM_DESC_UNKNOWN;
    } else {
        index = g_itemIdToIndexTable[id];
    }
    if (isEnglishVersion() == 0) {
        return g_itemNameTextJp[index];
    } else {
        return g_itemNameTextEn[index];
    }
}

/* The row of an item in the description tables; unknown ids have the last. */
static inline int ItemDesc_Row(int id) {
    signed char aliasScratch;

    if (id < 0 || id >= ITEM_LOOKUP_COUNT) {
        return ITEM_DESC_UNKNOWN;
    }
    return g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, &aliasScratch)];
}

/* An item's short description (three lines; the item screens and
 * ItemInfoPanel show it), in Japanese while isEnglishVersion() is 0. */
extern "C" const char *Item_GetShortDescription(int id, int variant) {
    int index = ItemDesc_Row(id);

    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isEnglishVersion() == 0) {
        return g_itemShortDescJp[index][variant];
    } else {
        return g_itemShortDescEn[index][variant];
    }
}

/* An item's description (three lines), in Japanese while
 * isEnglishVersion() is 0. Unknown ids show row 0x146. */
extern "C" const char *Item_GetDescription(int id, int variant) {
    int index = ItemDesc_Row(id);

    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isEnglishVersion() == 0) {
        return g_itemDescTextJp[index][variant];
    } else {
        return g_itemDescTextEn[index][variant];
    }
}

/* Two entry points to ItemRes_LookupDatPathByKey: the item resource .dat
 * path for a key. The C one is what the item models (clCSModel) are loaded
 * from. */
extern "C" char *ItemRes_GetModelPathByKey(int key) { return (char *)ItemRes_LookupDatPathByKey(key); }

const char *ItemRes_GetDatPathByKey(int key) { return ItemRes_LookupDatPathByKey(key); }

/* Raw item-unlock table queries. The 13 rows each contain six item IDs. */
unsigned char ItemUnlock_Contains(int id) {
    for (int row = 0; row < 13; ++row) {
        for (int column = 1; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) {
                return 1;
            }
        }
    }
    return id == g_itemUnlockGrid[0][0];
}

extern "C" int ItemUnlock_Get(int row, int column) { return g_itemUnlockGrid[row][column]; }

/* The column of item id in the unlock grid (13 rows of 6), 0 if absent. */
int ItemUnlock_FindColumn(int id) {
    for (int row = 0; row < 13; ++row) {
        for (int column = 0; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) {
                return column;
            }
        }
    }
    return 0;
}

/* Find a table row by the player-resolved ID. The special ID 0x24 has no row. */
int ItemUnlockGrid_FindRow(int id) {
    if (id == ITEM_STAR) {
        return -1;
    }
    PlayerData *playerData = &g_playerData;
    for (int row = 0; row < 13; ++row) {
        for (int column = 0; column < 6; ++column) {
            if (id == PlayerData_ResolveUnlockedIdByIndex(playerData, g_itemUnlockGrid[row][column])) {
                return row;
            }
        }
    }
    return -1;
}

/* Bounds-checked: the signed flag byte 1 of the item class (0..0x115), 0
 * otherwise. */
int Item_GetCategory(int idx) {
    if (idx < 0 || ITEM_COUNT < idx) {
        return 0;
    }
    return ItemClass_GetCategory(idx);
}

/* The icon sprite of item, through its alias source; alias gets the alias
 * flag (0 for item 0). Ids outside 0-0x146 give the last descriptor's icon. */
static int ResolveItem(int item, signed char *alias) {
    if (alias) {
        *alias = 0;
    }
    unsigned int index;
    signed char scratch;
    if (item < 0 || item >= ITEM_LOOKUP_COUNT) {
        index = ITEM_DESC_UNKNOWN;
    } else {
        int source = ItemAlias_DestToSource((unsigned char)item, &scratch);
        if (alias && item != 0) {
            *alias = scratch;
        }
        index = g_itemIdToIndexTable[source];
    }
    return g_itemDescriptors[index].spriteId;
}

ItemAliasSprite::ItemAliasSprite(int style_, int layer_) {
    style = style_;
    layer = layer_;
    x = 0.0f;
    y = 0.0f;
    scaleX = 1.0f;
    scaleY = 1.0f;
    color = 0xFFFFFFFF;
    active = 1;
    item = 0;
    resource = ResolveItem(0, &alias);
    ResCtrl rc;
    rc.Clear();
    rc.resId = RES_ITEM_TILE_UNKNOWN;
    for (int i = 0; i < 2; ++i) {
        handles[i] = rc.CreateHandle(layer);
        SpriteHandle_SetActiveFlag(handles[i], 0);
    }
}

ItemAliasSprite::~ItemAliasSprite() {
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_Destroy(handles[i]);
    }
}

/* Sets the item shown: ids past ITEM_COUNT up to 0x136 use their own
 * sprites, other ids out of range show item 0. */
void ItemAliasSprite::SetItem(int item) {
    this->item = item;
    if (!((item > 0 && item < ITEM_COUNT) || (item > ITEM_COUNT && item < 0x137))) {
        this->item = 0;
    }
    if (item > ITEM_COUNT && item < 0x137) {
        resource = sAliasSpriteIds[item - ITEM_COUNT];
        alias = 0;
    } else {
        resource = ResolveItem(this->item, &alias);
    }
}

inline void ItemAliasSprite::DrawPrimary() {
    SpriteLayer_SetResource(handles[0], resource);
    SpriteHandle_SetPos(handles[0], x, y);
    SpriteHandle_SetScale(handles[0], scaleX, scaleY);
    unsigned int color = this->color;
    SpriteHandle_SetRGB(handles[0], color >> 24, (color >> 16) & 255, (color >> 8) & 255);
    SpriteHandle_SetCornerAlpha(handles[0], color & 255);
    SpriteHandle_SetActiveFlag(handles[0], active);
    SpriteHandle_RecomputeCull(handles[0]);
}

/* The item icon, and while alias is set a small mark at its top right: the "+" in style 0, picture 0xB69 (the first
 * of the yellow coin digits) in style 1. */
void ItemAliasSprite::Draw() {
    DrawPrimary();
    unsigned int color;
    unsigned char show = 0;
    if (alias) {
        int resource;
        float x, y;
        show = 1;
        if (style == 0) {
            resource = RES_CARD_PLUS;
            x = 20.0f * scaleX + this->x;
            y = -14.0f * scaleY + this->y;
        } else {
            resource = RES_CP_COIN_DIGIT_0;
            x = 19.0f * scaleX + this->x;
            y = -13.0f * scaleY + this->y;
        }
        SpriteLayer_SetResource(handles[1], resource);
        SpriteHandle_SetPos(handles[1], x, y);
        SpriteHandle_SetScale(handles[1], scaleX, scaleY);
        color = this->color;
        SpriteHandle_SetRGB(handles[1], color >> 24, (color >> 16) & 255, (color >> 8) & 255);
        SpriteHandle_SetCornerAlpha(handles[1], color & 255);
    }
    unsigned char on = 0;
    if (active && show) {
        on = 1;
    }
    SpriteHandle_SetActiveFlag(handles[1], on);
    SpriteHandle_RecomputeCull(handles[1]);
}

/* Item-alias sprite render hook, called by ItemSelectChildSprite::Draw before
 * the sprite layer is drawn. It is empty: the sprite handles are drawn by
 * SpriteHandle_DrawSingleLayer. */
void ItemAliasSprite::Render() {}
