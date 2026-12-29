/* clMenu: the debug sequence menu ("SeqMenu"), the flow dispatcher's
 * fallback runner. It lists the flow table's visible rows; buttons 0x40 and
 * 0x80 / 0x800 move the cursor, 0x401 picks the row, whose index Update
 * returns. -inline deferred: definitions in reverse target order. */
#include "game/InputButtons.h"
#include "game/types/clMenu.h"

#include "game/types/operator_new.h"

#include "game/types/clInputInterface.h"

#include "game/Profiler.h"
#include "game/InputMgr.h"
#include "game/clJobRunner.h"

/* Counts the rows (up to the one without a create function) and puts the
 * cursor on the first visible row. */
clMenu::clMenu(MenuEntry *menuEntries) {
    this->entries = menuEntries;
    this->blink = 0;
    this->count = 0;
    while (this->entries[this->count].create != 0) {
        this->count++;
    }
    this->cursor = 0;
    for (;;) {
        if (this->entries[this->cursor].hidden == 0) {
            break;
        }
        this->cursor++;
        this->cursor %= this->count;
        this->blink = 0;
    }
}

clMenu::~clMenu() {}

/* Blinks the cursor and moves it over the visible rows (wrapping); returns
 * the cursor row when one is picked, else -2. */
int clMenu::Update() {
    unsigned char decide;

    int dir = 0;
    decide = 0;
    blink++;
    blink &= 0x1F;
    clInputInterface *p = GetInputManager()->GetPlayer(0);
    if (p->IsPressed(INPUT_UP) == 1) {
        dir = -1;
    } else if (p->IsPressed(INPUT_DOWN) == 1 || p->IsPressed(INPUT_SERVICE) == 1) {
        dir = 1;
    } else if (p->IsPressed(INPUT_DECIDE | INPUT_CANCEL) == 1) {
        decide = 1;
    }

    if (decide == 1) {
        blink = 0;
        return cursor;
    }
    if (dir != 0) {
        do {
            cursor += dir;
            if (cursor < 0) {
                cursor = count - 1;
            } else if (cursor >= count) {
                cursor = 0;
            }
            blink = 0;
        } while (entries[cursor].hidden != 0);
    }
    return FLOWJUMP_STAY;
}

/* "SeqMenu" and the visible rows, with a blinking "=>" at the cursor. */
void clMenu::Draw() {
    DeadCounter_SetIfPositive(0x10);
    OverlayText(2, 1, 0, "SeqMenu");
    short row = 6;
    for (int i = 0; i < count; i++) {
        if (entries[i].hidden == 0) {
            OverlayText(2, 3, row, entries[i].name);
            if (blink < 0x18 && cursor == i) {
                OverlayText(2, 1, row, "=>");
            }
            row++;
        }
    }
    DeadCounter_SetIfPositive(0x10);
}
