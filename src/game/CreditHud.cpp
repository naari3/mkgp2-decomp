/*
 * The credit counter HUD @ 0x80218B5C..0x80218F40: draw, update, the
 * active slot setter, destructor, constructor and the resource preload.
 */
#include "game/sprite/Sprite.h"
#include "game/GameIds.h"
#include "game/CreditHud.h"
#include "game/types/BackupData.h"
#include "game/SpriteHandle.h"
#include "game/CreditMgr.h"

/* The images of the counter's slots: the separator, the digits (n is
 * RES_CREDIT_DIGIT_0 + n), and the mark shown instead of the separator
 * while the coin acceptor does not answer. The constructor finds each slot
 * by the image it starts with. */
enum CreditHudImage {
    RES_CREDIT_SLASH = 0x1D62,
    RES_CREDIT_DIGIT_0 = 0x1D63,
    RES_CREDIT_UNAVAILABLE = 0x1D6D
};

void CreditHud::Draw() { sprite.p->Draw(); }

extern "C" {
int g_creditHudMode;
int g_creditHudSlot;
}

void CreditHud::Update() {
    unsigned int ok = CreditMgr_PollAcceptor();
    unsigned char free = 0;
    if (ok == 0) {
        *slash = RES_CREDIT_UNAVAILABLE;
        *coin10 = RES_BLANK;
        *coin1 = RES_BLANK;
        *per10 = RES_BLANK;
        *per1 = RES_BLANK;
    } else {
        int slot = g_creditHudSlot;
        if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCardBuy == 1) {
            free = 1;
        }
        if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCardRenew == 1) {
            free = 1;
        }
        if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCardRewrite == 1) {
            free = 1;
        }
        int coins = CreditMgr_GetCoinCount(0, -1);
        int per = CreditMgr_GetCoinsPerCredit(-1);
        if (free == 1) {
            per = 0;
        }
        *slash = RES_CREDIT_SLASH;
        *coin10 = (coins / 10) % 10 + RES_CREDIT_DIGIT_0;
        *coin1 = coins % 10 + RES_CREDIT_DIGIT_0;
        *per10 = (per / 10) % 10 + RES_CREDIT_DIGIT_0;
        *per1 = per % 10 + RES_CREDIT_DIGIT_0;
        if (*coin10 == RES_CREDIT_DIGIT_0) {
            *coin10 = RES_BLANK;
        }
        if (*per10 == RES_CREDIT_DIGIT_0) {
            *per10 = *per1;
            *per1 = RES_BLANK;
        }
    }
    sprite.p->AdvanceAnim(0.0165f);
}

extern "C" void CreditHud_SetActiveSlot(int slot) { g_creditHudSlot = slot; }

CreditHud::~CreditHud() { ReleaseResource(0x46); }

CreditHud::CreditHud(int mode) : sprite(new Sprite(0x17E, 1, 0)) {
    sprite.p->layer = 7;
    sprite.p->SetPos(560.0f, 453.0f);
    coin10 = sprite.p->FindParam(RES_CREDIT_DIGIT_0);
    coin1 = sprite.p->FindParam(RES_CREDIT_DIGIT_0 + 1);
    per10 = sprite.p->FindParam(RES_CREDIT_DIGIT_0 + 2);
    per1 = sprite.p->FindParam(RES_CREDIT_DIGIT_0 + 3);
    slash = sprite.p->FindParam(RES_CREDIT_SLASH);
    int m = mode;
    if (m <= -1 || m >= 4) {
        m = 0;
    }
    g_creditHudMode = m;
    Update();
}

extern "C" void CreditHud_Load(void) { PreloadResource(70); }
