#ifndef GAME_TYPES_KEYBOARD_H
#define GAME_TYPES_KEYBOARD_H

#include "game/types/KeyGroup.h"

/* The name entry keyboard. The members that read its key tables are in
 * game/flowcard/name_entry.hpp, for the two units that carry the tables
 * (clFlowCard.cpp and clCSSceneAccoladeTA.cpp). The weak
 * std::vector<KeyGroup> destructor is generated from <vector>. */
#include <vector>

struct KeyBoard {
    /* The two fixed groups of the button row, and what PeekAction /
     * TakeAction return for them; the other groups switch the keyboard
     * page and return the new page (0-3). */
    enum Group { GROUP_BACK = 3, GROUP_END = 4 };
    enum Action { ACTION_NONE = -1, ACTION_BACK = 4, ACTION_END = 5 };
    unsigned char kana; /* 1 in the Japanese build: pages 0 and 1 (kana) are offered; with 0 only pages 2-3 and the buttons */
    std::vector<KeyGroup> groups;
    int group;
    int page;
    unsigned char shift;
    int lastCol;
    int saveCol;
    int saveRow;
    bool Navigate();
    void SelectGroupOf(int col) {
        for (int i = 0; i < groups.size(); i++) {
            if (groups[i].HasCol(col) == 1) {
                group = i;
                return;
            }
        }
    }
    inline int PeekAction();
    inline int TakeAction();
    inline void RestoreLayout();
    KeyBoard(int kanaMode) : kana(kanaMode), groups(5) {
        group = -1;
        page = (unsigned char)kanaMode == 1 ? 0 : 2;
        shift = 0;
        lastCol = -1;
        RestoreLayout();
    }
};

#endif /* GAME_TYPES_KEYBOARD_H */
