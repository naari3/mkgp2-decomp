/*
 * Super star panel @ 0x802506F8..0x80250F34 (vtable __vt__9clRubStar).
 *
 * Watches the kart slots for a kart under the super star (ITEMFX_SUPER_STAR)
 * and shows its driver's name (or character name) with two sprites. OnItem
 * hides the panel while the local kart holds a time bomb or a handle or
 * dizzy germ (items 0x2E..0x31), until the timer runs out or the germ no
 * longer sticks (ITEMFX_KIN_STUCK); the debug prints call this "Super Star
 * Stop" and "Restart".
 *
 * Built with -inline deferred: the functions are in the reverse of their
 * .text order. The unit's .rodata starts with the speed table of
 * game/speed_curves.h; Refresh reaches its messages and the "no name" buffer
 * through that section's base.
 */
/* The counters' destructors are inline here: the unit writes weak tables
 * for clCounterInterface and clFloatCounter, which the linker drops; their
 * names stay at the end of .rodata (0x803F1048). */
#include "game/types/bitfields.h"
#include "game/GameIds.h"
#include "game/TextRenderer_Draw.h"

#include "game/FlowScene.h"
#include "game/types/Vec2.h"
#include "game/types/PcbLinkSlot.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"


extern "C" {
/* MSL <wchar.h>, which game units do not see. */
unsigned short *wcsncpy(unsigned short *dst, const unsigned short *src, unsigned long n);
#include "game/SpriteHandle.h"
#include "game/Debug.h"
}

#include "game/speed_curves.h"
#include "game/unused_zero.h"

/* Character names (kana, then upper-case romaji), indexed by character id. */
extern "C" {
const char *g_alertPanelKanaNames[13] = {
    "マリオ", "ルイージ", "ワリオ", "ピーチ",
    "クッパ", "キノピオ", "ドンキー", "ヨッシー",
    "パックマン", "ミズパック", "アカベイ",
    "ワルイージ", "まめっち"
};
const char *g_alertPanelRomanNames[13] = {
    "ＭＡＲＩＯ", "ＬＵＩＧＩ", "ＷＡＲＩＯ",
    "ＰＥＡＣＨ", "ＫＩＮＧ", "ＴＯＡＤ", "ＤＫ",
    "ＹＯＳＨＩ", "ＰＡＣ", "Ｍｓ．Ｐ", "ＲＥＤ",
    "ＷＡＬＵ", "ＭＡＭＥ"
};
}

static const Vec2 sOffsets[4] = { { 0.0f, 0.0f }, { -74.0f, -14.0f }, { -54.0f, -10.0f }, { 44.0f, -10.0f } };
static const Vec2 sBase = { 320.0f, 118.0f };

#include "game/types/SpriteBox.h"
#include "game/types/TextManager.h"
#include "game/clGame.h"
#include "game/types/RaceContextSlot.h"


#include "game/types/clRubStar.h"

clRubStar::clRubStar()
    : active(0), hold(0), hidden(1), fader(new clFloatCounter), text(0), kart(0), timer(0), item(-1) {
    ResCtrl rc;
    rc.resId = RES_BLANK;
    rc.Show(sBase.x + sOffsets[0].x, sBase.y + sOffsets[0].y, 1.0f);
    sprites[0] = new SpriteBox(&rc, 4);
    sprites[0]->SetActive(0);
    rc.Clear();
    rc.resId = RES_BLANK;
    rc.Show(sBase.x + sOffsets[1].x, sBase.y + sOffsets[1].y, 1.0f);
    sprites[1] = new SpriteBox(&rc, 4);
    sprites[1]->SetActive(0);
    text = new TextManager;
    text->SetTexture("");
    text->SetPos(sBase.x + sOffsets[2].x, sBase.y + sOffsets[2].y);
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

static void StarRestart(clRubStar *self);

/* The "super star" alert is put on hold while the player carries a
 * bump-to-pass item, and comes back when the hold times out (154 frames) or
 * the item is gone. */
void clRubStar::OnItem(int id, KartDriver *k) {
    if (k) {
        KartDriver *pl = g_playerRenderObj;
        if (pl == k) {
            int old = item;
            item = id;
            if (id == ITEM_JIGEN_BAKUDAN_SMALL || id == ITEM_JIGEN_BAKUDAN_BIG || id == ITEM_HANDLE_KIN ||
                id == ITEM_MEMAI_KIN) {
                if (old != item) {
                    if (timer == 0) {
                        timer = 0x9A;
                    }
                    hold = 1;
                    fader->Set(0.0f, 0.0f, 10);
                    DebugPrintf("Super Star Stop\n");
                }
                return;
            }
        }
        if (hold == 1) {
            if (timer == 0) {
                StarRestart(this);
            }
            if (pl) {
                if (!pl->itemBus->HasFlag(ITEMFX_KIN_STUCK)) {
                    StarRestart(this);
                }
            }
        }
    }
}

/* A plain static function, defined after OnItem: under -inline deferred it is
 * generated before OnItem and its string pools in front of "Stop". */
static void StarRestart(clRubStar *self) {
    self->hold = 0;
    self->kart = 0;
    DebugPrintf("Super Star Restart\n");
}

/* Fades the alert in and out and draws the name; hidden while on hold. */
void clRubStar::Update() {
    unsigned char vis = 1;
    Refresh();
    fader->Step();
    if (fader->Value() <= 0.0f && fader->Done()) {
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
        unsigned char alpha = 255.0f * fader->Value();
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

/* Finds a kart with the super star and shows its alert: the live window,
 * the cabinet slot picture for a kart of this group, and the card name (or
 * the character's name). Fades out when no kart has the star any more.
 * Note: wcsncpy copies up to 12 characters into the 6-character name. */
void clRubStar::Refresh() {
    unsigned char found = 0;
    KartDriver *k;
    int i;
    for (i = 0; i < 6; i++) {
        k = RaceSlot_GetDriverPtr(i);
        if (k && k->itemBus->HasFlag(ITEMFX_SUPER_STAR) == 1) {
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
            f = fader.get();
            f->Set(f->Value(), 0.0f, 10);
            DebugPrintf("Super Star End\n");
        }
    } else if (hold != 1 && kart != k) {
        int slot;
        unsigned char local;
        const char *tex;
        kart = k;
        active = 1;
        hold = 0;
        hidden = 0;
        local = 0;
        slot = kart->slot;
        if (slot != RACESLOT_CPU_KART) {
            int role = PcbSlot_GetByIndex(slot)->hdr.bytes.head.role;
            if (role == g_localPcbRole) {
                local = 1;
            }
        }
        {
            int chr = kart->chara;
            tex = isEnglishVersion() == 0 ? g_alertPanelKanaNames[chr] : g_alertPanelRomanNames[chr];
        }
        unsigned short name[6] = {0xFFFF, 0, 0, 0, 0, 0};
        if (local) {
            PcbLinkSlot *p = PcbSlot_GetByIndex(slot);
            if (p->hdr.bytes.status.cardUse) {
                wcsncpy(name, p->info.name, 0xC);
            }
        }
        sprites[0]->SetResource(RES_CP_LIVE_WINDOW);
        if (local == 1) {
            sprites[1]->SetResource(RES_CP_LIVE_SLOT_1 + slot);
        } else {
            sprites[1]->SetResource(RES_BLANK);
        }
        if (name[0] != 0xFFFF) {
            text->SetTextureW(name);
        } else {
            text->SetTexture(tex);
        }
        fader->Set(0.0f, 1.0f, 10);
        DebugPrintf("Super Star Start!!\n");
    }
}
