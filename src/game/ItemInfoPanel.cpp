/*
 * ItemInfoPanel (types/ItemInfoPanel.h): the item info panel of the GP
 * "please" flow.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/Sprite.h"
#include "game/types/ItemInfoPanel.h"
#include "game/ItemTables.h"
#include "game/ColorPack.h"
#include "game/TextRenderer_Draw.h"
#include "game/FlowScene.h"

extern "C" {
extern const ItemInfoEntry g_itemInfoPanelEntries[];
}

/* The panel kinds (one); the unit's .rodata is this table alone. Defined
 * above its first use, or it would go to .data. */
const ItemInfoEntry g_itemInfoPanelEntries[] = {
    { 0x19F, { 0x17A4, 0x1E1D, RES_ITEM_TILE_MIDORI_KOURA }, RES_BLANK, { RES_SYSFONT_DIGIT_0, RES_SYSFONT_DIGIT_0 + 2, RES_SYSFONT_DIGIT_0 + 4 } },
};

/* MSL <wchar.h>, which game units do not see. */
extern "C" {
wchar_t *wmemset(wchar_t *, wchar_t, unsigned long);
}

static unsigned char HasText(short v);
static void ResetAlpha(ItemInfoPanel *self);

/* An item description panel of layout k: takes the positions of the name
 * and three text lines from the layout's anchor keys at the end of its
 * animation, then blanks those keys (the text is drawn separately). */
ItemInfoPanel::ItemInfoPanel(int k) : kind(k), sprite(new Sprite(g_itemInfoPanelEntries[k].res, 1, 0)) {
    int t;
    int i;
    SpriteAnimSample pos;
    Sprite *spr;

    params[0] = g_itemInfoPanelEntries[kind].v[0];
    params[1] = g_itemInfoPanelEntries[kind].v[1];
    params[2] = g_itemInfoPanelEntries[kind].v[2];
    layer = 7;
    sprite->SetLayer(layer);
    x = 0.0f;
    y = 0.0f;
    sprite->SetPos(x, y);
    ResetAlpha(this);
    t = sprite->GetTime();
    spr = sprite.get();
    spr->SetAnimTime(spr->GetLength());
    wmemset(name.buf, 0, 0x21);
    if (HasText(g_itemInfoPanelEntries[kind].name) == 1) {
        if (sprite->Sample((int)g_itemInfoPanelEntries[kind].name, &pos) == 1) {
            name.x = pos.x;
            name.y = pos.y;
        }
    }
    for (i = 0; i < 3; i++) {
        wmemset(subs[i].buf, 0, 0x21);
        if (HasText(g_itemInfoPanelEntries[kind].text[i]) == 1) {
            if (sprite->Sample((int)g_itemInfoPanelEntries[kind].text[i], &pos) == 1) {
                subs[i].x = pos.x;
                subs[i].y = pos.y;
            }
        }
    }
    sprite->SetAnimParam(g_itemInfoPanelEntries[kind].name, RES_BLANK);
    for (int j = 0; j < 3; j++) {
        sprite->SetAnimParam(g_itemInfoPanelEntries[kind].text[j], RES_BLANK);
    }
    sprite->SetAnimTime(t);
}

/* An ordinary function expanded into the constructor (the linker drops its
 * copy): its 1.0f is pooled here, ahead of the constructor's 0.0f. */
static void ResetAlpha(ItemInfoPanel *self) {
    self->sprite->SetAlpha(1.0f);
    self->alpha = 1.0f;
}

static unsigned char HasText(short v) { return v >= 0; }

void ItemInfoPanel::SetLayerAndSprite(int v) {
    layer = v;
    sprite->layer = layer;
}

void ItemInfoPanel::SetLayer(int v) { layer = v; }

/* Shows item's tier picture (0x17A3 + tier), overlay icon (0x1E1D + n) and
 * icon, swapping each anim key for the new picture; with loadText also its
 * name and three short description lines. */
void ItemInfoPanel::SetItem(int item, unsigned char loadText) {
    short v;
    int a;
    int i;

    v = Item_GetTier(item);
    if (v >= 0) {
        a = v + 0x17A3;
        sprite->SetAnimParam(params[0], a);
        params[0] = a;
    }
    v = Item_GetOverlayIcon(item);
    if (v >= 0) {
        a = v + 0x1E1D;
        sprite->SetAnimParam(params[1], a);
        params[1] = a;
    }
    if (Item_GetIconSprite(item, 0) >= 0) {
        a = (short)Item_GetIconSprite(item, 0);
        sprite->SetAnimParam(params[2], a);
        params[2] = a;
    }
    if (loadText) {
        name.text = Item_GetLocalizedName(item);
        for (i = 0; i < 3; i++) {
            subs[i].text = Item_GetShortDescription(item, i);
        }
    }
}

void ItemInfoPanel::SetPos(float x, float y) {
    this->x = x;
    this->y = y;
    sprite->SetPos(this->x, this->y);
}

void ItemInfoPanel::SetAlpha(float v) {
    sprite->alpha = v;
    alpha = v;
}

inline void ItemInfoPanel::DrawLabel(ItemInfoLabel *part, unsigned char r, unsigned char g,
                             unsigned char b) {
    float y = this->y + part->y;
    float x = this->x + part->x;
    const char *s = part->text;
    TextManager t;
    t.SetTexture(s);
    t.SetPos(x, y);
    unsigned char a = (int)(255.0f * alpha);
    t.advance = -1.0f;
    t.color = Color_PackRGBA(r, g, b, a);
    TextRenderer_Draw(TextRenderer_GetInstance(), &t, layer);
}

void ItemInfoPanel::Draw() {
    sprite->Draw();
    if ((unsigned char)(g_itemInfoPanelEntries[kind].name >= 0) == 1) {
        DrawLabel(&name, 0xE0, 0x20, 0x20); /* red */
    }
    for (int i = 0; i < 3; ++i) {
        if ((unsigned char)(g_itemInfoPanelEntries[kind].text[i] >= 0) == 1) {
            DrawLabel(&subs[i], 0xFF, 0xFF, 0xFF); /* white */
        }
    }
}
