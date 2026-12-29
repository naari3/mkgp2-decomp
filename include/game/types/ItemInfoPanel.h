#ifndef GAME_TYPES_ITEMINFOPANEL_H
#define GAME_TYPES_ITEMINFOPANEL_H

#include "game/sprite/Sprite.h"

/*
 * ItemInfoPanel (0x160 bytes): the item info panel of the GP "please" flow
 * (clFlowGpPlease's clItemInfoNode): one sprite with a red title label and
 * three white description lines placed at the sprite's text nodes.
 *
 * All its methods are in game/ItemInfoPanel.cpp: ItemInfoPanel::Draw,
 * ItemInfoPanel::SetAlpha / SetPos, SetItem (shows an item; the symbol is
 * ItemInfoPanel::SetItem),
 * ItemInfoPanel::SetLayer / SetLayerAndSprite and the constructor.
 */
extern "C++" {
#include <memory>
}

typedef wchar_t ItemInfoChar;

/* g_itemInfoPanelEntries[kind]: the sprite and the anim nodes of the panel. */
struct ItemInfoEntry {
    int res;
    short v[3];     /* initial anim parameters */
    short name;     /* title text node */
    short text[3];  /* description text nodes */
    char pad12[2];
};

/* Characters of a text line, the closing 0 included. */
enum { ITEMINFO_TEXT_LENGTH = 33 };

/* A text line: the string and its position from the sprite's text node. */
struct ItemInfoLabel {
    const char *text;
    ItemInfoChar buf[ITEMINFO_TEXT_LENGTH];
    char pad46[2];
    float x;
    float y;
};

struct ItemInfoPanel {
    int kind;                     /* 0x000 index into g_itemInfoPanelEntries */
    std::auto_ptr<Sprite> sprite; /* 0x004 */
    int layer;                    /* 0x008 */
    float x;                      /* 0x00C */
    float y;                      /* 0x010 */
    ItemInfoLabel name;           /* 0x014 */
    ItemInfoLabel subs[3];        /* 0x064 */
    short params[3];              /* 0x154 anim parameters now set on the sprite */
    char pad15A[2];
    float alpha;                  /* 0x15C */
    ItemInfoPanel(int kind);
    void Draw();
    void SetAlpha(float v);
    void ResetAlpha();
    void SetPos(float x, float y);
    void SetItem(int item, unsigned char loadText);
    void SetLayer(int v);
    void SetLayerAndSprite(int v);
    void DrawLabel(ItemInfoLabel *part, unsigned char r, unsigned char g, unsigned char b);
};

#endif /* GAME_TYPES_ITEMINFOPANEL_H */
