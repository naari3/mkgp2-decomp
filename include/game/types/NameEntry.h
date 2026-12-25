#ifndef GAME_TYPES_NAMEENTRY_H
#define GAME_TYPES_NAMEENTRY_H

/* The name entry screen's types: its keys, the name being typed and the
 * screen itself (game/clFlowCard.cpp has the members, in
 * game/flowcard/name_entry.hpp; clCSSceneAccoladeTA.cpp creates one).
 * Declare before including: OwnedSprite (std::auto_ptr<Sprite>), FadeObj
 * (nsMenuUtil::clMenuNode), lbl_806D9A74 (0.0f), and for the inline
 * destructor SetInput, g_flowCardFader and SetRumbleOutput. */
#include "game/types/KeyBoard.h"

extern "C" int Glyph_GetLargeResource(unsigned short code);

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
        t = lbl_806D9A74;
    }
    void Deselect() {
        lit = 0;
        sel = 0;
    }
    NameKey(short px, short py, unsigned short c) : x(px), y(py), code(c), res(0x2B00), lit(0) {
        blink = 1;
        sel = 0;
        t = lbl_806D9A74;
        t2 = lbl_806D9A74;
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
    unsigned char started;
    OwnedSprite frame;
    NameKey *keys[4][15];
    int state;
    int mode;
    int col;
    int row;
    float timeLeft;
    std::vector<FadeObj *> nodes;
    NameEntry(int ascii);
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
        SetInput(0);
        if (g_flowCardFader != 0) {
            delete g_flowCardFader;
            g_flowCardFader = 0;
        }
        SetRumbleOutput(0, 0);
        SetRumbleOutput(1, 0);
    }
    bool IsDone() { return state == STATE_DONE ? true : false; }
};

#endif /* GAME_TYPES_NAMEENTRY_H */
