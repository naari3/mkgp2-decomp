#ifndef GAME_TYPES_KEYBOARD_H
#define GAME_TYPES_KEYBOARD_H

/* The name entry keyboard (clFlowCard.cpp has its members and tables;
 * clCSSceneAccoladeTA.cpp sees it inside NameEntry). clFlowCard defines
 * KEYBOARD_DTOR_EXTERN: it emits the two destructors out of line. */
#include <vector>
#include "game/types/KeyGroup.h"

extern "C" const int g_keyboardPageTargets[4][3];
extern "C" const KeyGroup g_keyboardDefaultGroups[5];

/* fakematch (hand): the named owner keeps its out-of-line destructor beside
 * the keyboard destructor. The original vector has one storage base at this
 * point; using the concrete MSL storage retains that depth under MWCC.
 * natural: std::vector<KeyGroup>. */
#ifdef __MWERKS__
typedef std::__vector_imp<KeyGroup, std::allocator<KeyGroup>, false> KeyboardGroupStorage;
#else
typedef std::vector<KeyGroup> KeyboardGroupStorage;
#endif
#ifdef __MWERKS__
namespace std { template <> void __vector_deleter<KeyGroup, allocator<KeyGroup> >::clear(); }
#endif
class KeyboardGroups : private KeyboardGroupStorage {
public:
    KeyboardGroups() : KeyboardGroupStorage(5) {}
#ifdef KEYBOARD_DTOR_EXTERN
    ~KeyboardGroups();
#else
    ~KeyboardGroups() {}
#endif
    void RestoreLayout() {
        for (int i = 0; i < size(); i++) {
            at(i) = g_keyboardDefaultGroups[i];
        }
    }
    using KeyboardGroupStorage::at;
    using KeyboardGroupStorage::operator[];
    using KeyboardGroupStorage::size;
};

struct KeyBoard {
    unsigned char ascii;
    KeyboardGroups groups;
    int group;
    int page;
    unsigned char shift;
    int lastCol;
    int saveCol;
    int saveRow;
#ifdef KEYBOARD_DTOR_EXTERN
    ~KeyBoard();
#else
    ~KeyBoard() {}
#endif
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
    KeyBoard(int a) : ascii(a) {
        group = -1;
        page = (unsigned char)a == 1 ? 0 : 2;
        shift = 0;
        lastCol = -1;
        groups.RestoreLayout();
    }
};

#endif /* GAME_TYPES_KEYBOARD_H */
