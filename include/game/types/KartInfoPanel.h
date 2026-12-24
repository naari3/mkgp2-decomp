#ifndef GAME_TYPES_KARTINFOPANEL_H
#define GAME_TYPES_KARTINFOPANEL_H

/*
 * KartInfoPanel (0x160 bytes): the item info panel of the GP "please" flow
 * (clFlowGpPlease's clItemInfoNode): one sprite with a red title label and
 * three white description lines placed at the sprite's text nodes.
 *
 * All its methods are in game/KartInfoPanel.cpp: KartInfoPanel::Draw,
 * KartInfoPanel::SetAlpha / SetPos, SetItem (shows an item; the symbol is
 * ItemInfoPanel_SetItem),
 * KartInfoPanel::SetLayer / SetLayerAndSprite and the constructor
 * (KartInfoPanel_Construct).
 *
 * KARTINFOPANEL_SPRITE: the type of the sprite member, an owning pointer
 * class in the C++ units (its destructor inlines or not per unit); a plain
 * Sprite * by default.
 */
#include "game/types/Sprite.h"

#ifdef __cplusplus
typedef wchar_t KartInfoChar;
#else
typedef unsigned short KartInfoChar;
#endif

/* g_kartInfoPanelEntries[kind]: the sprite and the anim nodes of the panel. */
typedef struct KartInfoEntry {
    int res;
    short v[3];     /* initial anim parameters */
    short name;     /* title text node */
    short text[3];  /* description text nodes */
    char pad12[2];
} KartInfoEntry;

/* A text line: the string and its position from the sprite's text node. */
typedef struct KartInfoLabel {
    const char *text;
    KartInfoChar buf[0x21];
    char pad46[2];
    float x;
    float y;
} KartInfoLabel;

#ifndef KARTINFOPANEL_SPRITE
#define KARTINFOPANEL_SPRITE Sprite *
#endif

typedef struct KartInfoPanel {
    int kind;                     /* 0x000 index into g_kartInfoPanelEntries */
    KARTINFOPANEL_SPRITE sprite;  /* 0x004 */
    int layer;                    /* 0x008 */
    float x;                      /* 0x00C */
    float y;                      /* 0x010 */
    KartInfoLabel name;           /* 0x014 */
    KartInfoLabel subs[3];        /* 0x064 */
    short params[3];              /* 0x154 anim parameters now set on the sprite */
    char pad15A[2];
    float alpha;                  /* 0x15C */
#ifdef __cplusplus
    KartInfoPanel(int kind);
#endif
#ifdef __cplusplus
    void Draw();
    void SetAlpha(float v);
    void SetPos(float x, float y);
    void SetItem(int item, unsigned char loadText);
    void SetLayer(int v);
    void SetLayerAndSprite(int v);
#endif
} KartInfoPanel;

#endif /* GAME_TYPES_KARTINFOPANEL_H */
