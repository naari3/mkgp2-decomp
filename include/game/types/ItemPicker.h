#ifndef GAME_TYPES_ITEMPICKER_H
#define GAME_TYPES_ITEMPICKER_H

#include "game/types/TextManager.h"

#include "game/types/SpriteAnimHandle.h"

/* The picker item chooser of the item select screen (0x54 bytes): its
 * sprite groups and texts, the cursor and the items picked so far.
 * ItemSelectState owns it. */
struct ItemPicker {
    enum Group { CHOICE_INFO, CHOICE_ICON, CHOICE_CURSOR_R, CHOICE_CURSOR_L };
    /* 0x000 */ struct SpriteAnimHandle *groups[4]; /* by Group */
    /* 0x010 */ TextManager *text[4];
    /* 0x020 */ int stillFrames;   /* frames without a move; from INFO_DELAY on the info shows */
    /* 0x024 */ int pickedFrames;  /* frames since the last pick, while `picked` */
    /* 0x028 */ int row;
    /* 0x02C */ int column;
    /* 0x030 */ unsigned char active;
    /* 0x031 */ unsigned char picked; /* just picked: goes on to the next item after 15 frames */
    /* 0x032 */ unsigned char owned;  /* the player has the item under the cursor */
    /* 0x034 */ int shownTile;     /* the icon the cursor shows now (RES_ITEM_TILE_*) */
    /* 0x038 */ int count;         /* items picked so far */
    /* 0x03C */ int picks[3][2];   /* their column and row; -1 while free */

    ItemPicker();
    ~ItemPicker() {
        for (int i = 0; i < 4; i++) if (groups[i]) {delete groups[i]; groups[i] = 0;}
        for (int i = 0; i < 4; i++) if (text[i]) {delete text[i]; text[i] = 0;}
    }
    void Update();
    void FadeInfo();
    void MoveInfo();
    void NextItem(int &horizontal);
    void MoveCursor(int step);
    void Draw();
    int GetColumn() const { return column; }
    void SeekOwned();
    unsigned char IsPicked();
    void InitTexts();
    void Init();
    void Pick(int slot, const int *resources);
    void PickNextOwned(int slot);
    int AdvanceRow();
};

#endif /* GAME_TYPES_ITEMPICKER_H */
