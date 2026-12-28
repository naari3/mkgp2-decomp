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
    int dir;
    unsigned char decide;
    clInputInterface *p;

    dir = 0;
    decide = 0;
    this->blink = this->blink + 1;
    this->blink = this->blink & 0x1F;
    p = GetInputManager()->GetPlayer(0);
    if (p->IsPressed(0x40) == 1) {
        dir = -1;
    } else if (p->IsPressed(0x80) == 1 || p->IsPressed(INPUT_SERVICE) == 1) {
        dir = 1;
    } else if (p->IsPressed(0x401) == 1) {
        decide = 1;
    }

    if (decide == 1) {
        this->blink = 0;
        return this->cursor;
    }
    if (dir != 0) {
        do {
            this->cursor = this->cursor + dir;
            if (this->cursor < 0) {
                this->cursor = this->count - 1;
            } else if (this->cursor >= this->count) {
                this->cursor = 0;
            }
            this->blink = 0;
        } while (this->entries[this->cursor].hidden != 0);
    }
    return -2;
}

/* "SeqMenu" and the visible rows, with a blinking "=>" at the cursor. */
void clMenu::Draw() {
    short row;
    int i;

    DeadCounter_SetIfPositive(0x10);
    OverlayText(2, 1, 0, "SeqMenu");
    row = 6;
    for (i = 0; i < this->count; i++) {
        if (this->entries[i].hidden == 0) {
            OverlayText(2, 3, row, this->entries[i].name);
            if (this->blink < 0x18 && this->cursor == i) {
                OverlayText(2, 1, row, "=>");
            }
            row++;
        }
    }
    DeadCounter_SetIfPositive(0x10);
}
