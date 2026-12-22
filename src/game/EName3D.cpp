/*
 * 0x802300CC..0x80230644: clEName3D, the driver name plate shown with a
 * rival's face icon, and clENo3D, the player-number badge next to it.
 * Owns .rodata 0x803DAE88..0x803DAF98, the name table plus both vtables in
 * .data 0x804EE1C8..0x804EE248 and .sdata2 0x806DB680..0x806DB6DC: the short
 * names (-rostr), the badge offsets, the float pool and the "clENo3D" RTTI
 * name. Built with -inline deferred, so clENo3D comes first in the source.
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

extern "C" {
void *wcsncpy(unsigned short *dst, const unsigned short *src, unsigned long n);
void TexMgr_SetTexture(void *tex, const char *name, ...);
void TexMgr_SetTextureW(void *tex, const unsigned short *name, ...);
void TexMgr_SetAlign(void *tex, int on);
void TexMgr_SetMode(void *tex, int on);
void TexMgr_ApplyAlign(void *tex);
void TexMgr_Apply(void *tex);
void *TextRenderer_GetInstance(void);
void CardName_ReleaseTexture(void);
void TexMgr_SetPosZ(void *tex, float x, float y, float z);
void TexMgr_SetScale(void *tex, float sx, float sy);
void TextRenderer_Draw(void *list, void *tex, int prio);
extern int g_gameMode;
extern int g_localPcbRole;
}

#include "game/ItemEffectBusPrivate.h"

#include "game/types/KartDriver.h"

#include "game/types/PcbLinkSlot.h"

#include "game/types/TextManager.h"


static const char *kNamesJ[13] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ", "クッパ", "キノピオ", "ドンキー",
    "ヨッシー", "パックマン", "ミズパック", "アカベイ", "ワルイージ", "まめっち",
};

static const char *kNamesE[13] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ", "ＰＥＡＣＨ", "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ",
    "ＹＯＳＨＩ", "ＰＡＣ", "Ｍｓ．Ｐ", "ＲＥＤ", "ＷＡＬＵ", "ＭＡＭＥ",
};

static const float kOffsetX[4] = {7.0f, 0.0f, 14.0f, 0.0f};

#include "game/types/Vec3c.h"

class clEName3D {
public:
    virtual ~clEName3D();
    KartDriver *kart;
    Vec3c pos;
    float scale;
    int prio;
    int big;
    TextManager *tex;
    void *list;

    clEName3D(KartDriver *k, int p);
    void Draw();
    void SetPos(const float *pos);
};


/*
 * clENo3D (0x80230400..0x80230644): the player-number badge drawn next to a
 * rival's face icon in network battle mode.
 */
static const float kBadgeOffsetX[2] = {-35.0f, -51.0f};

#include "game/types/ResCtrl.h"
#include "game/BootDispatcher.h"

void SpriteHandle_DrawOnce(ResCtrl *r, int prio);

/* Badge position; its empty inline dtor is the shared Vec3c_Dtor. */
struct ENo3DPos {
    float x, y, z;
    ~ENo3DPos() {}
};

class clENo3D {
public:
    virtual ~clENo3D();
    KartDriver *kart;
    ENo3DPos pos;
    float scale;
    int prio;
    unsigned char enabled;
    int resId;

    clENo3D(KartDriver *k, int p);
    void Draw();
    void SetPos(const float *pos);
    void Reset();
};

clENo3D::clENo3D(KartDriver *k, int p) {
    kart = k;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    scale = 1.0f;
    prio = p;
    enabled = 1;
    resId = -1;
    int slot = k->slot;
    if (slot != 6) {
        unsigned char *pcb = (unsigned char *)PcbSlot_GetByIndex(slot);
        if (((pcb[0] >> 4) & 7) == g_localPcbRole) {
            resId = slot + 0xC29;
        }
    }
    if (resId < 0) {
        enabled = 0;
    }
    if (g_gameMode != 2) {
        enabled = 0;
    }
}

clENo3D::~clENo3D() {}

void clENo3D::SetPos(const float *p) {
    pos.x = p[0];
    pos.y = p[1];
    pos.z = p[2];
}

void clENo3D::Draw() {
    if (enabled) {
        unsigned char hidden;
        if ((kart->itemBus->mask & 0x8000000000ULL) == 0) {
            hidden = 0;
        } else {
            hidden = 1;
        }
        if (hidden != 1) {
            float sc = scale;
            if (!(sc < 0.5f)) {
                float s = 1.5300002f * sc;
                float px = kBadgeOffsetX[0] * s + pos.x;
                float py = pos.y;
                s *= 0.5f;
                ResCtrl r;
                r.textMode = 1;
                r.resId = resId;
                r.Show(px, py, pos.z);
                r.SetScale(s);
                SpriteHandle_DrawOnce(&r, prio);
            }
        }
    }
}

void clENo3D::Reset() {}

/* clEName3D (0x802300CC..0x80230400). */
clEName3D::clEName3D(KartDriver *k, int p) {
    kart = k;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    scale = 1.0f;
    prio = p;
    big = 0;
    tex = new TextManager();
    list = TextRenderer_GetInstance();
    int chara = k->chara;
    const char *name;
    if (isJapanese() == 0) {
        name = kNamesJ[chara];
    } else {
        name = kNamesE[chara];
    }
    unsigned short wname[6] = {0xFFFF};
    if (k->slot != 6) {
        PcbLinkSlot *s = PcbSlot_GetByIndex(k->slot);
        if (s->hdr.bytes.head.role == g_localPcbRole && s->hdr.bytes.status.cardUse) {
            wcsncpy(wname, s->info.name, 12);
        }
    }
    if (wname[0] == 0xFFFF) {
        TexMgr_SetTexture(tex, name);
    } else {
        TexMgr_SetTextureW(tex, wname);
    }
    if (g_gameMode == 2) {
        big = 1;
    }
    if (big == 1) {
        TexMgr_SetAlign(tex, 0);
    } else {
        TexMgr_SetAlign(tex, 1);
    }
    TexMgr_SetAlign(tex, 1);
    TexMgr_SetMode(tex, 1);
    TexMgr_ApplyAlign(tex);
    TexMgr_Apply(tex);
}

clEName3D::~clEName3D() {
    delete tex;
    CardName_ReleaseTexture();
}

void clEName3D::SetPos(const float *v) {
    pos.x = v[0];
    pos.y = v[1];
    pos.z = v[2];
}

void clEName3D::Draw() {
    unsigned char hidden;
    float s = 1.5300002f * scale;
    if ((kart->itemBus->mask & 0x8000000000ULL) == 0) {
        hidden = 0;
    } else {
        hidden = 1;
    }
    if (hidden != 1 && !(scale < 0.5f)) {
        float px = s * kOffsetX[big * 2] + pos.x;
        s *= 0.875f;
        TexMgr_SetPosZ(tex, px, pos.y, pos.z);
        TexMgr_SetScale(tex, s, s);
        TextRenderer_Draw(list, tex, prio);
    }
}
