#ifndef GAME_TYPES_REFILLCHOICE_H
#define GAME_TYPES_REFILLCHOICE_H

#include "game/types/TextManager.h"

#include "game/types/SpriteAnimHandle.h"

/* The refill item chooser of the item select screen (0x54 bytes): its
 * sprite groups and texts, the cursor and the items picked so far.
 * ItemSelectState owns it. */
struct RefillChoice {
    enum Group { CHOICE_INFO, CHOICE_ICON, CHOICE_CURSOR_R, CHOICE_CURSOR_L };
    /* 0x000 */ struct SpriteAnimHandle *groups[4]; /* by Group */
    /* 0x010 */ TextManager *text[4];
    /* 0x020 */ int phase;
    /* 0x024 */ int timer;
    /* 0x028 */ int row;
    /* 0x02C */ int column;
    /* 0x030 */ unsigned char active;
    /* 0x031 */ unsigned char selected;
    /* 0x032 */ unsigned char done;
    /* 0x034 */ int resource;
    /* 0x038 */ int count;
    /* 0x03C */ int slots[3][2];

    RefillChoice();
    ~RefillChoice() {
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
    void WaitChoice();
    unsigned char ChoiceOccupied();
    void InitTexts();
    void Init();
    void SelectChoice(int slot, const int *resources);
    void CompletePending(int slot);
    int AdvanceRow();
};

#endif /* GAME_TYPES_REFILLCHOICE_H */
