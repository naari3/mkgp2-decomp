#ifndef GAME_TYPES_NAMEENTRY_H
#define GAME_TYPES_NAMEENTRY_H

#include "game/GlyphLookup.h"

/* The name entry screen's types: its keys, the name being typed and the
 * screen itself (game/clFlowCard.cpp has the members, in
 * game/flowcard/name_entry.hpp; clCSSceneAccoladeTA.cpp creates one). */
#include "game/types/KeyBoard.h"
#include "game/singleton/TimerDisp.h"
#include "game/types/OwnedSprite.h"
#include "game/types/clMenuNode.h"
#include "game/types/teSingleton.h"
#include "game/types/clMenuInput.h"
#include "game/Rumble.h"
typedef nsMenuUtil::clMenuNode FadeObj;

/* One key of the name entry keyboard (0x20). */
struct NameKey {
    short x;
    short y;
    unsigned short code;
    int res;
    int lit;
    char pad10[4];
    unsigned char blink;
    unsigned char sel;
    float t;
    float t2;
    void Select() {
        lit = 1;
        blink = 0;
        sel = 1;
        t = 0.0f;
    }
    void Deselect() {
        lit = 0;
        sel = 0;
    }
    NameKey(short px, short py, unsigned short c) : x(px), y(py), code(c), res(0x2B00), lit(0) {
        blink = 1;
        sel = 0;
        t = 0.0f;
        t2 = 0.0f;
        if (code == 9) {
            res = 0x2B00;
        } else if (code == 0x8140) {
            res = 0x1912;
        } else {
            res = Glyph_GetLargeResource(code);
        }
    }
};

static inline unsigned int ReadNameCharacter(const void *buffer, unsigned long i) {
    int offset = (i + 1) * sizeof(unsigned short);
    return *(const unsigned short *)((const char *)buffer + offset);
}

struct NameBuf {
    unsigned short c[8];
    int pos;
    bool Add(unsigned short ch);
    unsigned int Get(unsigned long i) { return ReadNameCharacter(this, i); }
    void Back() {
        if (pos > 0) {
            c[pos + 1] = 0x8162;
            pos--;
        } else if (pos == 0) {
            c[1] = 0x8162;
        }
    }
    NameBuf() {
        pos = 0;
        c[7] = 0;
        for (int i = 0; i < 7; i++) {
            c[i] = 0x8162;
        }
    }
};

struct NameEntry {
    /* Steps: the frame animates in, then the player picks keys (KEYS) or
     * moves to the row of mode / back / end buttons (MENU); COMMITTED is the
     * frame after the name is written to the card data. */
    enum State {
        STATE_OPEN = 0,
        STATE_KEYS = 1,
        STATE_MENU = 3,
        STATE_COMMITTED = 4,
        STATE_DONE = 5
    };
    KeyBoard board;
    NameBuf name;
    unsigned char kana; /* a copy of board.kana */
    OwnedSprite frame;
    NameKey *keys[4][15];
    int state;
    int mode;  /* the key page shown (0-3, a g_kanaMarkTables index) */
    int col;
    int row;
    float timeLeft;
    std::vector<FadeObj *> nodes;
    NameEntry(int withKana);
    void BuildKeys();
    void Draw();
    void DrawKeys();
    void Commit();
    void Update();
    ~NameEntry() {
        for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
            delete *it;
        }
        for (int i = 0; i < 4; i++) {
            for (int j = 0; j < 15; j++) {
                delete keys[i][j];
            }
        }
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(0);
        TimerDisp_Destroy();
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
    }
    bool IsDone() { return state == STATE_DONE ? true : false; }
};

#endif /* GAME_TYPES_NAMEENTRY_H */
