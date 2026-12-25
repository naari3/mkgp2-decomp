#ifndef GAME_TYPES_KEYBOARD_H
#define GAME_TYPES_KEYBOARD_H

/* The name entry keyboard (clFlowCard.cpp has its members and tables;
 * clCSSceneAccoladeTA.cpp sees it inside NameEntry). The weak
 * std::vector<KeyGroup> destructor keeps its old symbol name
 * __dt__14KeyboardGroupsFv (tools/extab_user_renames.json). */
#include <vector>
#include "game/types/KeyGroup.h"

extern "C" const int g_keyboardPageTargets[4][3];
extern "C" const KeyGroup g_keyboardDefaultGroups[5];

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
    int PeekAction() {
        if (shift == 0) {
            return ACTION_NONE;
        }
        if (group == GROUP_BACK) {
            return ACTION_BACK;
        }
        if (group == GROUP_END) {
            return ACTION_END;
        }
        return g_keyboardPageTargets[page][group];
    }
    int TakeAction() {
        if (shift == 0) {
            return ACTION_NONE;
        }
        shift = 0;
        if (group == GROUP_BACK) {
            return ACTION_BACK;
        }
        if (group == GROUP_END) {
            return ACTION_END;
        }
        return page = g_keyboardPageTargets[page][group];
    }
    void RestoreLayout() {
        for (int i = 0; i < groups.size(); i++) {
            groups.at(i) = g_keyboardDefaultGroups[i];
        }
    }
    KeyBoard(int a) : ascii(a), groups(5) {
        group = -1;
        page = (unsigned char)a == 1 ? 0 : 2;
        shift = 0;
        lastCol = -1;
        RestoreLayout();
    }
};

#endif /* GAME_TYPES_KEYBOARD_H */
