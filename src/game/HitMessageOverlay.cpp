/*
 * The "hit" message overlay of a race (0x800ABF58..0x800AC884), one unit:
 * HitMessageOverlay_Show / _FrameUpdate / _Destroy / _Init and the two
 * counters it fades with, clFloatCounter : clCounterInterface (the
 * FlowFaderF / FlowFader of game/FlowScene.h). Both destructors are inline,
 * so their tables, records and names are weak/local data of this unit; the
 * other units that use the counters only reference them.
 *
 * Built with -inline deferred, the functions are generated in reverse source
 * order, which is why the source runs Init, Destroy, FrameUpdate, Show. That
 * gives the data order (clCounterInterface's table first) and ~clFloatCounter
 * inlining ~clCounterInterface's body as in the target, but the generated
 * .text order is Show, FrameUpdate, ~ResCtrl, Destroy, ~clFloatCounter, Init,
 * ~clCounterInterface. FAKEMATCH: tools/text_order.json moves
 * ~clFloatCounter after Init (tools/reorder_text.py, docs/matching_rules.md
 * §0 2026-12-01); the bytes of every function are the compiler's.
 */
#include "game/types/LineTable.h"

typedef struct HitKart {
    unsigned char pad0[0x1F4];
    int lineSet;
    int character;
    unsigned char pad1FC[0x2D0 - 0x1FC];
    unsigned char state;
} HitKart;

extern "C" {
extern void MemoryManager_TimedFree(void *p);
extern void *Alloc(unsigned long size);
}

class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short from;
    short to;
    clCounterInterface() : from(0), to(0) {}
};

extern "C" const float lbl_806D4E90; /* 0.0 */

class clFloatCounter : public clCounterInterface {
public:
    float t;
    float value;
    float speed;
    clFloatCounter() : t(lbl_806D4E90), value(lbl_806D4E90), speed(lbl_806D4E90) {}
    virtual ~clFloatCounter() {}
};

/* Sprite draw request (ResCtrl_Init / dtor_80082960). */
struct ResCtrl {
    ResCtrl();
    ~ResCtrl() {}
    int resId;
    int field4;
    int mode;
    int fieldc;
    unsigned char flag;
    unsigned char pad11[3];
    float x;
    float y;
    float z;
    float width;
    float height;
    float rot;
    float scaleX;
    float scaleY;
    unsigned int colors[4];
    unsigned char flipX;
    unsigned char flipY;
    unsigned char pad46[2];
    int tail[4];
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetScaleXY(float sx, float sy) {
        scaleX = sx;
        scaleY = sy;
    }
    void SetScale(float s) {
        scaleX = s;
        scaleY = s;
    }
    void SetColor(unsigned int col) {
        colors[0] = col;
        colors[1] = col;
        colors[2] = col;
        colors[3] = col;
    }
};

extern "C" {
/* Sound effect per character, the frame-update scale per line kind and the
 * generic voice lines. */
extern const int HitMessageOverlay_Show_rodata_80328B98[11] = {
    235, 256, 277, 298, 319, 341, 362, 383,
    404, 425, 446
};
extern const float HitMessageOverlay_FrameUpdate_rodata_80328BC4[3] = {
    1.3f, 1.0f, 1.0f
};
extern const LineTable HitMessageOverlay_Show_rodata_80328BD0 = {
    { 11008, 11009, 11010, 11011 }
};

unsigned char lbl_806CF270 = 1;
int HitMessageOverlay_data_806CF274 = -1;
int HitMessageOverlay_data_806CF278 = -1;

extern unsigned char HitMessageOverlay_bss_806D1478;
extern int HitMessageOverlay_bss_806D147C;
extern int HitMessageOverlay_bss_806D1480;
extern float HitMessageOverlay_bss_806D1484;
extern float HitMessageOverlay_bss_806D1488;
extern clFloatCounter *HitMessageOverlay_bss_806D148C;
extern clFloatCounter *HitMessageOverlay_bss_806D1490;
extern int HitMessageOverlay_bss_806D1494;
extern int HitMessageOverlay_bss_806D1498;
extern int g_gameMode;
extern unsigned char g_namCamFlag;

extern const float lbl_806D4E94; /* 1.0 */
extern const float lbl_806D4E98; /* 140.0 */
extern const float lbl_806D4E9C;
extern const float lbl_806D4EA0;
extern const float lbl_806D4EA4;
extern const float lbl_806D4EA8;
extern const float lbl_806D4EAC;
extern const float lbl_806D4EB0;
extern const float lbl_806D4EB4;
extern const float lbl_806D4EB8;
extern const float lbl_806D4EBC;
extern const float lbl_806D4EC0;
extern const float lbl_806D4EC4;
extern const float lbl_806D4EC8;
extern const float lbl_806D4ECC;
extern const float lbl_806D4ED0;
extern const float lbl_806D4ED4;
extern const float lbl_806D4ED8;
extern const float lbl_806D4EDC;
extern const float lbl_806D4EE0; /* 0.2 */

extern int SoundMgr_PlaySE(int se);
extern int fn_80231BD4(int set, int character, int alt);
extern int fn_80231B94(int set);
extern unsigned char fn_80231B74(int line);
extern unsigned char fn_80231644(int *outVoice, int *outLine, int *outExtra, int set, int character);
#include "game/types/tween_set_order.h"
void fn_8020A734(clFloatCounter *t, int frames, float from, float to);
float fn_8020A6CC(clFloatCounter *t);
void fn_80121E10(ResCtrl *c);
void fn_8011FAFC(ResCtrl *c, int layer);
extern void PreloadResource(int id);
extern void fn_80120A08(int);
}

extern "C" int HitMessageOverlay_Init(void)
{
    if (HitMessageOverlay_bss_806D1478 == 1) {
        return 0;
    }
    lbl_806CF270 = 1;
    HitMessageOverlay_bss_806D1478 = 1;
    HitMessageOverlay_data_806CF274 = -1;
    HitMessageOverlay_data_806CF278 = -1;
    HitMessageOverlay_bss_806D147C = 0;
    HitMessageOverlay_bss_806D1480 = 0;
    HitMessageOverlay_bss_806D1484 = lbl_806D4E90;
    HitMessageOverlay_bss_806D1488 = lbl_806D4EE0;
    HitMessageOverlay_bss_806D148C = new clFloatCounter;
    HitMessageOverlay_bss_806D1490 = new clFloatCounter;
    PreloadResource(0xC6C);
    PreloadResource(0xC6D);
    PreloadResource(0xC6E);
    return 1;
}


extern "C" int HitMessageOverlay_Destroy(void)
{
    if (HitMessageOverlay_bss_806D1478 == 0) {
        return 0;
    }
    delete HitMessageOverlay_bss_806D1490;
    delete HitMessageOverlay_bss_806D148C;
    HitMessageOverlay_bss_806D1490 = 0;
    HitMessageOverlay_bss_806D148C = 0;
    HitMessageOverlay_bss_806D1478 = 0;
    fn_80120A08(0xC6C);
    fn_80120A08(0xC6D);
    fn_80120A08(0xC6E);
    return 1;
}


static inline void Tween_Tick(clFloatCounter *t)
{
    short lim;
    t->to++;
    lim = t->from;
    if (t->to >= lim) {
        t->to = lim;
    }
}

extern "C" int HitMessageOverlay_FrameUpdate(void)
{
    ResCtrl c;
    float off;

    if (!lbl_806CF270) {
        return 0;
    }
    if (!HitMessageOverlay_bss_806D1478) {
        return 0;
    }
    if (HitMessageOverlay_data_806CF274 == -1) {
        return 0;
    }

    HitMessageOverlay_bss_806D147C++;
    Tween_Tick(HitMessageOverlay_bss_806D148C);
    if (HitMessageOverlay_bss_806D147C == 0xA6) {
        fn_8020A734(HitMessageOverlay_bss_806D148C, 0x10, lbl_806D4E90, lbl_806D4E98);
    }
    if (HitMessageOverlay_bss_806D147C == 0xB6) {
        HitMessageOverlay_data_806CF274 = -1;
    }

    HitMessageOverlay_bss_806D1484 += HitMessageOverlay_bss_806D1488;
    if (HitMessageOverlay_bss_806D1488 > lbl_806D4E90) {
        if (HitMessageOverlay_bss_806D1484 > lbl_806D4E9C) {
            HitMessageOverlay_bss_806D1488 = lbl_806D4EA0;
        }
    } else if (HitMessageOverlay_bss_806D1484 < lbl_806D4EA4) {
        HitMessageOverlay_bss_806D1488 = lbl_806D4E94;
    }

    Tween_Tick(HitMessageOverlay_bss_806D1490);
    HitMessageOverlay_bss_806D1480 = (HitMessageOverlay_bss_806D1480 + 1) % 20;
    if (HitMessageOverlay_bss_806D1480 == 0) {
        fn_8020A734(HitMessageOverlay_bss_806D1490, 10, lbl_806D4E90, lbl_806D4E94);
    } else if (HitMessageOverlay_bss_806D1480 == 10) {
        fn_8020A734(HitMessageOverlay_bss_806D1490, 10, lbl_806D4E94, lbl_806D4E90);
    }

    if (HitMessageOverlay_data_806CF274 == -1) {
        return 0;
    }

    fn_80121E10(&c);
    c.resId = 0xC6E;
    c.tail[0] = 1;
    c.tail[1] = 4;
    c.tail[2] = 1;
    c.Show(lbl_806D4EB0, lbl_806D4EA8 + (lbl_806D4EAC - fn_8020A6CC(HitMessageOverlay_bss_806D148C)), lbl_806D4E94);
    c.SetScaleXY(lbl_806D4EB4, lbl_806D4EB8);
    c.rot = lbl_806D4EBC * HitMessageOverlay_bss_806D1484;
    fn_8011FAFC(&c, 4);

    if (HitMessageOverlay_data_806CF278 != -1) {
        fn_80121E10(&c);
        c.resId = HitMessageOverlay_data_806CF278;
        c.Show(lbl_806D4EB0, lbl_806D4EA8 + (lbl_806D4EAC - fn_8020A6CC(HitMessageOverlay_bss_806D148C)), lbl_806D4E94);
        c.SetScaleXY(lbl_806D4EC0, lbl_806D4EC4);
        c.rot = lbl_806D4EBC * HitMessageOverlay_bss_806D1484;
        fn_8011FAFC(&c, 4);
    }

    if (HitMessageOverlay_bss_806D1494 != -1) {
        fn_80121E10(&c);
        c.resId = HitMessageOverlay_bss_806D1494;
        c.Show(lbl_806D4EB0, lbl_806D4EA8 + (lbl_806D4EAC - fn_8020A6CC(HitMessageOverlay_bss_806D148C)), lbl_806D4E94);
        c.scaleY = c.scaleX = lbl_806D4EC8;
        c.rot = lbl_806D4EBC * HitMessageOverlay_bss_806D1484;
        fn_8011FAFC(&c, 4);
    }

    if (HitMessageOverlay_data_806CF274 != -1) {
        fn_80121E10(&c);
        off = lbl_806D4E90;
        c.resId = HitMessageOverlay_data_806CF274;
        if (HitMessageOverlay_bss_806D1498 == 1) {
            off = lbl_806D4ECC;
        }
        c.Show(lbl_806D4EB0, off + (lbl_806D4EA8 + (lbl_806D4EAC - fn_8020A6CC(HitMessageOverlay_bss_806D148C))), lbl_806D4E94);
        c.SetScale(HitMessageOverlay_FrameUpdate_rodata_80328BC4[HitMessageOverlay_bss_806D1498]);
        c.rot = lbl_806D4EBC * HitMessageOverlay_bss_806D1484;
        fn_8011FAFC(&c, 4);
    }

    {
        float blink = fn_8020A6CC(HitMessageOverlay_bss_806D1490);
        unsigned int col = (unsigned int)(lbl_806D4ED0 * blink) | 0xFFFFFF00;
        fn_80121E10(&c);
        c.resId = 0xC6C;
        c.Show(lbl_806D4EB0, lbl_806D4ED4 + (lbl_806D4EAC - fn_8020A6CC(HitMessageOverlay_bss_806D148C)), lbl_806D4E94);
        c.SetScale(lbl_806D4EDC * blink + lbl_806D4ED8);
        c.SetColor(col);
        fn_8011FAFC(&c, 4);
    }
    return 1;
}


extern "C" int HitMessageOverlay_Show(HitKart *src, HitKart *dst, unsigned char playSe)
{
    int line;
    LineTable voices;
    int set;

    if (src == 0 || dst == 0) {
        return 0;
    }
    if (HitMessageOverlay_bss_806D1478 == 0) {
        return 0;
    }
    if (dst->state == 0) {
        return 0;
    }
    if (src->state == 1) {
        return 0;
    }
    if (playSe == 1) {
        SoundMgr_PlaySE(HitMessageOverlay_Show_rodata_80328B98[src->character]);
    }
    line = -1;
    voices = HitMessageOverlay_Show_rodata_80328BD0;
    set = src->lineSet;
    if (g_gameMode == 0) {
        if (set != 6 && g_namCamFlag == 1) {
            line = fn_80231BD4(set, src->character, 1);
            HitMessageOverlay_data_806CF278 = voices.lines[set];
            HitMessageOverlay_bss_806D1494 = fn_80231B94(set);
            HitMessageOverlay_bss_806D1498 = (fn_80231B74(line) == 1 ? 1 : 0) + 1;
        } else {
            line = fn_80231BD4(6, src->character, 1);
            HitMessageOverlay_data_806CF278 = -1;
            HitMessageOverlay_bss_806D1494 = -1;
            HitMessageOverlay_bss_806D1498 = 0;
        }
    }
    if (g_gameMode == 2) {
        if (set != 6) {
            if (fn_80231644(&HitMessageOverlay_data_806CF278, &line, &HitMessageOverlay_bss_806D1494, set, src->character) == 0) {
                line = fn_80231BD4(6, src->character, 0);
                HitMessageOverlay_bss_806D1494 = fn_80231B94(src->lineSet);
                HitMessageOverlay_bss_806D1498 = 0;
            } else {
                HitMessageOverlay_bss_806D1498 = (fn_80231B74(line) == 1 ? 1 : 0) + 1;
            }
        } else {
            line = fn_80231BD4(6, src->character, 1);
            HitMessageOverlay_data_806CF278 = -1;
            HitMessageOverlay_bss_806D1494 = -1;
            HitMessageOverlay_bss_806D1498 = 0;
        }
    }
    HitMessageOverlay_data_806CF274 = line;
    HitMessageOverlay_bss_806D147C = 0;
    HitMessageOverlay_bss_806D1480 = 0;
    HitMessageOverlay_bss_806D1484 = lbl_806D4E90;
    HitMessageOverlay_bss_806D1488 = lbl_806D4E94;
    fn_8020A734(HitMessageOverlay_bss_806D148C, 0x10, lbl_806D4E98, lbl_806D4E90);
    fn_8020A734(HitMessageOverlay_bss_806D1490, 0xA, lbl_806D4E90, lbl_806D4E94);
    return 1;
}

