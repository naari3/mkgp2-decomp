/* The item tables (descriptor, names, descriptions in both languages, the
 * unlock grid) open the unit's .rodata; their short strings and the
 * floats below make its .sdata2 (-rostr). */
#include "game/ItemAliasSprite.h"
extern "C" {
#include "game/types/ItemDescriptor.h"
#include "game/ItemRes_LookupDatPathByKey.h"
#include "game/GameIds.h"
#include "game/types/ResCtrl.h"
#include "src/game/ItemAliasSprite_tables.inc"

/* Item-alias sprite render hook, called by ItemSelectChildSprite::Draw before
 * the sprite layer is drawn. It is empty: the sprite handles are drawn by
 * SpriteHandle_DrawSingleLayer. */
void ItemAliasSprite::Render() {}

#pragma push
#pragma exceptions on
} /* extern "C" */
static inline void DrawPrimarySprite(ItemAliasSprite *self) {
    SpriteLayer_SetResource(self->handles[0], self->resource);
    SpriteHandle_SetPos(self->handles[0], self->x, self->y);
    SpriteHandle_SetScale(self->handles[0], self->scaleX, self->scaleY);
    unsigned int color = self->color;
    SpriteHandle_SetRGB(self->handles[0], color >> 24, (color >> 16) & 255, (color >> 8) & 255);
    SpriteHandle_SetCornerAlpha(self->handles[0], color & 255);
    SpriteHandle_SetActiveFlag(self->handles[0], self->active);
    SpriteHandle_RecomputeCull(self->handles[0]);
}

void ItemAliasSprite::Draw() {
    DrawPrimarySprite(this);
    unsigned int color;
    unsigned char show = 0;
    if (this->alias) {
        int resource;
        float x, y;
        show = 1;
        if (this->style == 0) {
            resource = 0x7C5;
            x = 20.0f * this->scaleX + this->x;
            y = -14.0f * this->scaleY + this->y;
        } else {
            resource = 0xB69;
            x = 19.0f * this->scaleX + this->x;
            y = -13.0f * this->scaleY + this->y;
        }
        SpriteLayer_SetResource(this->handles[1], resource);
        SpriteHandle_SetPos(this->handles[1], x, y);
        SpriteHandle_SetScale(this->handles[1], this->scaleX, this->scaleY);
        color = this->color;
        SpriteHandle_SetRGB(this->handles[1], color >> 24, (color >> 16) & 255, (color >> 8) & 255);
        SpriteHandle_SetCornerAlpha(this->handles[1], color & 255);
    }
    unsigned char on = 0;
    if (this->active && show) {
        on = 1;
    }
    SpriteHandle_SetActiveFlag(this->handles[1], on);
    SpriteHandle_RecomputeCull(this->handles[1]);
}
#pragma pop
extern "C" {

#pragma push
#pragma exceptions on
} /* extern "C" */
static inline int ResolveItem(int item, signed char *alias) {
    if (alias) {
        *alias = 0;
    }
    unsigned int index;
    signed char scratch;
    if (item < 0 || item >= 0x147) {
        index = 0x146;
    } else {
        int source = ItemAlias_DestToSource((unsigned char)item, &scratch);
        if (alias && item != 0) {
            *alias = scratch;
        }
        index = g_itemIdToIndexTable[source];
    }
    return g_itemDescriptors[index].spriteId;
}
void ItemAliasSprite::SetItem(int item) {
    this->item = item;
    if (!((item > 0 && item < 0x115) || (item > 0x115 && item < 0x137))) {
        this->item = 0;
    }
    if (item > 0x115 && item < 0x137) {
        resource = sAliasSpriteIds[item - 0x115];
        alias = 0;
    } else {
        resource = ResolveItem(this->item, &alias);
    }
}
ItemAliasSprite::~ItemAliasSprite() {
    for (int i = 0; i < 2; ++i) {
        SpriteHandle_Destroy(handles[i]);
    }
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
#pragma pop
extern "C" {

#pragma push
#pragma exceptions on
/*
 * Item table accessors @ 0x8023D6D4..0x8023DCEC, one unit: the item class
 * flag byte, the unlock grid, the resource .dat path, the localized texts
 * and names, and the ItemDescriptor fields, all looked up by item id.
 */

/* Bounds-checked: the signed flag byte 1 of the item class (0..0x115), 0
 * otherwise. */

#include "game/ItemAlias.h"

int Item_GetCategory(int idx) {
    if (idx < 0 || 0x115 < idx) {
        return 0;
    }
    return ItemClass_GetCategory(idx);
}

#include "game/types/PlayerData.h"
/* Find a table row by the player-resolved ID. The special ID 0x24 has no row. */
#include "game/PlayerData.h"

int ItemUnlockGrid_FindRow(int id) {
    PlayerData *playerData;
    int row, column;
    if (id == ITEM_STAR) {
        return -1;
    }
    playerData = &g_playerData;
    for (row = 0; row < 13; ++row) {
        for (column = 0; column < 6; ++column) {
            if (id == PlayerData_ResolveUnlockedIdByIndex(playerData, g_itemUnlockGrid[row][column])) {
                return row;
            }
        }
    }
    return -1;
}

/* Raw item-unlock table queries. The 13 rows each contain six item IDs. */

int ItemUnlock_FindColumn(int id) {
    int row, column;
    for (row = 0; row < 13; ++row) {
        for (column = 0; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) {
                return column;
            }
        }
    }
    return 0;
}

int ItemUnlock_Get(int row, int column) { return g_itemUnlockGrid[row][column]; }

unsigned char ItemUnlock_Contains(int id) {
    int row, column;
    for (row = 0; row < 13; ++row) {
        for (column = 1; column < 6; ++column) {
            if (id == g_itemUnlockGrid[row][column]) {
                return 1;
            }
        }
    }
    return id == g_itemUnlockGrid[0][0];
}

#include "game/types/ItemDescriptor.h"
#include "game/BootDispatcher.h"

/* Two entry points to ItemRes_LookupDatPathByKey: the item resource .dat
 * path for a key. */

const char *ItemRes_GetDatPathByKey(int key) { return (char *)ItemRes_LookupDatPathByKey(key); }

char *ItemRes_LookupByKey_Thunk(int key) { return (char *)ItemRes_LookupDatPathByKey(key); }

/* An item's description (three lines), in Japanese while
 * isEnglishVersion() is 0. Unknown ids show row 0x146. */

const char *Item_GetDescription(int id, int variant) {
    int index;
    signed char aliasScratch;

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, &aliasScratch)];
    }
    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isEnglishVersion() == 0) {
        return g_itemDescTextJp[index][variant];
    } else {
        return g_itemDescTextEn[index][variant];
    }
}

/* An item's short description (three lines; the item screens and
 * KartInfoPanel show it), in Japanese while isEnglishVersion() is 0. */

const char *Item_GetShortDescription(int id, int variant) {
    int index;
    signed char aliasScratch;

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, &aliasScratch)];
    }
    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isEnglishVersion() == 0) {
        return g_itemShortDescJp[index][variant];
    } else {
        return g_itemShortDescEn[index][variant];
    }
}

const char *Item_GetLocalizedName(int id) {
    int index;
    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[id];
    }
    if (isEnglishVersion() == 0) {
        return g_itemNameTextJp[index];
    } else {
        return g_itemNameTextEn[index];
    }
}

/*
 * Item descriptor fields, looked up by item id. An id outside 0..0x146 reads
 * the last row (0x146); other ids are first mapped from alias to source item
 * (ItemAlias_DestToSource), then through g_itemIdToIndexTable to a row.
 */

unsigned int Item_GetOverlayIcon(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    signed char aliasScratch;

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].overlayIcon;
}

int Item_GetTier(int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    signed char aliasScratch;

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].tier;
}

int Item_GetResourceId(int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    signed char aliasScratch;

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].resourceId;
}

/*
 * The same lookup for the icon sprite. outAliasByte, when given, receives the
 * alias flag byte that ItemAlias_DestToSource writes (0 for item id 0).
 */

int Item_GetIconSprite(int itemDestId, unsigned char *outAliasByte) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    signed char aliasScratch;

    if (outAliasByte != 0) {
        *outAliasByte = 0;
    }
    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, &aliasScratch);
        if ((outAliasByte != 0) && ((int)itemDestId != 0)) {
            *outAliasByte = aliasScratch;
        }
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].spriteId;
}
#pragma pop
} /* extern "C" */
