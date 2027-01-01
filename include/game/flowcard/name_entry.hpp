#ifndef GAME_FLOWCARD_NAME_ENTRY_HPP
#define GAME_FLOWCARD_NAME_ENTRY_HPP

/* NameEntry: the name entry screen (the original header; NameEntry::Commit's
 * assert names it). clFlowCard.cpp and clCSSceneAccoladeTA.cpp include it: both
 * have its tables, and the linker keeps the first unit's copies of the inline
 * members. Under -sym on they are in a .text group of their own behind
 * clFlowCard's, each generated behind its first user.
 *
 * The includer sets up the sprite and menu node classes first
 * (OwnedSprite, FadeObj; flowcard/menu_input.hpp). */
#include "game/types/math_fns.h"
#include <dolphin/gx/GXEnum.h>
#include "game/BootDispatcher.h"
#include "game/clFlow.h"
#include "game/Rumble.h"
#include "game/UISeHelpers.h"
#include "game/GlyphLookup.h"
#include "game/types/size_t.h"
#include "game/types/sjis_word.h"
#include "game/types/KeyBoard.h"
#include "game/flowcard/name_tables.h"

inline int KeyBoard::PeekAction() {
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

inline int KeyBoard::TakeAction() {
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

inline void KeyBoard::RestoreLayout() {
    for (int i = 0; i < groups.size(); i++) {
        groups.at(i) = g_keyboardDefaultGroups[i];
    }
}


typedef nsMenuUtil::clSpriteNode ResNode;

#include "game/types/NameEntry.h"

static inline int FindCol(const KeyGroup &kg, int dir) {
    if (dir == 0) {
        return -1;
    }
    if (dir < 0) {
        for (int i = 0; i < 4; i++) {
            if (kg.cols[i] != 100) {
                return kg.cols[i];
            }
        }
    } else if (dir > 0) {
        for (int i = 3; i > 0; i--) {
            if (kg.cols[i] != 100) {
                return kg.cols[i];
            }
        }
    }
    return -1;
}

static inline int PickCol(const KeyGroup &kg, const int &col) {
    for (int i = 0; i < 4; i++) {
        if (kg.cols[i] == col) {
            return col;
        }
    }
    return kg.cols[0];
}

static inline int HasKanaKeyboard() {
    return isEnglishVersion() == 0 ? 1 : 0;
}

struct KanaOut {
    unsigned short c;
};

/* The character a key gives after prev (Shift JIS; 0x8162 '｜' marks an empty
 * place). The marks 0x814A '゛' and 0x818B '°' (the keyboard's handakuten)
 * turn prev into its voiced or p-sound kana: 0, the place is replaced. Any
 * other key is written as it is: 1, the cursor moves on. -1 when prev takes
 * no such mark. (The first `type < 0` test gives what the second gives.) */
static inline int ConvertKana(unsigned short prev, unsigned short ch, void *out) {
    int type = -1;
    if (ch == 0x814A) {
        type = 0;
    }
    if (ch == 0x818B) {
        type = 1;
    }
    if (prev == 0x8162 && type < 0) {
        *(unsigned short *)out = ch;
        return 1;
    }
    if (type < 0) {
        *(unsigned short *)out = ch;
        return 1;
    }
    for (int t = 0; t < 4; t++) {
        for (int i = 0; i < 60; i++) {
            if (prev == SJIS_WORD(&g_kanaMarkTables[t].chars[i]) && SJIS_WORD(&g_kanaMarkTables[t].marks[type][i]) != 0x8140) {
                *(unsigned short *)out = SJIS_WORD(&g_kanaMarkTables[t].marks[type][i]);
                return 0;
            }
        }
    }
    return -1;
}

static inline void DrawKeyGroup(KeyBoard &board, int group) {
    int res;
    if (group < 3) {
        res = g_keyboardPageKeySprites[g_keyboardPageTargets[board.page][group]];
    } else {
        res = group + 0x190D;
    }
    int sel = group == board.group ? 1 : 0;
    KeyGroup &kg = board.groups.at(group);
    int n = (bool)sel == true ? 1 : 0;
    {
        ResCtrl rc;
        rc.resId = kg.img[n].res;
        rc.Show(kg.img[n].x, kg.img[n].y, 1.0f);
        rc.DrawOnce(7);
    }
    {
        ResCtrl lc;
        lc.resId = res;
        lc.Show(kg.label.x, kg.label.y, 1.0f);
        lc.DrawOnce(7);
    }
}

static inline void DrawKeyGroups(KeyBoard &board) {
    int g = 0;
    if (board.kana == 0) {
        g = 2;
    }
    for (; (unsigned long)g < (unsigned long)board.groups.size(); g++) {
        DrawKeyGroup(board, g);
    }
}

#include "libc/wchar.h"

extern "C" {
/* The game library copies 16-bit code units on every host. Keep its C symbol
 * separate from the host CRT's wchar_t overload in this C++ file. */
#ifdef __MWERKS__
#define CopyCardWide wcsncpy
#elif defined(_MSC_VER) && !defined(__clang__)
#if defined(_M_IX86)
#pragma comment(linker, "/alternatename:_CopyCardWide=_wcsncpy")
#else
#pragma comment(linker, "/alternatename:CopyCardWide=wcsncpy")
#endif
#else
#define CARD_SYMBOL_TEXT_(x) #x
#define CARD_SYMBOL_TEXT(x) CARD_SYMBOL_TEXT_(x)
/* the same function bound to the host CRT's wcsncpy symbol */
unsigned short *CopyCardWide(unsigned short *dst, const unsigned short *src, size_t n)
    __asm__(CARD_SYMBOL_TEXT(__USER_LABEL_PREFIX__) "wcsncpy");
#undef CARD_SYMBOL_TEXT
#undef CARD_SYMBOL_TEXT_
#endif
}

inline NameEntry::NameEntry(int withKana) : board(withKana), kana(withKana), frame(new Sprite(0x150, 1, 0)), state(STATE_OPEN), mode((unsigned char)withKana == 1 ? 0 : 2),
      col(0), row(0), timeLeft(99.0f) {
    Sprite *f = frame.get();
    f->x = 320.0f;
    f->y = 311.0f;
    FlowGuide_Open(RES_TITLE_ENTER_NAME_GUIDE);
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            keys[i][j] = 0;
        }
    }
    BuildKeys();
    Sprite *s;
    FadeObj *o;
    ResNode *r;
    {
        s = new Sprite(0x3F, 1, 0);
        s->SetLoop(1);
        s->x = 600.0f;
        s->y = 300.0f;
        s->scaleX = 0.9f;
        s->scaleY = 0.9f;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x4A, 1, 0);
        s->SetLoop(1);
        s->x = 147.0f;
        s->y = 450.0f;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x75, 1, 0);
        s->SetLoop(1);
        s->x = 269.0f;
        s->y = 454.0f;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x74, 1, 0);
        s->SetLoop(1);
        s->x = 407.0f;
        s->y = 454.0f;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(o);
    }
    {
        r = new ResNode(195.0f, 452.0f, 0x1875, 7, 30);
        r->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(r);
    }
    {
        r = new ResNode(329.0f, 452.0f, 0x1873, 7, 30);
        r->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(r);
    }
    {
        r = new ResNode(459.0f, 452.0f, 0x1874, 7, 30);
        r->tracks[0].Set(0.0f, 1.0f, 0.1f);
        nodes.push_back(r);
    }
}

inline bool NameBuf::Add(unsigned short ch) {
    bool full = false;
    if (pos < 5) {
        bool next = false;
        KanaOut out;
        int res;
        if (c[pos + 1] != 0x8162) {
            next = true;
            res = ConvertKana(c[pos + 1], ch, &out);
        } else {
            res = ConvertKana(c[pos], ch, &out);
        }
        if (res == 0) {
            if (next == 1) {
                c[pos + 1] = out.c;
                if (++pos >= 5) {
                    pos = 4;
                    full = true;
                }
            } else {
                c[pos] = out.c;
            }
        } else if (res == 1) {
            c[pos + 1] = out.c;
            if (++pos >= 5) {
                pos = 4;
                full = true;
            }
        }
    }
    if (full == 1 && pos >= 4) {
        return false;
    }
    return true;
}

inline bool KeyBoard::Navigate() {
    if (group < 0) {
        return false;
    }
    int dx = GetInput()->dir;
    int btn = GetInput()->command;
    int vert;
    if (dx != 0) {
        vert = 0;
    } else {
        vert = btn == MENUCMD_CANCEL ? 1 : 0;
    }
    if (btn == MENUCMD_DECIDE) {
        SetRumbleMode(0, RUMBLE_FLASH, 1);
    }
    if (btn == MENUCMD_CANCEL) {
        SetRumbleMode(1, RUMBLE_FLASH, 1);
    }
    if (dx != 0 || vert != 0) {
        PlayCursorMoveSE();
    }
    int g = group;
    if (dx != 0) {
        g = group + dx;
        int min = 0;
        if (kana == 0) {
            min = 2;
        }
        if (g < min) {
            saveCol = 14;
            saveRow = 3;
            g = -1;
        } else if ((unsigned long)g > groups.size() - 1) {
            saveCol = 0;
            saveRow = 0;
            g = -1;
        }
        if (g != -1) {
            int col = FindCol(groups.at(g), -dx);
            if (col != -1) {
                lastCol = col;
            }
        }
    } else if (vert != 0) {
        saveCol = PickCol(groups.at(g), lastCol);
        if (vert < 0) {
            saveRow = 3;
        } else {
            saveRow = 0;
        }
        g = -1;
    }
    group = g;
    if (group == -1) {
        return false;
    }
    if (btn == MENUCMD_DECIDE) {
        shift = 1;
        if (group < 3) {
            PlayKeyPressSE();
        }
    } else {
        shift = 0;
    }
    return true;
}

inline void NameEntry::BuildKeys() {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            delete keys[i][j];
        }
    }
    int y = 0xEC;
    int n = 0;
    for (int r = 0; r < 4; r++) {
        short sy = y;
        for (int g = 0; g < 3; g++) {
            short x = 0x3C + g * 0xBB;
            for (int k = 0; k < 5; k++) {
                unsigned int code = SJIS_WORD(&g_kanaMarkTables[mode].chars[n]);
                if (n != 59) {
                    if (code != 0x8140) {
                        keys[r][g * 5 + k] = new NameKey(x, sy, code);
                    } else {
                        keys[r][g * 5 + k] = new NameKey(x, sy, 9);
                    }
                } else {
                    keys[r][g * 5 + k] = new NameKey(x, sy, 0x8140);
                }
                n++;
                x += 0x20;
            }
        }
        y += 0x26;
    }
}

inline void NameEntry::Commit() {
    unsigned short entered[5];
    CopyCardWide(entered, &name.c[1], 5);
    for (int i = 0; i < 5; i++) {
        if (entered[i] == 0x8162) {
            entered[i] = 0;
        }
    }
    unsigned short buf[6];
    buf[0] = entered[0];
    buf[1] = entered[1];
    buf[2] = entered[2];
    buf[3] = entered[3];
    buf[4] = entered[4];
    buf[5] = 0;
    int n;
    for (n = 0; n < 5; n++) {
        if (buf[n] != 0) {
            break;
        }
    }
    if (NameCheck_CardName(buf) == 1) {
        for (int i = 0; i < 6; i++) {
            name.Back();
        }
        UiSE_NameRejected();
        return;
    }
    if (n >= 5) {
        DebugPrintf("NameCheck %s\n", "name_entry.hpp");
        int chr = g_characterId;
        CopyCardWide(buf, isEnglishVersion() == 0 ? g_defaultCharaNamesJa[chr] : g_defaultCharaNamesEn[chr], 5);
        for (int i = 0; i < 5; i++) {
            name.Back();
        }
        for (int i = 0; i < 5; i++) {
            name.Add(buf[i]);
        }
        /* Original slip: buf[5] is the terminator 0, so this stops at once
         * (original_bugs.md). */
        for (int i = 5; i >= 0; i--) {
            if (buf[i] != 0x8140) {
                break;
            }
            buf[i] = 0;
        }
    }
    CopyCardWide((unsigned short *)&g_playerData, buf, 5);
    state = STATE_COMMITTED;
    FlowGuide_Close();
    PlayNameDecideSE();
}

inline void NameEntry::Update() {
    int vert;
    int c;
    int r;
    bool wrap;
    if (state == STATE_OPEN) {
        if ((frame.get())->AdvanceAnim(0.0165f) == 1) {
            return;
        }
        teSingleton<clMenuInput>::GetInstance()->SetEnabled(1);
        state = STATE_KEYS;
        keys[row][col]->Select();
        SetRumbleOutput(0, 1);
        SetRumbleOutput(1, 1);
    } else if (state == STATE_KEYS) {
        int dx = InputDir();
        int btn = InputHeld();
        if (dx != 0) {
            vert = 0;
        } else {
            vert = btn == MENUCMD_CANCEL ? 1 : 0;
        }
        c = col;
        r = row;
        if (btn == MENUCMD_DECIDE) {
            SetRumbleMode(0, RUMBLE_FLASH, 1);
        }
        if (btn == MENUCMD_CANCEL) {
            SetRumbleMode(1, RUMBLE_FLASH, 1);
        }
        if (dx != 0 || vert != 0) {
            PlayCursorMoveSE();
        }
        do {
            c += dx;
            r += vert;
            if (c < 0) {
                c = 14;
                r--;
            } else if (c > 14) {
                c = 0;
                r++;
            }
        } while (r >= 0 && r <= 3 && keys[r][c]->res == 0x2B00);
        if (r < 0 || r > 3) {
            wrap = false;
            if (kana == 0 && c < 5) {
                if (vert == 0) {
                    c = 5;
                } else {
                    wrap = true;
                }
            }
            if (wrap == 1) {
                keys[0][c]->Select();
                r = 0;
            } else {
                state = STATE_MENU;
                board.SelectGroupOf(c);
                board.lastCol = c;
            }
            keys[row][col]->Deselect();
        } else if (dx != 0 || vert != 0) {
            keys[row][col]->Deselect();
            keys[r][c]->Select();
        } else if (btn == MENUCMD_DECIDE) {
            if (!name.Add(keys[r][c]->code)) {
                state = STATE_MENU;
                board.SelectGroupOf(14);
                board.lastCol = 14;
                keys[row][col]->Deselect();
            }
            PlayKeyPressSE();
        }
        col = c;
        row = r;
    } else if (state == STATE_MENU) {
        if (!board.Navigate()) {
            int oc = col;
            int orow = row;
            if (board.group == -1) {
                col = board.saveCol;
                row = board.saveRow;
            }
            keys[row][col]->Select();
            state = STATE_KEYS;
            if (col != oc || row != orow) {
                PlayCursorMoveSE();
            }
        } else {
            switch (board.PeekAction()) {
            case 0:
            case 1:
            case 2:
            case 3:
                mode = board.TakeAction();
                BuildKeys();
                break;
            case KeyBoard::ACTION_BACK:
                name.Back();
                UiSE_Backspace();
                break;
            case KeyBoard::ACTION_END:
                Commit();
                break;
            }
        }
    } else if (state == STATE_COMMITTED) {
        state = STATE_DONE;
    }
    if (state == STATE_KEYS || state == STATE_MENU) {
        if (GetInput()->command == MENUCMD_BRAKE) {
            name.Back();
            UiSE_Backspace();
        }
    }
    timeLeft -= 1.0f / 60.0f;
    if (timeLeft < 0.0f) {
        timeLeft = 0.0f;
    }
    GetFader()->SetTime(timeLeft);
    if (state != STATE_COMMITTED && state != STATE_DONE && timeLeft <= 0.0f) {
        Commit();
    }
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Tick();
    }
}

inline void NameEntry::DrawKeys() {
    NameKey *k;
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 15; j++) {
            k = keys[i][j];
            if (k->res == 0x2B00) {
                continue;
            }
            if (k->blink != 1) {
                k->t += 0.05f;
                if (k->t > 1.0f) {
                    k->t -= 1.0f;
                    if (k->sel == 0) {
                        k->blink = 1;
                    }
                }
                k->t2 += 0.025f;
                if (k->t2 >= 1.0f) {
                    k->t2 -= 1.0f;
                    if (k->sel == 0) {
                        k->blink = 1;
                    }
                }
            }
            ResCtrl rc;
            if (k->lit == 1) {
                rc.resId = 0x1913;
                rc.Show(k->x, k->y, 1.0f);
                float a = k->blink == 1 ? 1.0f : sinf(3.141592653589793 * k->t2);
                rc.blendMode = GX_BM_BLEND;
                rc.blendSrc = GX_BL_SRCALPHA;
                rc.blendDst = GX_BL_ONE;
                unsigned char al = (int)(255.0f * a);
                rc.SetColor(Color_PackRGBA(255, 255, 255, al));
                rc.DrawOnce(7);
            }
            rc.Clear();
            rc.resId = k->res;
            rc.Show(k->x, k->y, 1.0f);
            float sy = k->blink == 1 ? 1.0f : 0.25f * sinf(3.141592653589793 * k->t) + 1.0f;
            float sx = k->blink == 1 ? 1.0f : 0.25f * sinf(3.141592653589793 * k->t) + 1.0f;
            rc.scaleX = sx;
            rc.scaleY = sy;
            rc.DrawOnce(7);
        }
    }
}

inline void NameEntry::Draw() {
    (frame.get())->Draw();
    DrawKeys();
    for (int i = 0; i < 5; i++) {
        ResCtrl rc;
        /* The index is a local of its own: that keeps
         * `(i + 1) * 2 + 0x28` apart from the base (`slwi; addi; lhzx`).
         * `name.c[i + 1]` folds the + 1 into the displacement. */
        int cell = i + 1;
        unsigned int ch = name.c[cell];
        if (ch == 0x8140) {
            rc.resId = 0x2AF7;
        } else if (ch != 0x8162) {
            rc.resId = Glyph_GetFont64Resource(ch);
        } else {
            rc.resId = Glyph_GetFont64Resource(0x8151);
        }
        rc.Show(0xB0 + i * 0x48, 128.0f, 1.0f);
        if (i == name.pos) {
            rc.SetColor(0xE0E020FF);
        }
        rc.DrawOnce(7);
    }
    DrawKeyGroups(board);
    GetFader()->Draw();
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Render();
    }
}

#endif /* GAME_FLOWCARD_NAME_ENTRY_HPP */
