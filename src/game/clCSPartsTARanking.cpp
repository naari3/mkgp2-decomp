/*
 * 0x80144430..0x80146160: clCSPartsTARanking (the time attack ranking board)
 * and its rows, nsMenuUtil::clMenuNode / clSpriteNode. Compiled with
 * -inline deferred,auto: the definitions are written in reverse address
 * order and the compiler emits the RTTI, vtables and base lists of all five
 * classes (0x8048EEE8..0x8048EF78, 0x806CF750..0x806CF788).
 */
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/sjis_word.h"

#include "game/types/clMenuNode.h"
#include "game/types/ReverseMark.h"
#include "game/SpriteHandle.h"
#include "game/SpriteGroupCreate.h"
#include "game/clGame.h"
#include "game/sprite/Sprite.h"
#include "game/CSParts.h"
#include "game/types/clCSPartsTARanking.h"
#include "game/BootDispatcher.h"
#include "game/GlyphLookup.h"
#include "game/Backup.h"
#include "game/CourseTables.h"
#include "game/RankLog.h"
#include "game/CourseUiTables.h"
#include "game/types/teSingleton.h"
#include <string.h>
#include <vector>
#include <memory>
#include "game/CourseNameAnims.h"
#include "game/types/TaEntry.h"
typedef nsMenuUtil::clMenuNode PanelItem;
typedef nsMenuUtil::clSpriteNode PanelIcon;
typedef std::vector<PanelItem *> EntryVec;
struct clCSPartsTARanking;

extern "C" {
extern const float kTaRankingSlideX[2][3];
class clRankLog;

}

/* C++ view of the record panel for its constructors (__ct__18clCSPartsTARankingFv, __ct__18clCSPartsTARankingFiii). */

/* .rodata 0x80361D60..0x80361ED0 is owned by this TU. */
extern "C" {
extern const short g_taRankingColumnNodes[38] = {
    RES_TARANK_PLACE_1ST, RES_HEAD_MARIO,
    RES_SYSFONT_24_SPACE, RES_SYSFONT_24_HIRAGANA_A, RES_SYSFONT_24_HIRAGANA_I, RES_SYSFONT_24_HIRAGANA_U,
    RES_SYSFONT_24_HIRAGANA_E,
    RES_SYSFONT_SMALL_Z, RES_SYSFONT_SPACE, RES_SYSFONT_HIRAGANA_A, RES_SYSFONT_HIRAGANA_I,
    RES_SYSFONT_HIRAGANA_U, RES_SYSFONT_HIRAGANA_E, RES_SYSFONT_HIRAGANA_O, RES_SYSFONT_HIRAGANA_KA,
    RES_SYSFONT_HIRAGANA_KI, RES_SYSFONT_HIRAGANA_KU, RES_SYSFONT_HIRAGANA_KE,
    RES_SYSFONT_SMALL_Z, RES_SYSFONT_SPACE, RES_SYSFONT_HIRAGANA_A, RES_SYSFONT_HIRAGANA_I,
    RES_SYSFONT_HIRAGANA_U, RES_SYSFONT_HIRAGANA_E, RES_SYSFONT_HIRAGANA_O, RES_SYSFONT_HIRAGANA_KA,
    RES_SYSFONT_HIRAGANA_KI, RES_SYSFONT_HIRAGANA_KU, RES_SYSFONT_HIRAGANA_KE,
    RES_TARANK_DIGIT_0, RES_TARANK_DIGIT_0 + 1, RES_TARANK_DIGIT_0 + 2, RES_TARANK_SECOND_MARK,
    RES_TARANK_DIGIT_0 + 3, RES_TARANK_DIGIT_0 + 4, RES_TARANK_MINUTE_MARK, RES_TARANK_DIGIT_0 + 5,
    RES_TARANK_DIGIT_0 + 6,
};
extern const float kTaRankingSlideX[2][3] = {
    {960.0f, 320.0f, -320.0f},
    {1180.0f, 410.0f, -360.0f},
};
}

/* Draws an active panel item and its sprite, flushing the sprite layers
 * when the item asks. */
static void DrawItem(PanelItem *p) {
    if (p->active) {
        if (p->sprite) {
            p->sprite->Draw();
        }
        p->Draw();
        if (p->flush == 1) {
            SpriteHandle_DrawAllLayersThunk2();
        }
    }
}

/* After its delay, steps the item's five tracks (alpha, x and y scale,
 * x, y) and puts the running ones on its sprite. */
static void PanelItem_Tick(PanelItem *p) {
    if (p->delay > 0) {
        p->delay--;
        return;
    }
    if (p->delay <= 0) {
        p->active = 1;
    }
    for (int i = 0; i < 5; i++) {
        p->tracks[i].Step();
    }
    p->Update();
    if (p->sprite) {
        if (p->tracks[0].active == 1) {
            p->sprite->alpha = p->tracks[0].Get();
        }
        if (p->tracks[1].active == 1) {
            p->sprite->scaleX = p->tracks[1].Get();
        }
        if (p->tracks[2].active == 1) {
            p->sprite->scaleY = p->tracks[2].Get();
        }
        if (p->tracks[3].active == 1) {
            p->sprite->x = p->tracks[3].Get();
        }
        if (p->tracks[4].active == 1) {
            p->sprite->y = p->tracks[4].Get();
        }
        p->sprite->AdvanceAnim(0.0165f);
    }
}

/* time attack record row (TaRecord_GetEntry_Current) */

using namespace std;

/* Columns of a record row in xs: place, character, five name glyphs, the
 * title's glyphs, then the nine time digits. */
enum {
    TACOL_TITLE = 7,
    TACOL_TITLE_GLYPHS = 22,
    TACOL_TIME = TACOL_TITLE + TACOL_TITLE_GLYPHS,
    TACOL_COUNT = TACOL_TIME + 9  /* 38 sprites a row */
};

/* Definitions in reverse address order: -inline deferred emits them backwards. */

clCSPartsTARanking::clCSPartsTARanking(int, int, int) : visible(0), timer(0.0f), state(STATE_HIDDEN), done(0), reverseMark(new ReverseMark)
{
    Sprite *s = new Sprite(SPR_TAB_TARANK_SET, 0);
    LoadColumns(s);
    if (isEnglishVersion()) {
        float x = xs[TACOL_TITLE];
        for (int i = 0; i < TACOL_TITLE_GLYPHS; i++) {
            xs[TACOL_TITLE + i] = x;
            x += 9.0f;
        }
    } else {
        xs[TACOL_TITLE + 11] = 16.0f + xs[TACOL_TITLE + 10];
    }
    delete s;
}

clCSPartsTARanking::clCSPartsTARanking() : visible(0), timer(0.0f), state(STATE_HIDDEN), done(0), reverseMark(new ReverseMark)
{
    Sprite *s = new Sprite(SPR_TAB_TARANK_SET, 0);
    LoadColumns(s);
    if (isEnglishVersion()) {
        float x = xs[TACOL_TITLE];
        for (int i = 0; i < TACOL_TITLE_GLYPHS; i++) {
            xs[TACOL_TITLE + i] = x;
            x += 9.0f;
        }
    } else {
        xs[TACOL_TITLE + 11] = 16.0f + xs[TACOL_TITLE + 10];
    }
    delete s;
}

/* ASSUMED: a function the linker dropped. The pool has 9 and 16 in front of
 * 394, but both constructors load 394 (the reverse mark) first, so a function
 * compiled before them used 9 and 16. The constructors do not call it: with
 * the call the loop counter and the offset swap r3/r4. Name and exact body
 * are guesses. */
void clCSPartsTARanking::AdjustColumns()
{
    if (isEnglishVersion()) {
        float x = xs[TACOL_TITLE];
        for (int i = 0; i < TACOL_TITLE_GLYPHS; i++) {
            xs[TACOL_TITLE + i] = x;
            x += 9.0f;
        }
    } else {
        xs[TACOL_TITLE + 11] = 16.0f + xs[TACOL_TITLE + 10];
    }
}

/* Builds the board once: for each of the ten records its place
 * (0x1CDE + row), character icon, five name glyphs, title (22 glyphs,
 * blank when card play is off) and time digits (0x1CE8 + digit), 36 apart
 * from y 90 and starting off screen to the right; then the course banner,
 * the highlight bar on the newest record (0x1CF4), the button sprite and
 * the "skip" caption, and places the reverse mark. */
void clCSPartsTARanking::Show() {
    float time;
    TaEntry *entry;

    if (visible == 1) {
        return;
    }
    visible = 1;
    const char *title = "";
    PanelItem *item = 0;
    clRankLog *mgr = teSingleton<clRankLog>::GetInstance();
    int rank = TaRecord_GetLastInsertedRank();
    float y = 90.0f;
    for (int row = 0; row < 10; row++) {
        int res;
        time = TaRecord_GetTime_Current(row);
        entry = TaRecord_GetEntry_Current(row);
        vec.push_back(new PanelIcon(960.0f + xs[0], y, RES_TARANK_PLACE_1ST + row, 7));
        vec.push_back(new PanelIcon(960.0f + xs[1], y, Chara_GetIconId(entry->chara), 7));
        for (int part = 0; part < 5; part++) {
            res = Glyph_GetLargeResource(entry->name[part]);
            vec.push_back(new PanelIcon(960.0f + xs[2 + part], y, res, 7));
            PreloadResource(res);
        }
        if (mgr) {
            title = mgr->GetTitleName(entry->title, entry->titleCount, entry->chara, entry->titleName);
        }
        if (!IsCardPlayAvailable()) {
            title = "";
        }
        /* title: one label per character (2-byte SJIS or 1-byte ASCII), padded with blanks */
        int pos = 0;
        int n;
        for (n = 0; n < TACOL_TITLE_GLYPHS; n++) {
            const char *c = title + pos;
            unsigned short ch;
            if (*c == 0) {
                break;
            }
            SJIS_WORD_LOAD(ch, c);
            int wide = ch & 0x8000;
            if (wide) {
                pos++;
            }
            if (!wide) {
                ch = *c;
            }
            pos++;
            res = Glyph_GetNormalResource(ch);
            vec.push_back(new PanelIcon(960.0f + xs[TACOL_TITLE + n], y, res, 7));
            PreloadResource(res);
        }
        for (; n < TACOL_TITLE_GLYPHS; n++) {
            vec.push_back(new PanelIcon(960.0f + xs[TACOL_TITLE + n], y, RES_BLANK, 7));
        }
        for (int d = 0; d < 9; d++) {
            int digit = Time_GetClockDigit(d, time);
            vec.push_back(new PanelIcon(960.0f + xs[TACOL_TIME + d], y, RES_TARANK_DIGIT_0 + digit, 7));
        }
        y += 36.0f;
    }

    item = new PanelIcon(254.0f, 32.0f, kCourseNameAnims[g_cupId - 1][g_longRoundFlag], 5);
    item->tracks[0].Set(0.0f, 1.0f, 1.0f / 15.0f);
    vec.push_back(item);

    item = new PanelIcon(320.0f, 36.0f * rank + 90.0f, RES_TARANK_HIGHLIGHT, 3, 0x23, 1);
    item->tracks[0].Set(0.0f, 1.0f, 0.125f);
    item->tracks[1].Set(1.25f, 1.25f, 1.0e39f);
    vec.push_back(item);

    Sprite *sprite = new Sprite(SPR_ANI_PEDAL_A);
    sprite->SetPos(286.0f, 454.0f);
    sprite->SetLoop(1);
    item = new PanelItem(sprite, 0x2d);
    item->tracks[0].Set(0.0f, 1.0f, 0.1f);
    vec.push_back(item);

    item = new PanelIcon(345.0f, 450.0f, RES_JOU_CAPTION_SKIP, 7, 0x2d);
    item->tracks[0].Set(0.0f, 1.0f, 0.1f);
    vec.push_back(item);

    reverseMark->sprite->layer = 6;
    float cursorX = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
    reverseMark->sprite->x = cursorX;
    reverseMark->sprite->y = 32.0f;
    SetRumbleOutput(0, 1);
}

clCSPartsTARanking::~clCSPartsTARanking() {
    for (PanelItem **it = vec.begin(); it != vec.end(); it++) { delete *it; }
}

void clCSPartsTARanking::Start() {
    state = STATE_OPEN;
    timer = 0.0f;
}

/* Starts closing: the highlight, pedal and skip caption (the items after
 * the ten rows and the course name) fade out, and the reverse mark too. */
void clCSPartsTARanking::Close() {
    state = STATE_CLOSE;
    timer = 0.0f;
    PanelItem *e = vec.at(10 * TACOL_COUNT + 1); /* the highlight */
    e->tracks[0].SetAll(1.0f, 0.0f, 0.125f, 0.0f, 1.0f);
    e = vec.at(10 * TACOL_COUNT + 2); /* the pedal */
    e->tracks[0].SetAll(1.0f, 0.0f, 0.1f, 0.0f, 1.0f);
    e = vec.at(10 * TACOL_COUNT + 3); /* "skip" */
    e->tracks[0].SetAll(1.0f, 0.0f, 0.1f, 0.0f, 1.0f);
    reverseMark->FadeOut();
}

/* Slides the ten rows in (STATE_OPEN) or out (STATE_CLOSE), one row every
 * second frame from the top, from the slide positions for card play or
 * not; then the reverse mark fades in. Steps every sprite of the board. */
void clCSPartsTARanking::Update() {
    if (state != STATE_HIDDEN && visible) {
        int row = IsCardPlayAvailable() == 1 ? 0 : 1;
        switch (state) {
        case STATE_OPEN:
            for (int i = 0; i < 10; i++) {
                if ((int)timer == i * 2) {
                    int off = i * TACOL_COUNT;
                    for (int k = 0; k < TACOL_COUNT; k++) {
                        (vec.at(off + k))
                            ->tracks[3]
                            .Set(xs[k] + kTaRankingSlideX[row][0],
                                 xs[k] + kTaRankingSlideX[row][1], 1.0f / 15.0f);
                    }
                    break;
                }
            }
            if (timer >= 45.0f) {
                timer = 0.0f;
                state = STATE_SHOWN;
                if (g_reverseRoundFlag == 1) {
                    reverseMark->FadeIn();
                }
            }
            break;
        case STATE_CLOSE:
            SetRumbleOutput(0, 0);
            for (int i = 0; i < 10; i++) {
                if ((int)timer == i * 2) {
                    int off = i * TACOL_COUNT;
                    for (int k = 0; k < TACOL_COUNT; k++) {
                        (vec.at(off + k))
                            ->tracks[3]
                            .Set(xs[k] + kTaRankingSlideX[row][1],
                                 xs[k] + kTaRankingSlideX[row][2], 1.0f / 15.0f);
                    }
                    break;
                }
            }
            if (timer >= 35.0f) {
                timer = 0.0f;
                state = STATE_HIDDEN;
                done = 1;
            }
            break;
        }
        timer += 1.0f;
        for (PanelItem **it = vec.begin(); it != vec.end(); it++) {
            PanelItem_Tick(*it);
        }
        reverseMark->Update();
    }
}

void clCSPartsTARanking::Draw() {
    if (state != STATE_HIDDEN && visible) {
        for (PanelItem **it = vec.begin(); it != vec.end(); it++) {
            DrawItem(*it);
        }
        reverseMark->Draw();
    }
}
