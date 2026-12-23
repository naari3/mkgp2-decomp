#ifndef GAME_FLOWCARD_NAME_ENTRY_HPP
#define GAME_FLOWCARD_NAME_ENTRY_HPP

/* NameEntry: the name entry screen (the original header; NameEntry::Commit's assert names it). Members are inline: the target has
 * them in a .text group of their own behind clFlowCard's (a header's section
 * under -sym on), each generated behind its first user. Included by
 * game/clFlowCard.cpp after the class definitions. */

/* ASSUMED place: the target has this constructor at the end of this
 * header's .text, behind NameEntry's constructor. */
inline FadeTrack::FadeTrack() : speed(lbl_806D9A74), t(lbl_806D9A74) {}

inline NameEntry::NameEntry(int ascii) : board(ascii), started(ascii), frame(new Sprite(0x150, 1, 0)), state(0), mode((unsigned char)ascii == 1 ? 0 : 2),
      col(0), row(0), timeLeft(lbl_806D9A7C) {
    Sprite *f = frame.get();
    f->x = lbl_806D9A2C;
    f->y = lbl_806D9A80;
    FlowGuide_Open(0x1AD8);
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
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A84;
        s->y = lbl_806D9A40;
        s->scaleX = lbl_806D9A88;
        s->scaleY = lbl_806D9A88;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x4A, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A90;
        s->y = lbl_806D9A48;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x75, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A94;
        s->y = lbl_806D9A98;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        s = new Sprite(0x74, 1, 0);
        SpriteAnim_SetFlag(s, 1);
        s->x = lbl_806D9A9C;
        s->y = lbl_806D9A98;
        o = new FadeObj(s, 30);
        o->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(o);
    }
    {
        r = new ResNode(lbl_806D9AA0, lbl_806D9AA4, 0x1875, 7, 30);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(r);
    }
    {
        r = new ResNode(lbl_806D9AA8, lbl_806D9AA4, 0x1873, 7, 30);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
        nodes.push_back(r);
    }
    {
        r = new ResNode(lbl_806D9AAC, lbl_806D9AA4, 0x1874, 7, 30);
        r->tracks[0].Set(lbl_806D9A74, lbl_806D9A34, lbl_806D9A8C);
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
    int btn = GetInput()->held;
    int vert;
    if (dx != 0) {
        vert = 0;
    } else {
        vert = btn == 3 ? 1 : 0;
    }
    if (btn == 1) {
        SetRumbleMode(0, 1, 1);
    }
    if (btn == 3) {
        SetRumbleMode(1, 1, 1);
    }
    if (dx != 0 || vert != 0) {
        PlayCursorMoveSE();
    }
    int g = group;
    if (dx != 0) {
        g = group + dx;
        int min = 0;
        if (ascii == 0) {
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
    if (btn == 1) {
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
    unsigned short tmp[5];
    CopyCardWide(tmp, &name.c[1], 5);
    for (int i = 0; i < 5; i++) {
        if (tmp[i] == 0x8162) {
            tmp[i] = 0;
        }
    }
    unsigned short buf[6];
    buf[0] = tmp[0];
    buf[1] = tmp[1];
    buf[2] = tmp[2];
    buf[3] = tmp[3];
    buf[4] = tmp[4];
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
        CopyCardWide(buf, isJapanese() == 0 ? g_defaultCharaNamesJa[chr] : g_defaultCharaNamesEn[chr], 5);
        for (int i = 0; i < 5; i++) {
            name.Back();
        }
        for (int i = 0; i < 5; i++) {
            name.Add(buf[i]);
        }
        for (int i = 5; i >= 0; i--) {
            if (buf[i] != 0x8140) {
                break;
            }
            buf[i] = 0;
        }
    }
    CopyCardWide((unsigned short *)&g_playerData, buf, 5);
    state = 4;
    FlowGuide_Close();
    PlayNameDecideSE();
}

inline void NameEntry::Update() {
    int vert;
    int c;
    int r;
    bool wrap;
    if (state == 0) {
        if (Sprite_AdvanceAnim(frame.get(), lbl_806D9A70) == 1) {
            return;
        }
        SetInput(1);
        state = 1;
        keys[row][col]->Select();
        SetRumbleOutput(0, 1);
        SetRumbleOutput(1, 1);
    } else if (state == 1) {
        int dx = InputDir();
        int btn = InputHeld();
        if (dx != 0) {
            vert = 0;
        } else {
            vert = btn == 3 ? 1 : 0;
        }
        c = col;
        r = row;
        if (btn == 1) {
            SetRumbleMode(0, 1, 1);
        }
        if (btn == 3) {
            SetRumbleMode(1, 1, 1);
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
            if (started == 0 && c < 5) {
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
                state = 3;
                board.SelectGroupOf(c);
                board.lastCol = c;
            }
            keys[row][col]->Deselect();
        } else if (dx != 0 || vert != 0) {
            keys[row][col]->Deselect();
            keys[r][c]->Select();
        } else if (btn == 1) {
            if (!name.Add(keys[r][c]->code)) {
                state = 3;
                board.SelectGroupOf(14);
                board.lastCol = 14;
                keys[row][col]->Deselect();
            }
            PlayKeyPressSE();
        }
        col = c;
        row = r;
    } else if (state == 3) {
        if (!board.Navigate()) {
            int oc = col;
            int orow = row;
            if (board.group == -1) {
                col = board.saveCol;
                row = board.saveRow;
            }
            keys[row][col]->Select();
            state = 1;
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
            case 4:
                name.Back();
                UiSE_Backspace();
                break;
            case 5:
                Commit();
                break;
            }
        }
    } else if (state == 4) {
        state = 5;
    }
    if (state == 1 || state == 3) {
        if (GetInput()->held == 2) {
            name.Back();
            UiSE_Backspace();
        }
    }
    timeLeft -= 0.016666668f;
    if (timeLeft < 0.0f) {
        timeLeft = 0.0f;
    }
    clTimerDisp_SetTime(GetFader(), timeLeft);
    if (state != 4 && state != 5 && timeLeft <= 0.0f) {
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
                float a = k->blink == 1 ? 1.0f : CardSinF(3.141592653589793 * k->t2);
                rc.blendMode = 1;
                rc.blendSrc = 4;
                rc.blendDst = 1;
                unsigned char al = (int)(255.0f * a);
                rc.SetColor(PackColor(255, 255, 255, al));
                SpriteHandle_DrawOnce(&rc, 7);
            }
            ResCtrl_Clear(&rc);
            rc.resId = k->res;
            rc.Show(k->x, k->y, 1.0f);
            float sy = k->blink == 1 ? 1.0f : 0.25f * CardSinF(3.141592653589793 * k->t) + 1.0f;
            float sx = k->blink == 1 ? 1.0f : 0.25f * CardSinF(3.141592653589793 * k->t) + 1.0f;
            rc.scaleX = sx;
            rc.scaleY = sy;
            SpriteHandle_DrawOnce(&rc, 7);
        }
    }
}

inline void NameEntry::Draw() {
    SpriteAnim_Draw(frame.get());
    DrawKeys();
    for (int i = 0; i < 5; i++) {
        ResCtrl rc;
        /* fakematch (hand): the unsigned long index keeps `(i + 1) * 2 + 0x28`
         * apart from the base (`slwi; addi; lhzx`); an int index folds the + 1
         * into the displacement. natural: unsigned int ch = name.Get(i + 1);
         * with Get(unsigned long n) { return c[n]; } (same code, but using the
         * inline moves "name_entry.hpp" ahead of the class names in .rodata). */
        unsigned int ch = name.c[(unsigned long)(i + 1)];
        if (ch == 0x8140) {
            rc.resId = 0x2AF7;
        } else if (ch != 0x8162) {
            rc.resId = Glyph_GetAltResource(ch);
        } else {
            rc.resId = Glyph_GetAltResource(0x8151);
        }
        rc.Show(0xB0 + i * 0x48, lbl_806D9A4C, lbl_806D9A34);
        if (i == name.pos) {
            rc.SetColor(0xE0E020FF);
        }
        SpriteHandle_DrawOnce(&rc, 7);
    }
    DrawKeyGroups(board);
    clTimerDisp_Draw(GetFader());
    for (std::vector<FadeObj *>::iterator it = nodes.begin(); it != nodes.end(); it++) {
        (*it)->Render();
    }
}

#endif /* GAME_FLOWCARD_NAME_ENTRY_HPP */
