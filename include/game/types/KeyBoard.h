#ifndef GAME_TYPES_KEYBOARD_H
#define GAME_TYPES_KEYBOARD_H

/* The name entry keyboard. The members that read its key tables are in
 * game/flowcard/name_entry.hpp, for the two units that carry the tables
 * (clFlowCard.cpp and clCSSceneAccoladeTA.cpp). The weak
 * std::vector<KeyGroup> destructor keeps its old symbol name
 * __dt__14KeyboardGroupsFv (tools/extab_user_renames.json). */
#include <vector>
#include "game/types/KeyGroup.h"

struct KeyBoard {
    /* The two fixed groups of the button row, and what PeekAction /
     * TakeAction return for them; the other groups switch the keyboard
     * page and return the new page (0-3). */
    enum Group { GROUP_BACK = 3, GROUP_END = 4 };
    enum Action { ACTION_NONE = -1, ACTION_BACK = 4, ACTION_END = 5 };
    unsigned char ascii;
    std::vector<KeyGroup> groups;
    int group;
    int page;
    unsigned char shift;
    int lastCol;
    int saveCol;
    int saveRow;
    ~KeyBoard() {}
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
    KeyBoard(int a) : ascii(a), groups(5) {
        group = -1;
        page = (unsigned char)a == 1 ? 0 : 2;
        shift = 0;
        lastCol = -1;
        RestoreLayout();
    }
};

#endif /* GAME_TYPES_KEYBOARD_H */
