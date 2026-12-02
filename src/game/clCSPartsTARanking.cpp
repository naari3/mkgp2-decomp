#include "game/types/SpriteNodeInfo.h"
#include "game/types/sjis_word.h"
#include "game/types/size_t.h"
#include "game/singleton.h"

/* sdata symbols referenced from asm */
extern unsigned char lbl_806D7B0C[1];
/*
 * 0x80144430..0x80146160: clCSPartsTARanking (the time attack ranking board)
 * and its rows, nsMenuUtil::clMenuNode / clSpriteNode. Compiled with
 * -inline deferred,auto: the definitions are written in reverse address
 * order and the compiler emits the RTTI, vtables and base lists of all five
 * classes (0x8048EEE8..0x8048EF78, 0x806CF750..0x806CF788).
 */
#pragma cplusplus on

extern "C" void MemoryManager_TimedFree(void *p);
extern "C" void Sprite_Destroy(void *s, int flag);

#include "game/types/nsMenuUtil.h"
typedef nsMenuUtil::clMenuNode PanelItem;
typedef nsMenuUtil::clSpriteNode PanelIcon;
#include "game/types/MenuNodeVector.h"
typedef PtrVector<PanelItem *> EntryVec;
struct Sprite;
struct Cursor {
    Cursor();
    ~Cursor() { Sprite_Destroy(sprite, 1); }
    SpriteObj *sprite;
    unsigned char on;
    unsigned char state;
    char pad6[2];
    int timer;
};
typedef ScopedPtr<Cursor> CursorPtr;
struct clCSPartsTARanking;
typedef clCSPartsTARanking RankPanel;
struct Pair { char pad[0xc]; float a, b; };

/* TOP-END */

extern "C" {
void SpriteHandle_DrawAllLayersThunk2(void);
void SpriteAnim_Draw(void *s);
extern unsigned char IsCardValid(void);
extern void Sprite_AdvanceAnim(SpriteObj *s, float dt);
extern void SetRumbleOutput(int a, int b);
extern int g_reverseRoundFlag;
extern const float lbl_806D7AE0;
extern const float lbl_806D7AE4;
extern unsigned int lbl_806D7AE8;
extern unsigned int lbl_806D7AEC;
extern const float lbl_806D7AF0;
extern unsigned int lbl_806D7AF4;
extern const float lbl_806D7AF8;
extern unsigned int lbl_806D7B00;
extern const float RankPanel_80144430_rodata_80361DCC[2][3];
extern const float lbl_806D7B08;
void MemoryManager_TimedFree(void *p);
void Sprite_Destroy(void *s, int flag);
extern void __unexpected();
extern unsigned int __vt__17clCSPartsInerface[];
extern unsigned int __vt__18clCSPartsTARanking[];
extern void Alloc();
extern void Sprite_InitWithAnim();
extern void __construct_array();
extern int g_cupId;
extern int g_longRoundFlag;
extern void *lbl_806D10A0;
extern const float lbl_806D7B10;
extern const float lbl_806D7B14;
extern const float lbl_806D7B18;
extern const float lbl_806D7B1C;
extern const float lbl_806D7B20;
extern const float lbl_806D7B24;
extern const float lbl_806D7B28;
extern const float lbl_806D7B2C;
extern const float lbl_806D7B30;
extern const float lbl_806D7B34;
extern const float lbl_806D7B38;
extern const float lbl_806D7B3C;
extern const short RankPanel_80144430_rodata_80361D60[][2];
extern void ResCtrl_Init();
void SpriteHandle_DrawOnce(struct ResCtrl *ctrl, int layer);
extern const float lbl_806D7B4C;
extern void dtor_80082960();
void *FUN_8003b120(unsigned long n);
void SharedPtr_Init(void *sp, void *p);
extern void __dt__Q23std9exceptionFv();
void Draw__18clCSPartsTARankingFv(RankPanel *self);
void Update__18clCSPartsTARankingFv(RankPanel *self);
void fn_801449D4(RankPanel *self);
void fn_80144ADC(RankPanel *self);
RankPanel *__dt__18clCSPartsTARankingFv(RankPanel *self, short flag);
void clCSPartsTARanking_Show(RankPanel *self);
void Tween_ctor(Pair *p);














}

/* C++ view of the record panel for its constructors (__ct__18clCSPartsTARankingFv, __ct__18clCSPartsTARankingFiii). */
void *operator new(size_t size);
void operator delete(void *p);

struct Sprite {
    char pad0[0xc];
    float x, y;
    char pad14[0x1c];
    Sprite(int id, int a, int b);
    Sprite(int id, int a, float x, float y, float sx, float sy, float r, float rot);
    ~Sprite();
};
extern "C" {
extern const float lbl_806D7B40;
extern const float lbl_806D7B44;
extern const short RankPanel_80144430_rodata_80361D80[];
void SpriteAnim_Sample(Sprite *s, int id, struct SpriteNodeInfo *out);
int isJapanese(void);
}

inline Cursor::Cursor() {
    on = 0; state = 0; timer = 0;
    sprite = (SpriteObj *)new Sprite(0x9e, 1, 394.0f, 394.0f, 1.0f, 1.0f, 0.0f, 0.0f);
}
#include "game/CSParts.h"
struct clCSPartsTARanking : clCSPartsInerface {
    unsigned char visible;
    float timer;
    int state;
    unsigned char done;
    float xs[0x26];
    EntryVec vec;
    CursorPtr cursor;
    virtual ~clCSPartsTARanking();
    virtual void m0C();
    virtual void m10();
    virtual void Update();
    virtual void Draw();
    clCSPartsTARanking();
    clCSPartsTARanking(int a, int b, int c);
    void LoadColumns(Sprite *s) {
        for (int i = 0; i < 0x26; i++) {
            SpriteNodeInfo info;
            SpriteAnim_Sample(s, RankPanel_80144430_rodata_80361D80[i], &info);
            xs[i] = info.x;
        }
    }
};

/* .rodata 0x80361D60..0x80361ED0 is owned by this TU. */
extern "C" {
extern const short RankPanel_80144430_rodata_80361D60[8][2] = {
    {0x1AB6, 0x1AB7}, {0x1ABA, 0x1ABB}, {0x1AC4, 0x1AC5}, {0x1AC6, 0x1AC7},
    {0x1AC8, 0x1AC9}, {0x1ACA, 0x1ACB}, {0x1AB4, 0x1AB5}, {0x1AB8, 0x1AB9},
};
extern const short RankPanel_80144430_rodata_80361D80[0x26] = {
    0x1CDE, 0x1D23, 0x2467, 0x2469, 0x246B, 0x246D, 0x246F,
    0x1F4D, 0x1F4F, 0x1F51, 0x1F53, 0x1F55, 0x1F57, 0x1F59, 0x1F5B, 0x1F5D, 0x1F5F, 0x1F61,
    0x1F4D, 0x1F4F, 0x1F51, 0x1F53, 0x1F55, 0x1F57, 0x1F59, 0x1F5B, 0x1F5D, 0x1F5F, 0x1F61,
    0x1CE8, 0x1CE9, 0x1CEA, 0x1CF3, 0x1CEB, 0x1CEC, 0x1CF2, 0x1CED, 0x1CEE,
};
extern const float RankPanel_80144430_rodata_80361DCC[2][3] = {
    {960.0f, 320.0f, -320.0f},
    {1180.0f, 410.0f, -360.0f},
};
}
extern "C" void DebugPrintf(const char *, ...);


static inline void DrawItem(PanelItem *p)
{
    if (p->active) {
        if (p->sprite) {
            SpriteAnim_Draw(p->sprite);
        }
        p->Draw();
        if (p->flag85 == 1) {
            SpriteHandle_DrawAllLayersThunk2();
        }
    }
}
static inline void SetEntry(PanelItem *e, float y)
{
    e->tw[0].from = lbl_806D7AF0;
    e->tw[0].to = lbl_806D7AE4;
    e->tw[0].speed = y;
    e->tw[0].t = lbl_806D7AE4;
    e->tw[0].value = lbl_806D7AF0;
    e->tw[0].on = 1;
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
        p->tw[i].Update();
    }
    p->Update();
    if (p->sprite) {
        if (p->tw[0].on == 1) p->sprite->alpha = p->tw[0].Get();
        if (p->tw[1].on == 1) p->sprite->scaleX = p->tw[1].Get();
        if (p->tw[2].on == 1) p->sprite->scaleY = p->tw[2].Get();
        if (p->tw[3].on == 1) p->sprite->x = p->tw[3].Get();
        if (p->tw[4].on == 1) p->sprite->y = p->tw[4].Get();
        Sprite_AdvanceAnim(p->sprite, RP_F(lbl_806D7AF4));
    }
}

/* time attack record row (TaRecord_GetEntry_Current) */
#include "game/types/TaEntry.h"

extern "C" {
int TaRecord_GetLastInsertedRank(void);
float TaRecord_GetTime_Current(int row);
TaEntry *TaRecord_GetEntry_Current(int row);
int Chara_GetIconId(int chara);
int Glyph_GetLargeResource(unsigned short part);
int Glyph_GetNormalResource(unsigned short ch);
int Time_GetClockDigit(int digit, float time);
void PreloadResource(int res);
const char *get_title_name(void *mgr, int a, int b, int chara, int c);
void *memcpy(void *dst, const void *src, unsigned long n);
float Course_GetRecordCursorX(int cup, int longRound);
void SpriteAnim_SetFlag(Sprite *s, int a);
}
extern "C" {
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
}

using namespace std;

/* Definitions in reverse address order: -inline deferred emits them backwards. */


extern "C++" void nsMenuUtil::clMenuNode::Update() {}

extern "C++" void nsMenuUtil::clMenuNode::Draw() {}

extern "C++" nsMenuUtil::clSpriteNode::~clSpriteNode() {}

extern "C++" clCSPartsTARanking::clCSPartsTARanking(int, int, int) : visible(0), timer(0.0f), state(0), done(0), cursor(new Cursor)
{
    Sprite *s = new Sprite(0x1c5, 0, 0);
    LoadColumns(s);
    if (isJapanese()) {
        float x = xs[7];
        for (int i = 0; i < 0x16; i++) {
            xs[7 + i] = x;
            x += lbl_806D7B40;
        }
    } else {
        xs[0x12] = lbl_806D7B44 + xs[0x11];
    }
    delete s;
}

extern "C++" clCSPartsTARanking::clCSPartsTARanking() : visible(0), timer(0.0f), state(0), done(0), cursor(new Cursor)
{
    Sprite *s = new Sprite(0x1c5, 0, 0);
    LoadColumns(s);
    if (isJapanese()) {
        float x = xs[7];
        for (int i = 0; i < 0x16; i++) {
            xs[7 + i] = x;
            x += lbl_806D7B40;
        }
    } else {
        xs[0x12] = lbl_806D7B44 + xs[0x11];
    }
    delete s;
}

extern "C" void Tween_ctor(Pair *p)
{
    p->a = lbl_806D7AE4;
    p->b = lbl_806D7AE4;
}

extern "C" void clCSPartsTARanking_Show(RankPanel *self)
{
    float time;
    TaEntry *entry;
    int res;
    const char *title;
    int row;
    float y;
    int rank;
    void *mgr;

    if (self->visible == 1)
        return;
    self->visible = 1;
    title = (const char *)lbl_806D7B0C;
    PanelItem *item = 0;
    mgr = SINGLETON_INSTANCE(lbl_806D10A0);
    rank = TaRecord_GetLastInsertedRank();
    y = lbl_806D7B10;
    for (row = 0; row < 10; row++) {
        time = TaRecord_GetTime_Current(row);
        entry = TaRecord_GetEntry_Current(row);
        self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[0], y, 0x1cde + row, 7));
        self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[1], y, Chara_GetIconId(entry->chara), 7));
        for (int part = 0; part < 5; part++) {
            res = Glyph_GetLargeResource(entry->parts[part]);
            self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[2 + part], y, res, 7));
            PreloadResource(res);
        }
        if (mgr)
            title = get_title_name(mgr, entry->titleA, entry->titleB, entry->chara, entry->titleC);
        if (!IsCardValid())
            title = (const char *)lbl_806D7B0C;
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
            self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[7 + n], y, res, 7));
            PreloadResource(res);
        }
        for (; n < 0x16; n++)
            self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[7 + n], y, 0x1ecd, 7));
        for (int d = 0; d < 9; d++) {
            int digit = Time_GetClockDigit(d, time);
            self->vec.push_back(new PanelIcon(lbl_806D7B14 + self->xs[0x1d + d], y, 0x1ce8 + digit, 7));
        }
        y += lbl_806D7B18;
    }

    item = new PanelIcon(lbl_806D7B1C, lbl_806D7B20, RankPanel_80144430_rodata_80361D60[g_cupId - 1][g_longRoundFlag], 5);
    item->tw[0].Start(0.0f, 1.0f, lbl_806D7AE0);
    self->vec.push_back(item);

    item = new PanelIcon(lbl_806D7B24, 36.0f * rank + 90.0f, 0x1cf4, 3, 0x23, 1);
    item->tw[0].Start(0.0f, 1.0f, lbl_806D7AF8);
    item->tw[1].Start(lbl_806D7B28, lbl_806D7B28, lbl_806D7B2C);
    self->vec.push_back(item);

    Sprite *sprite = new Sprite(0x74, 1, 0);
    sprite->x = lbl_806D7B30;
    sprite->y = lbl_806D7B34;
    SpriteAnim_SetFlag(sprite, 1);
    item = new PanelItem((SpriteObj *)sprite, 0x2d);
    item->tw[0].Start(0.0f, 1.0f, lbl_806D7B08);
    self->vec.push_back(item);

    item = new PanelIcon(lbl_806D7B38, lbl_806D7B3C, 0x1872, 7, 0x2d);
    item->tw[0].Start(0.0f, 1.0f, lbl_806D7B08);
    self->vec.push_back(item);

    self->cursor->sprite->mode = 6;
    float cursorX = Course_GetRecordCursorX(g_cupId, g_longRoundFlag);
    self->cursor->sprite->x = cursorX;
    self->cursor->sprite->y = lbl_806D7B20;
    SetRumbleOutput(0, 1);
}

extern "C++" clCSPartsTARanking::~clCSPartsTARanking() {
    for (PanelItem **it = vec.begin(); it != vec.end(); it++) { delete *it; }
}

extern "C++" void clCSPartsTARanking::m0C() {
    RankPanel *self = this;
    self->state = 1;
    self->timer = lbl_806D7AE4;
}

extern "C++" void clCSPartsTARanking::m10() {
    RankPanel *self = this;
    self->state = 3;
    self->timer = lbl_806D7AE4;
    PanelItem *e;
    e = (PanelItem *)self->vec.at(0x17d);
    e->tw[0].from = lbl_806D7AF0; e->tw[0].to = lbl_806D7AE4; e->tw[0].speed = lbl_806D7AF8; e->tw[0].t = lbl_806D7AE4; e->tw[0].value = lbl_806D7AF0; e->tw[0].on = 1;
    e = (PanelItem *)self->vec.at(0x17e);
    e->tw[0].from = lbl_806D7AF0; e->tw[0].to = lbl_806D7AE4; e->tw[0].speed = lbl_806D7B08; e->tw[0].t = lbl_806D7AE4; e->tw[0].value = lbl_806D7AF0; e->tw[0].on = 1;
    e = (PanelItem *)self->vec.at(0x17f);
    e->tw[0].from = lbl_806D7AF0; e->tw[0].to = lbl_806D7AE4; e->tw[0].speed = lbl_806D7B08; e->tw[0].t = lbl_806D7AE4; e->tw[0].value = lbl_806D7AF0; e->tw[0].on = 1;
    Cursor *c = self->cursor.p;
    if (c->on && c->state != 1) {
        c->state = 1;
        c->timer = 0;
    }
}

extern "C++" void clCSPartsTARanking::Update() {
    RankPanel *self = this;
    if (self->state != 0 && self->visible) {
        int row = IsCardValid() == 1 ? 0 : 1;
        switch (self->state) {
        case 1:
            for (int i = 0; i < 10; i++) {
                if ((int)self->timer == i * 2) {
                    int off = i * 0x26;
                    for (int k = 0; k < 0x26; k++) {
                        ((PanelItem *)self->vec.at(off + k))->tw[3].Start(self->xs[k] + RankPanel_80144430_rodata_80361DCC[row][0], self->xs[k] + RankPanel_80144430_rodata_80361DCC[row][1], lbl_806D7AE0);
                    }
                    break;
                }
            }
            if (self->timer >= RP_F(lbl_806D7AE8)) {
                self->timer = 0.0f;
                self->state = 2;
                if (g_reverseRoundFlag == 1) {
                    Cursor *c = self->cursor.p;
                    if (c->on != 1 || c->state != 0) {
                        c->on = 1;
                        c->state = 0;
                        c->timer = 0;
                    }
                }
            }
            break;
        case 3:
            SetRumbleOutput(0, 0);
            for (int i = 0; i < 10; i++) {
                if ((int)self->timer == i * 2) {
                    int off = i * 0x26;
                    for (int k = 0; k < 0x26; k++) {
                        ((PanelItem *)self->vec.at(off + k))->tw[3].Start(self->xs[k] + RankPanel_80144430_rodata_80361DCC[row][1], self->xs[k] + RankPanel_80144430_rodata_80361DCC[row][2], lbl_806D7AE0);
                    }
                    break;
                }
            }
            if (self->timer >= RP_F(lbl_806D7AEC)) {
                self->timer = 0.0f;
                self->state = 0;
                self->done = 1;
            }
            break;
        }
        self->timer += 1.0f;
        for (PanelItem **it = self->vec.data; it != self->vec.data + self->vec.size; it++) {
            PanelItem_Tick(*it);
        }
        Cursor *c = self->cursor.p;
        if (c->on) {
            if (c->timer <= 8) {
                float a;
                if (c->state == 0) {
                    a = (float)c->timer * lbl_806D7AF8;
                } else {
                    a = 1.0f - (float)c->timer * lbl_806D7AF8;
                }
                c->sprite->alpha = a;
                if (c->timer++ == 8 && c->state != 0) {
                    c->on = 0;
                    c->state = 0;
                }
            }
            Sprite_AdvanceAnim(c->sprite, RP_F(lbl_806D7AF4));
        }
    }
}

extern "C++" void clCSPartsTARanking::Draw() {
    RankPanel *self = this;
    if (self->state != 0 && self->visible) {
        for (PanelItem **it = self->vec.data; it != self->vec.data + self->vec.size; it++) {
            DrawItem(*it);
        }
        if (self->cursor->on) {
            SpriteAnim_Draw(self->cursor->sprite);
        }
    }
}
