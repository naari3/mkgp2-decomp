/* The item tables (descriptor, names, descriptions in both languages, the
 * unlock grid) open the unit's .rodata; their short strings and the
 * floats below make its .sdata2 (-rostr). */
extern "C" {
#include "game/types/ItemDescriptor.h"
#include "src/game/ItemAliasSprite_tables.inc"

/* Item-alias sprite render hook, called by ItemSelectChildSprite::Draw before
 * the sprite layer is drawn. It is empty: the sprite handles are drawn by
 * SpriteHandle_DrawSingleLayer. */
void ItemAliasSprite_Render(void) {}

#pragma push
#pragma exceptions on
} /* extern "C" */
#include "game/ItemAliasSprite.h"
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

/* fakematch (register allocation): drawing a one-element range makes the
 * receiver survive the primary draw in r31. Natural: DrawPrimarySprite(this).
 * Tried 12-24 (target: this r31, colour r30, show r29): every natural form
 * keeps the instructions and gives this r29, with colour and show in r31 and
 * r30 either way round. Forms: the helper on this before or after a local
 * alias, no alias at all, the primary draw written in the body (colour
 * shared, in its own block, show declared first or last, bool), the whole
 * body or only the alias half in an inline taking the receiver, and the
 * primary draw as a member of another type reached by a cast. The receiver
 * needs to be a value made after the two locals, as the range helper's
 * `last` is.
 * 12-25 (fable thread): 1200 more forms (types and double assignments of
 * colour, show and the final flag, constant pointer and reference
 * receivers): 92 lines, the same three registers.
 * 12-25 (lane 3): one more call level for the colour (a helper taking the
 * handle and the colour, or the sprite), the primary draw nested one level
 * deeper, a `T *const` receiver, bool/int/unsigned char show and three
 * spellings of the final flag (432 forms): 86 lines at best.
 * 12-25 17:30Z (lane 3, colouring trace): the receiver has to be a
 * temporary of an inline that copy propagation cannot fold into `this`
 * (here the loop's `last`). A getter or a helper returning its argument,
 * with or without a local, is folded (92 lines); `p = 0; if (s) p = s;`
 * gives the target's registers but keeps the test (14 lines). */
static inline ItemAliasSprite *DrawPrimarySprites(ItemAliasSprite *sprites, int count) {
    ItemAliasSprite *last = 0;
    while (count-- > 0) {
        last = sprites++;
        DrawPrimarySprite(last);
    }
    return last;
}

void ItemAliasSprite::Draw() {
    ItemAliasSprite *self = DrawPrimarySprites(this, 1);
    unsigned int color;
    unsigned char show = 0;
    if (self->alias) {
        int resource;
        float x, y;
        show = 1;
        if (self->style == 0) {
            resource = 0x7C5;
            x = 20.0f * self->scaleX + self->x;
            y = -14.0f * self->scaleY + self->y;
        } else {
            resource = 0xB69;
            x = 19.0f * self->scaleX + self->x;
            y = -13.0f * self->scaleY + self->y;
        }
        SpriteLayer_SetResource(self->handles[1], resource);
        SpriteHandle_SetPos(self->handles[1], x, y);
        SpriteHandle_SetScale(self->handles[1], self->scaleX, self->scaleY);
        color = self->color;
        SpriteHandle_SetRGB(self->handles[1], color >> 24, (color >> 16) & 255, (color >> 8) & 255);
        SpriteHandle_SetCornerAlpha(self->handles[1], color & 255);
    }
    int on = 0;
    if (self->active && show) {
        on = 1;
    }
    SpriteHandle_SetActiveFlag(self->handles[1], on);
    SpriteHandle_RecomputeCull(self->handles[1]);
}
#pragma pop
extern "C" {

#pragma push
#pragma exceptions on
} /* extern "C" */
#include "game/ItemAliasSprite.h"
static inline int ResolveItem(int item, signed char *alias) {
    if (alias) {
        *alias = 0;
    }
    unsigned int index;
    unsigned char scratch;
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
    ResCtrl_Clear(&rc);
    rc.resId = 0x1422;
    for (int i = 0; i < 2; ++i) {
        handles[i] = SpriteHandle_CreateDefault(&rc, layer);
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

int GetCourseSectionType(int idx) {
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
    if (id == 0x24) {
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
extern const char *ItemRes_LookupDatPathByKey(int key);

const char *ItemRes_GetDatPathByKey(int key) { return ItemRes_LookupDatPathByKey(key); }

const char *ItemRes_LookupByKey_Thunk(int key) { return ItemRes_LookupDatPathByKey(key); }

/* Localized asset rows contain three variant pointers (12-byte stride).
 * Alias lookup writes a byte flag; its returned word selects the index table.
 */

const char *Item_GetLocalizedVariantText(int id, int variant) {
    int index;
    unsigned char aliasScratch[8];

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, aliasScratch)];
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

/* Localized asset rows contain three variant pointers (12-byte stride).
 * Alias lookup writes a byte flag; its returned word selects the index table.
 */

const char *Item_GetLocalizedAsset(int id, int variant) {
    int index;
    unsigned char aliasScratch[8];

    if (id < 0 || id >= 0x147) {
        index = 0x146;
    } else {
        index = g_itemIdToIndexTable[ItemAlias_DestToSource((unsigned char)id, aliasScratch)];
    }
    if (variant < 0 || variant > 2) {
        variant = 0;
    }
    if (isEnglishVersion() == 0) {
        return g_itemAssetTable_EN[index][variant];
    } else {
        return g_itemAssetTable_JP[index][variant];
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
 * Item descriptor field accessors (paired).
 *
 *   Item_GetOverlayIcon @ 0x8023DB24 (size 0x64)
 *   Item_GetTier @ 0x8023DB88 (size 0x64)
 *
 * Both clamp itemDestId to [0..0x146], else fall back to sentinel index
 * 0x146.  In-range ids are routed through ItemAlias_DestToSource (with an
 * 8-byte alias scratch buffer on the stack) and then indexed into
 * g_itemIdToIndexTable[0x804EB6B0] to obtain a slot index into the global
 * ItemDescriptor array at 0x803DC530 (stride 0x10).
 *
 * The two fns differ only by which struct field they fetch
 * (Item_GetOverlayIcon -> overlayIcon, Item_GetTier ->
 * tier).
 */

unsigned int Item_GetOverlayIcon(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].overlayIcon;
}

unsigned int Item_GetTier(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].tier;
}

unsigned int Item_GetResourceId(unsigned int itemDestId) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[8];

    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].resourceId;
}

/*
 * Item descriptor field accessor (spriteId, field_0).
 *
 *   Item_GetIconSprite @ 0x8023DC50 (size 0x9C)
 *
 * Clamps itemDestId to [0..0x146] (sentinel index 0x146 on out-of-range).
 * In-range ids are routed through ItemAlias_DestToSource (with a 16-byte
 * alias scratch buffer on the stack -- larger than the sibling
 * Item_GetOverlayIcon/Item_GetTier's 8-byte buf), then indexed into
 * g_itemIdToIndexTable to obtain a slot index into the global
 * ItemDescriptor array at 0x803DC530 (stride 0x10).
 *
 * Unlike the OverlayIcon/Tier pair this fn also takes an `outAliasByte`
 * out-param: when non-NULL it is pre-cleared to 0, then (only if
 * itemDestId != 0) overwritten with aliasScratch[0] -- the per-alias
 * flag byte set by ItemAlias_DestToSource. The id==0 short-circuit
 * leaves *outAliasByte at the pre-cleared 0.
 *
 * Returns ItemDescriptor[descriptorIdx].spriteId (field_0).
 */

unsigned int Item_GetIconSprite(unsigned int itemDestId, unsigned char *outAliasByte) {
    unsigned int descriptorIndex;
    int aliasedItemId;
    unsigned char aliasScratch[16];

    if (outAliasByte != 0) {
        *outAliasByte = 0;
    }
    if (((int)itemDestId < 0) || ((int)itemDestId >= 0x147)) {
        descriptorIndex = 0x146;
    } else {
        aliasedItemId = ItemAlias_DestToSource(itemDestId & 0xff, aliasScratch);
        if ((outAliasByte != 0) && ((int)itemDestId != 0)) {
            *outAliasByte = aliasScratch[0];
        }
        descriptorIndex = g_itemIdToIndexTable[aliasedItemId];
    }
    return g_itemDescriptors[descriptorIndex].spriteId;
}
#pragma pop
} /* extern "C" */
