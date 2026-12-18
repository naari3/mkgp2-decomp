#include "game/types/bitfields.h"
/*
 * Kart alert panel @ 0x802506F8..0x80250F34 (vtable __vt__9clRubStar).
 *
 * Watches the kart slots for a kart carrying the 0x8000 state flag and
 * shows its driver's name (or character name) with two sprites; OnItem
 * keeps the panel up while the local kart holds items 0x2E..0x31.
 *
 * Built with -inline deferred: the functions are in the reverse of their
 * .text order. The unit's .rodata starts with the speed table of
 * game/speed_curves.h; Refresh reaches its messages and the "no name" buffer
 * through that section's base.
 */

#include "game/FlowScene.h"

#include "game/types/Vec2.h"

#include "game/types/NameBuf.h"
#include "game/types/PcbLinkSlot.h"

#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"


extern "C" {
/* The last four strings of this unit's .rodata (Restart, Stop and two class
 * names) are still autodata (rodata_803F1020.c): built from literals here,
 * Stop comes out before Restart and the class names are missing. */
extern const char lbl_803F1020[];
extern const char KartAlertPanel_rodata_803F1034[];
extern KartDriver *g_playerRenderObj;
extern int g_localPcbRole;
KartDriver *GetKartSlotKartVariant(int slot);
unsigned short *wcsncpy(unsigned short *dst, const unsigned short *src, unsigned long n);
int SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(int sprite);
void SpriteHandle_SetActiveFlag(int sprite, unsigned char active);
void SpriteHandle_RecomputeCull(int sprite);
void SpriteHandle_SetCornerAlpha(int sprite, int alpha);
void SpriteLayer_SetResource(int sprite, int id);
void ResCtrl_Clear(ResCtrl *ctrl);
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *fader, int frames, float from, float to);
float Tween_GetValue(clCounterInterface *fader);
void *TextRenderer_GetInstance(void);
void TextRenderer_Draw(void *a, TextManager *tm, int layer);
void TexMgr_SetTextureW(TextManager *tm, const unsigned short *text, ...);
void DebugPrintf(const char *fmt, ...);
}

#include "game/speed_curves.h"
static const float sUnusedZero[3] = { 0.0f, 0.0f, 0.0f };

/* Character names (kana, then upper-case romaji), indexed by character id. */
extern "C" {
const char *g_alertPanelKanaNames[13] = {
    "\203}\203\212\203I", "\203\213\203C\201[\203W", "\203\217\203\212\203I", "\203s\201[\203`",
    "\203N\203b\203p", "\203L\203m\203s\203I", "\203h\203\223\203L\201[", "\203\210\203b\203V\201[",
    "\203p\203b\203N\203}\203\223", "\203~\203Y\203p\203b\203N", "\203A\203J\203x\203C",
    "\203\217\203\213\203C\201[\203W", "\202\334\202\337\202\301\202\277"
};
const char *g_alertPanelRomanNames[13] = {
    "\202l\202`\202q\202h\202n", "\202k\202t\202h\202f\202h", "\202v\202`\202q\202h\202n",
    "\202o\202d\202`\202b\202g", "\202j\202h\202m\202f", "\202s\202n\202`\202c", "\202c\202j",
    "\202x\202n\202r\202g\202h", "\202o\202`\202b", "\202l\202\223\201D\202o", "\202q\202d\202c",
    "\202v\202`\202k\202t", "\202l\202`\202l\202d"
};
}

static const Vec2 sOffsets[4] = { { 0.0f, 0.0f }, { -74.0f, -14.0f }, { -54.0f, -10.0f }, { 44.0f, -10.0f } };
static const NameBuf sNoName = { { (int)0xFFFF0000, 0, 0 } };
static const Vec2 sBase = { 320.0f, 118.0f };

#include "game/types/SpriteBox.h"

#include "game/types/TextManager.h"
/* An included header sets TEXTMANAGER_EXTERN_DTOR; here the destructor is inlined. */
inline TextManager::~TextManager() {}

static inline bool HasFlag(KartDriver *k, unsigned long long mask) {
    return (k->itemBus->mask & mask) != 0;
}

static inline unsigned char TestFlag(KartDriver *k, unsigned long long mask) {
    unsigned char r;
    if ((k->itemBus->mask & mask) == 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

struct clRubStar {
    virtual ~clRubStar();
    unsigned char active;
    unsigned char hold;
    unsigned char hidden;
    VHolder<clFloatCounter> fader;
    SpriteBox *sprites[2];
    TextManager *text;
    KartDriver *kart;
    int timer;
    int item;
    clRubStar();
    void OnItem(int id, KartDriver *k);
    void Update();
    void Refresh();
};

clRubStar::clRubStar()
    : active(0), hold(0), hidden(1), fader(new clFloatCounter(0.0f)), text(0), kart(0),
      timer(0), item(-1) {
    ResCtrl rc;
    rc.resId = 0x1ECD;
    rc.Show(sBase.x + sOffsets[0].x, sBase.y + sOffsets[0].y, 1.0f);
    sprites[0] = new SpriteBox(&rc, 4);
    sprites[0]->SetActive(0);
    ResCtrl_Clear(&rc);
    rc.resId = 0x1ECD;
    rc.Show(sBase.x + sOffsets[1].x, sBase.y + sOffsets[1].y, 1.0f);
    sprites[1] = new SpriteBox(&rc, 4);
    sprites[1]->SetActive(0);
    text = new TextManager;
    TexMgr_SetTexture(text, "");
    TexMgr_SetPos(text, sBase.x + sOffsets[2].x, sBase.y + sOffsets[2].y);
}

clRubStar::~clRubStar() {
    for (int i = 0; i < 2; i++) {
        if (sprites[i]) {
            delete sprites[i];
            sprites[i] = 0;
        }
    }
    if (text) {
        delete text;
        text = 0;
    }
}

void clRubStar::OnItem(int id, KartDriver *k) {
    if (k) {
        KartDriver *pl = g_playerRenderObj;
        if (pl == k) {
            int old = item;
            item = id;
            if (id == 0x2E || id == 0x2F || id == 0x30 || id == 0x31) {
                if (old != item) {
                    if (timer == 0) {
                        timer = 0x9A;
                    }
                    hold = 1;
                    Tween_Set(fader.p, 10, 0.0f, 0.0f);
                    DebugPrintf(KartAlertPanel_rodata_803F1034);
                }
                return;
            }
        }
        if (hold == 1) {
            if (timer == 0) {
                hold = 0;
                kart = 0;
                DebugPrintf(lbl_803F1020);
            }
            if (pl) {
                if (!HasFlag(pl, 0x0800000000000000ULL)) {
                    hold = 0;
                    kart = 0;
                    DebugPrintf(lbl_803F1020);
                }
            }
        }
    }
}

void clRubStar::Update() {
    unsigned char vis = 1;
    Refresh();
    fader.p->Step();
    if (Tween_GetValue(fader.p) <= 0.0f && fader.p->Done()) {
        active = 0;
        hidden = 1;
    }
    if (hold == 1 || !active) {
        vis = 0;
    }
    if (timer != 0) {
        timer--;
    }
    {
        int alpha = 255.0f * Tween_GetValue(fader.p);
        int i;
        for (i = 0; i < 2; i++) {
            sprites[i]->SetAlpha(alpha);
            sprites[i]->SetActive(vis);
            sprites[i]->Cull();
        }
        text->color = 0xFFFFFF00 | (alpha & 0xFF);
        if (vis == 1) {
            TextRenderer_Draw(TextRenderer_GetInstance(), text, 4);
        }
    }
}

void clRubStar::Refresh() {
    unsigned char found = 0;
    KartDriver *k;
    int i;
    for (i = 0; i < 6; i++) {
        k = GetKartSlotKartVariant(i);
        if (k && TestFlag(k, 0x800000000000ULL) == 1) {
            found = 1;
            break;
        }
    }
    if (!found) {
        if (!hidden && active == 1) {
            clFloatCounter *f;
            hold = 0;
            hidden = 1;
            kart = 0;
            f = fader.p;
            Tween_Set(f, 10, Tween_GetValue(f), 0.0f);
            DebugPrintf("Super Star End\n");
        }
    } else if (hold != 1 && kart != k) {
        int slot;
        unsigned char local;
        const char *tex;
        NameBuf name;
        kart = k;
        active = 1;
        hold = 0;
        hidden = 0;
        local = 0;
        slot = kart->slot;
        if (slot != 6) {
            int role = PcbSlot_GetByIndex(slot)->hdr.bytes.head.role;
            if (role == g_localPcbRole) {
                local = 1;
            }
        }
        {
            int chr = kart->chara;
            tex = isJapanese() == 0 ? g_alertPanelKanaNames[chr] : g_alertPanelRomanNames[chr];
        }
        name = sNoName;
        if (local) {
            PcbLinkSlot *p = PcbSlot_GetByIndex(slot);
            if (p->hdr.bytes.status.cardUse) {
                wcsncpy((unsigned short *)&name, p->info.name, 0xC);
            }
        }
        sprites[0]->SetResource(0x14AB);
        if (local == 1) {
            sprites[1]->SetResource(0x14AC + slot);
        } else {
            sprites[1]->SetResource(0x1ECD);
        }
        if (*(unsigned short *)&name != 0xFFFF) {
            TexMgr_SetTextureW(text, (unsigned short *)&name);
        } else {
            TexMgr_SetTexture(text, tex);
        }
        Tween_Set(fader.p, 10, 0.0f, 1.0f);
        DebugPrintf("Super Star Start!!\n");
    }
}
