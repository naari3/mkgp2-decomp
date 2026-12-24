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
            return -1;
        }
        if (group == 3) {
            return 4;
        }
        if (group == 4) {
            return 5;
        }
        return g_keyboardPageTargets[page][group];
    }
    int TakeAction() {
        if (shift == 0) {
            return -1;
        }
        shift = 0;
        if (group == 3) {
            return 4;
        }
        if (group == 4) {
            return 5;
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
