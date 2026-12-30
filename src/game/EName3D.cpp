/*
 * clEName3D, the driver name plate shown with a rival's face icon, and
 * clENo3D, the player-number badge next to it. Owns .rodata
 * 0x803DAE88..0x803DAF98, the name table plus both vtables in .data
 * 0x804EE1C8..0x804EE248 and .sdata2 0x806DB680..0x806DB6DC: the short names
 * (-rostr), the badge offsets, the float pool and the "clENo3D" RTTI name.
 * Built with -inline deferred, so clENo3D comes first in the source. Each
 * class has an empty Update: clENo3D's lies between the two classes,
 * clEName3D's is defined last.
 */

#include "game/types/Vec2.h"
#include "game/types/RaceContextSlot.h"
#include "libc/wchar.h"
#include "game/GameIds.h"
#include "game/types/operator_new.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/TextManager.h"
#include "game/types/Vec3c.h"
#include "game/types/clEName3D.h"
#include "game/types/ResCtrl.h"
#include "game/BootDispatcher.h"
#include "game/SpriteHandle.h"
#include "game/clGame.h"
#include "game/TextRenderer_Draw.h"

static const char *kNamesJ[13] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ", "クッパ", "キノピオ", "ドンキー",
    "ヨッシー", "パックマン", "ミズパック", "アカベイ", "ワルイージ", "まめっち",
};

static const char *kNamesE[13] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ", "ＰＥＡＣＨ", "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ",
    "ＹＯＳＨＩ", "ＰＡＣ", "Ｍｓ．Ｐ", "ＲＥＤ", "ＷＡＬＵ", "ＭＡＭＥ",
};

/* The name's place from the face icon, alone and in a battle. */
static const Vec2 kOffset[2] = {{7.0f, 0.0f}, {14.0f, 0.0f}};

/* The badge's; only the first is used. */
static const float kBadgeOffsetX[2] = {-35.0f, -51.0f};

/* clENo3D: the player-number badge drawn next to a rival's face icon in
 * network battle mode. */
clENo3D::clENo3D(KartDriver *k, int p) {
    kart = k;
    pos.Set(0.0f, 0.0f, 0.0f);
    scale = 1.0f;
    prio = p;
    enabled = 1;
    resId = -1;
    int slot = k->slot;
    if (slot != RACESLOT_CPU_KART) {
        PcbLinkSlot *s = PcbSlot_GetByIndex(slot);
        if (s->hdr.bytes.head.role == g_localPcbRole) {
            resId = slot + RES_CP_RANK_BADGE_1;
        }
    }
    if (resId < 0) {
        enabled = 0;
    }
    if (g_gameMode != GAMEMODE_VS) {
        enabled = 0;
    }
}

clENo3D::~clENo3D() {}

void clENo3D::SetPos(const float *p) {
    pos.Set(p[0], p[1], p[2]);
}

/* Not drawn while the kart is invisible or the icon is drawn small (scale
 * under 0.5). */
void clENo3D::Draw() {
    if (enabled) {
        if (kart->itemBus->HasFlag(ITEMFX_INVISIBLE) != 1) {
            if (!(scale < 0.5f)) {
                float s = 1.5300002f * scale;
                float px = kBadgeOffsetX[0] * s + pos.x;
                float py = pos.y;
                s *= 0.5f;
                ResCtrl r;
                r.depthTest = 1;
                r.resId = resId;
                r.Show(px, py, pos.z);
                r.SetScale(s);
                r.DrawOnce(prio);
            }
        }
    }
}

void clENo3D::Update() {}

/* clEName3D. */
clEName3D::clEName3D(KartDriver *k, int p) {
    kart = k;
    pos.Set(0.0f, 0.0f, 0.0f);
    scale = 1.0f;
    prio = p;
    battle = 0;
    text = new TextManager();
    renderer = TextRenderer::GetInstance();
    int chara = k->chara;
    const char *name;
    if (isEnglishVersion() == 0) {
        name = kNamesJ[chara];
    } else {
        name = kNamesE[chara];
    }
    unsigned short wname[6] = {0xFFFF};
    if (k->slot != RACESLOT_CPU_KART) {
        PcbLinkSlot *s = PcbSlot_GetByIndex(k->slot);
        if (s->hdr.bytes.head.role == g_localPcbRole && s->hdr.bytes.status.cardUse) {
            wcsncpy(wname, s->info.name, 12);
        }
    }
    if (wname[0] == 0xFFFF) {
        text->SetTexture(name);
    } else {
        text->SetTextureW(wname);
    }
    if (g_gameMode == GAMEMODE_VS) {
        battle = 1;
    }
    if (battle == 1) {
        text->SetAlign(0);
    } else {
        text->SetAlign(1);
    }
    text->SetAlign(1); /* overrides the choice above; the binary makes all three calls */
    text->SetMode(1);
    text->ApplyAlign();
    TexMgr_Apply(text);
}

clEName3D::~clEName3D() {
    delete text;
    CardName_ReleaseTexture();
}

void clEName3D::SetPos(const float *v) {
    pos.Set(v[0], v[1], v[2]);
}

void clEName3D::Draw() {
    float s = 1.5300002f * scale;
    if (kart->itemBus->HasFlag(ITEMFX_INVISIBLE) != 1 && !(scale < 0.5f)) {
        float px = s * kOffset[battle].x + pos.x;
        s *= 0.875f;
        text->SetPosZ(px, pos.y, pos.z);
        text->SetScale(s, s);
        renderer->Draw(text, prio);
    }
}

/* clEName3D::Update; the last definition comes first. */
void clEName3D::Update() {}
