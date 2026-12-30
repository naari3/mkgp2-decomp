/*
 * ItemInfoPanel (types/ItemInfoPanel.h): the item info panel of the GP
 * "please" flow.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/SpriteAnimIds.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/ItemInfoPanel.h"
#include "game/ItemTables.h"
#include "game/ColorPack.h"
#include "game/TextRenderer_Draw.h"
#include "game/FlowScene.h"

extern const ItemInfoEntry g_itemInfoPanelEntries[];

/* The panel kinds (one); the unit's .rodata is this table alone. Defined
 * above its first use, or it would go to .data. */
const ItemInfoEntry g_itemInfoPanelEntries[] = {
    { SPR_TAB_ITEMINFO_CARD, { RES_ITEMINFO_PANEL_GREEN, RES_ITEM_OVERLAY_0, RES_ITEM_TILE_MIDORI_KOURA }, RES_BLANK, { RES_SYSFONT_DIGIT_0, RES_SYSFONT_DIGIT_0 + 2, RES_SYSFONT_DIGIT_0 + 4 } },
};

/* MSL <wchar.h>, which game units do not see. */
extern "C" {
wchar_t *wmemset(wchar_t *, wchar_t, unsigned long);
}

static unsigned char HasText(short v);

/* An item description panel of layout k: takes the positions of the name
 * and three text lines from the layout's anchor keys at the end of its
 * animation, then blanks those keys (the text is drawn separately). */
ItemInfoPanel::ItemInfoPanel(int k) : kind(k), sprite(new Sprite(g_itemInfoPanelEntries[k].res)) {
    SpriteAnimSample pos;

    params[0] = g_itemInfoPanelEntries[kind].v[0];
    params[1] = g_itemInfoPanelEntries[kind].v[1];
    params[2] = g_itemInfoPanelEntries[kind].v[2];
    layer = 7;
    sprite->SetLayer(layer);
    x = 0.0f;
    y = 0.0f;
    sprite->SetPos(x, y);
    ResetAlpha();
    int t = sprite->GetTime();
    Sprite *spr = sprite.get();
    spr->SetAnimTime(spr->GetLength());
    wmemset(name.buf, 0, ITEMINFO_TEXT_LENGTH);
    if (HasText(g_itemInfoPanelEntries[kind].name) == 1) {
        if (sprite->Sample(g_itemInfoPanelEntries[kind].name, &pos) == 1) {
            name.x = pos.x;
            name.y = pos.y;
        }
    }
    for (int i = 0; i < 3; i++) {
        wmemset(subs[i].buf, 0, ITEMINFO_TEXT_LENGTH);
        if (HasText(g_itemInfoPanelEntries[kind].text[i]) == 1) {
            if (sprite->Sample(g_itemInfoPanelEntries[kind].text[i], &pos) == 1) {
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

/* A member expanded into the constructor (the linker drops its copy): its
 * 1.0f is pooled here, ahead of the constructor's 0.0f. */
void ItemInfoPanel::ResetAlpha() {
    sprite->SetAlpha(1.0f);
    alpha = 1.0f;
}

static unsigned char HasText(short v) { return v >= 0; }

void ItemInfoPanel::SetLayerAndSprite(int v) {
    layer = v;
    sprite->layer = layer;
}

void ItemInfoPanel::SetLayer(int v) { layer = v; }

/* Shows item's tier picture (RES_ITEMINFO_PANEL_RED + tier), overlay icon
 * (RES_ITEM_OVERLAY_0 + n) and icon, swapping each anim key for the new
 * picture; with loadText also its name and three short description lines. */
void ItemInfoPanel::SetItem(int item, unsigned char loadText) {

    short tier = Item_GetTier(item);
    if (tier >= 0) {
        int frame = tier + RES_ITEMINFO_PANEL_RED;
        sprite->SetAnimParam(params[0], frame);
        params[0] = frame;
    }
    tier = Item_GetOverlayIcon(item);
    if (tier >= 0) {
        int frame = tier + RES_ITEM_OVERLAY_0;
        sprite->SetAnimParam(params[1], frame);
        params[1] = frame;
    }
    if (Item_GetIconSprite(item) >= 0) {
        int frame = (short)Item_GetIconSprite(item);
        sprite->SetAnimParam(params[2], frame);
        params[2] = frame;
    }
    if (loadText) {
        name.text = Item_GetLocalizedName(item);
        for (int i = 0; i < 3; i++) {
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

/* One text line at its place in the panel, in the colour given and the
 * panel's alpha. */
inline void ItemInfoPanel::DrawLabel(ItemInfoLabel *part, unsigned char r, unsigned char g,
                             unsigned char b) {
    float y = this->y + part->y;
    float x = this->x + part->x;
    const char *label = part->text;
    TextManager t;
    t.SetTexture(label);
    t.SetPos(x, y);
    unsigned char bits = (int)(255.0f * alpha);
    t.advance = -1.0f;
    t.color = Color_PackRGBA(r, g, b, bits);
    TextRenderer::GetInstance()->Draw(&t, layer);
}

/* The panel, the item's name in red and its up to three lines in white. */
void ItemInfoPanel::Draw() {
    sprite->Draw();
    if (HasText(g_itemInfoPanelEntries[kind].name) == 1) {
        DrawLabel(&name, 0xE0, 0x20, 0x20); /* red */
    }
    for (int i = 0; i < 3; ++i) {
        if (HasText(g_itemInfoPanelEntries[kind].text[i]) == 1) {
            DrawLabel(&subs[i], 0xFF, 0xFF, 0xFF); /* white */
        }
    }
}
