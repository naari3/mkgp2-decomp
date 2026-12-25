#include "game/sprite/Sprite.h"
#include "game/Rumble.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/SpriteAnimSample.h"
#include "game/types/sjis_word.h"
#include "game/types/size_t.h"
#include "game/singleton.h"

/* sdata symbols referenced from asm */
/*
 * 0x80144430..0x80146160: clCSPartsTARanking (the time attack ranking board)
 * and its rows, nsMenuUtil::clMenuNode / clSpriteNode. Compiled with
 * -inline deferred,auto: the definitions are written in reverse address
 * order and the compiler emits the RTTI, vtables and base lists of all five
 * classes (0x8048EEE8..0x8048EF78, 0x806CF750..0x806CF788).
 */

#include "game/types/nsMenuUtil.h"
typedef nsMenuUtil::clMenuNode PanelItem;
typedef nsMenuUtil::clSpriteNode PanelIcon;
#include <string.h>
#include <vector>
#include <memory>
typedef std::vector<PanelItem *> EntryVec;
struct Sprite;
struct Cursor {
    /* state: the highlight fades in, or fades out and turns off. */
    enum Fade {
        FADE_IN = 0,
        FADE_OUT = 1
    };
    Cursor();
    ~Cursor() { Sprite_Destroy(sprite, 1); }
    Sprite *sprite;
    unsigned char on;
    unsigned char state;
    char pad6[2];
    int timer;
};
typedef std::auto_ptr<Cursor> CursorPtr;
struct clCSPartsTARanking;
typedef clCSPartsTARanking RankPanel;
#define FADETRACK_EXTERN_CTOR
#include "game/types/FadeTrack.h"

/* TOP-END */

extern "C" {
#include "game/SpriteHandle.h"
#include "game/SpriteGroupCreate.h"
#include "game/clGame.h"
extern const float kTaRankingSlideX[2][3];
class clRankLog;
extern const short kTaRankingCourseAnims[][2];

}

/* C++ view of the record panel for its constructors (__ct__18clCSPartsTARankingFv, __ct__18clCSPartsTARankingFiii). */

#include "game/types/Sprite.h"
extern "C" {
extern const short g_taRankingColumnNodes[];
}

inline Cursor::Cursor() {
    on = 0; state = FADE_IN; timer = 0;
    sprite = new Sprite(0x9e, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}
#include "game/CSParts.h"
#include "game/types/clCSPartsTARanking.h"

/* .rodata 0x80361D60..0x80361ED0 is owned by this TU. */
extern "C" {
extern const short kTaRankingCourseAnims[8][2] = {
    {0x1AB6, 0x1AB7}, /* CUP_MR */
    {0x1ABA, 0x1ABB}, /* CUP_DK */
    {0x1AC4, 0x1AC5}, /* CUP_WC */
    {0x1AC6, 0x1AC7}, /* CUP_PC */
    {0x1AC8, 0x1AC9}, /* CUP_KP */
    {0x1ACA, 0x1ACB}, /* CUP_RB */
    {0x1AB4, 0x1AB5}, /* CUP_YI */
    {0x1AB8, 0x1AB9} /* CUP_DN */
};
extern const short g_taRankingColumnNodes[0x26] = {
    0x1CDE, 0x1D23, 0x2467, 0x2469, 0x246B, 0x246D, 0x246F,
    0x1F4D, 0x1F4F, 0x1F51, 0x1F53, 0x1F55, 0x1F57, 0x1F59, 0x1F5B, 0x1F5D, 0x1F5F, 0x1F61,
    0x1F4D, 0x1F4F, 0x1F51, 0x1F53, 0x1F55, 0x1F57, 0x1F59, 0x1F5B, 0x1F5D, 0x1F5F, 0x1F61,
    0x1CE8, 0x1CE9, 0x1CEA, 0x1CF3, 0x1CEB, 0x1CEC, 0x1CF2, 0x1CED, 0x1CEE,
};
extern const float kTaRankingSlideX[2][3] = {
    {960.0f, 320.0f, -320.0f},
    {1180.0f, 410.0f, -360.0f},
};
}

static inline void DrawItem(PanelItem *p)
{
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
static inline void SetEntry(PanelItem *e, float y)
{
    e->tracks[0].from = 1.0f;
    e->tracks[0].to = 0.0f;
    e->tracks[0].speed = y;
    e->tracks[0].t = 0.0f;
    e->tracks[0].value = 1.0f;
    e->tracks[0].active = 1;
}

#define RP_F(x) (*(float *)&(x))
static inline void PanelItem_Tick(PanelItem *p)
{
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
        if (p->tracks[0].active == 1) p->sprite->alpha = p->tracks[0].Get();
        if (p->tracks[1].active == 1) p->sprite->scaleX = p->tracks[1].Get();
        if (p->tracks[2].active == 1) p->sprite->scaleY = p->tracks[2].Get();
        if (p->tracks[3].active == 1) p->sprite->x = p->tracks[3].Get();
        if (p->tracks[4].active == 1) p->sprite->y = p->tracks[4].Get();
        p->sprite->AdvanceAnim(0.0165f);
    }
}

/* time attack record row (TaRecord_GetEntry_Current) */
#include "game/types/TaEntry.h"
#include "game/BootDispatcher.h"

extern "C" {
int TaRecord_GetLastInsertedRank(void);
#include "game/Backup.h"
TaEntry *TaRecord_GetEntry_Current(int row);
#include "game/CourseTables.h"
int Glyph_GetLargeResource(unsigned short part);
int Glyph_GetNormalResource(unsigned short ch);
#include "game/RankLog.h"
#include "game/CourseUiTables.h"
#include "game/singleton/RankLog.h"
}

using namespace std;

/* Definitions in reverse address order: -inline deferred emits them backwards. */

extern "C++" void nsMenuUtil::clMenuNode::Update() {}

extern "C++" void nsMenuUtil::clMenuNode::Draw() {}

extern "C++" nsMenuUtil::clSpriteNode::~clSpriteNode() {}

extern "C++" clCSPartsTARanking::clCSPartsTARanking(int, int, int) : visible(0), timer(0.0f), state(STATE_HIDDEN), done(0), cursor(new Cursor)
{
    Sprite *s = new Sprite(0x1c5, 0, 0);
    LoadColumns(s);
    if (isJapanese()) {
        float x = xs[7];
        for (int i = 0; i < 0x16; i++) {
            xs[7 + i] = x;
            x += 9.0f;
        }
    } else {
        xs[0x12] = 16.0f + xs[0x11];
    }
    delete s;
}

extern "C++" clCSPartsTARanking::clCSPartsTARanking() : visible(0), timer(0.0f), state(STATE_HIDDEN), done(0), cursor(new Cursor)
{
    Sprite *s = new Sprite(0x1c5, 0, 0);
    LoadColumns(s);
    if (isJapanese()) {
        float x = xs[7];
        for (int i = 0; i < 0x16; i++) {
            xs[7 + i] = x;
            x += 9.0f;
        }
    } else {
        xs[0x12] = 16.0f + xs[0x11];
    }
    delete s;
}

/* ASSUMED: a function the linker dropped. The pool has 9 and 16 in front of
 * 394, but both constructors load 394 (the cursor sprite) first, so a function
 * compiled before them used 9 and 16. The constructors do not call it: with
 * the call the loop counter and the offset swap r3/r4. Name and exact body
 * are guesses. */
extern "C++" void clCSPartsTARanking::AdjustColumns()
{
    if (isJapanese()) {
        float x = xs[7];
        for (int i = 0; i < 0x16; i++) {
            xs[7 + i] = x;
            x += 9.0f;
        }
    } else {
        xs[0x12] = 16.0f + xs[0x11];
    }
}

/* This unit's copy of the menu node track constructor (linked as Tween_ctor). */
FadeTrack::FadeTrack() : speed(0.0f), t(0.0f) {}

void clCSPartsTARanking::Show() {
    float time;
    TaEntry *entry;
    int res;
    const char *title;
    int row;
    float y;
    int rank;
    clRankLog *mgr;

    if (this->visible == 1)
        return;
    this->visible = 1;
    title = "";
    PanelItem *item = 0;
    mgr = RankLog_Get();
    rank = TaRecord_GetLastInsertedRank();
    y = 90.0f;
    for (row = 0; row < 10; row++) {
        time = TaRecord_GetTime_Current(row);
        entry = TaRecord_GetEntry_Current(row);
        this->vec.push_back(new PanelIcon(960.0f + this->xs[0], y, 0x1cde + row, 7));
        this->vec.push_back(new PanelIcon(960.0f + this->xs[1], y, Chara_GetIconId(entry->chara), 7));
        for (int part = 0; part < 5; part++) {
            res = Glyph_GetLargeResource(entry->name[part]);
            this->vec.push_back(new PanelIcon(960.0f + this->xs[2 + part], y, res, 7));
            PreloadResource(res);
        }
        if (mgr)
            title = get_title_name(mgr, entry->title, entry->titleCount, entry->chara, entry->titleName);
        if (!IsCardValid())
            title = "";
        /* title: one label per character (2-byte SJIS or 1-byte ASCII), padded with blanks */
        int pos = 0;
        int n;
        for (n = 0; n < 0x16; n++) {
            const char *c = title + pos;
            unsigned short ch;
            int wide;
            if (*c == 0)
                break;
            SJIS_WORD_LOAD(ch, c);
            wide = ch & 0x8000;
            if (wide)
                pos++;
            if (!wide)
                ch = *c;
            pos++;
            res = Glyph_GetNormalResource(ch);
            this->vec.push_back(new PanelIcon(960.0f + this->xs[7 + n], y, res, 7));
            PreloadResource(res);
        }
        for (; n < 0x16; n++)
            this->vec.push_back(new PanelIcon(960.0f + this->xs[7 + n], y, 0x1ecd, 7));
        for (int d = 0; d < 9; d++) {
            int digit = Time_GetClockDigit(d, time);
            this->vec.push_back(new PanelIcon(960.0f + this->xs[0x1d + d], y, 0x1ce8 + digit, 7));
        }
        y += 36.0f;
    }

    item = new PanelIcon(254.0f, 32.0f, kTaRankingCourseAnims[g_cupId - 1][g_longRoundFlag], 5);
    item->tracks[0].Set(0.0f, 1.0f, 0.06666667f);
    this->vec.push_back(item);

    item = new PanelIcon(320.0f, 36.0f * rank + 90.0f, 0x1cf4, 3, 0x23, 1);
    item->tracks[0].Set(0.0f, 1.0f, 0.125f);
    item->tracks[1].Set(1.25f, 1.25f, 1.0e39f);
    this->vec.push_back(item);

    Sprite *sprite = new Sprite(0x74, 1, 0);
    sprite->x = 286.0f;
    sprite->y = 454.0f;
    sprite->SetFlag(1);
    item = new PanelItem(sprite, 0x2d);
    item->tracks[0].Set(0.0f, 1.0f, 0.1f);
    this->vec.push_back(item);

    item = new PanelIcon(345.0f, 450.0f, 0x1872, 7, 0x2d);
    item->tracks[0].Set(0.0f, 1.0f, 0.1f);
    this->vec.push_back(item);

    this->cursor->sprite->layer = 6;
    float cursorX = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
    this->cursor->sprite->x = cursorX;
    this->cursor->sprite->y = 32.0f;
    SetRumbleOutput(0, 1);
}

extern "C++" clCSPartsTARanking::~clCSPartsTARanking() {
    for (PanelItem **it = vec.begin(); it != vec.end(); it++) { delete *it; }
}

extern "C++" void clCSPartsTARanking::Start() {
    this->state = STATE_OPEN;
    this->timer = 0.0f;
}

extern "C++" void clCSPartsTARanking::Close() {
    this->state = STATE_CLOSE;
    this->timer = 0.0f;
    PanelItem *e;
    e = this->vec.at(0x17d);
    e->tracks[0].SetAll(1.0f, 0.0f, 0.125f, 0.0f, 1.0f);
    e = this->vec.at(0x17e);
    e->tracks[0].SetAll(1.0f, 0.0f, 0.1f, 0.0f, 1.0f);
    e = this->vec.at(0x17f);
    e->tracks[0].SetAll(1.0f, 0.0f, 0.1f, 0.0f, 1.0f);
    Cursor *c = this->cursor.get();
    if (c->on && c->state != Cursor::FADE_OUT) {
        c->state = Cursor::FADE_OUT;
        c->timer = 0;
    }
}

extern "C++" void clCSPartsTARanking::Update() {
    if (this->state != STATE_HIDDEN && this->visible) {
        int row = IsCardValid() == 1 ? 0 : 1;
        switch (this->state) {
        case STATE_OPEN:
            for (int i = 0; i < 10; i++) {
                if ((int)this->timer == i * 2) {
                    int off = i * 0x26;
                    for (int k = 0; k < 0x26; k++) {
                        (this->vec.at(off + k))->tracks[3].Set(this->xs[k] + kTaRankingSlideX[row][0], this->xs[k] + kTaRankingSlideX[row][1], 0.06666667f);
                    }
                    break;
                }
            }
            if (this->timer >= 45.0f) {
                this->timer = 0.0f;
                this->state = STATE_SHOWN;
                if (g_reverseRoundFlag == 1) {
                    Cursor *c = this->cursor.get();
                    if (c->on != 1 || c->state != Cursor::FADE_IN) {
                        c->on = 1;
                        c->state = Cursor::FADE_IN;
                        c->timer = 0;
                    }
                }
            }
            break;
        case STATE_CLOSE:
            SetRumbleOutput(0, 0);
            for (int i = 0; i < 10; i++) {
                if ((int)this->timer == i * 2) {
                    int off = i * 0x26;
                    for (int k = 0; k < 0x26; k++) {
                        (this->vec.at(off + k))->tracks[3].Set(this->xs[k] + kTaRankingSlideX[row][1], this->xs[k] + kTaRankingSlideX[row][2], 0.06666667f);
                    }
                    break;
                }
            }
            if (this->timer >= 35.0f) {
                this->timer = 0.0f;
                this->state = STATE_HIDDEN;
                this->done = 1;
            }
            break;
        }
        this->timer += 1.0f;
        for (PanelItem **it = this->vec.begin(); it != this->vec.end(); it++) {
            PanelItem_Tick(*it);
        }
        Cursor *c = this->cursor.get();
        if (c->on) {
            if (c->timer <= 8) {
                float a;
                if (c->state == Cursor::FADE_IN) {
                    a = (float)c->timer / 8.0f;
                } else {
                    a = 1.0f - (float)c->timer / 8.0f;
                }
                c->sprite->alpha = a;
                if (c->timer++ == 8 && c->state != Cursor::FADE_IN) {
                    c->on = 0;
                    c->state = Cursor::FADE_IN;
                }
            }
            c->sprite->AdvanceAnim(0.0165f);
        }
    }
}

extern "C++" void clCSPartsTARanking::Draw() {
    if (this->state != STATE_HIDDEN && this->visible) {
        for (PanelItem **it = this->vec.begin(); it != this->vec.end(); it++) {
            DrawItem(*it);
        }
        if (this->cursor->on) {
            this->cursor->sprite->Draw();
        }
    }
}
