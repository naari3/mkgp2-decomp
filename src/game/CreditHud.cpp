/*
 * The credit counter HUD @ 0x80218B5C..0x80218F40: draw, update, the
 * active slot setter, destructor, constructor and the resource preload.
 */
#include "game/SpriteAnimIds.h"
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
    RES_CREDIT_UNAVAILABLE = 0x1D6D,
    /* "CREDIT(S)" of credit.tpl, loaded and released with the counter (the
     * slots above are of another atlas; not checked whether animation
     * 0x17E draws this one). */
    RES_CREDIT_LABEL = 0x46
};

extern "C" {
int g_creditHudMode;
int g_creditHudSlot;
}

extern "C" void CreditHud_Load(void) { PreloadResource(RES_CREDIT_LABEL); }

CreditHud::CreditHud(int mode) : sprite(new Sprite(SPR_TAB_CREDIT)) {
    sprite->layer = 7;
    sprite->SetPos(560.0f, 453.0f);
    coin10 = sprite->FindParam(RES_CREDIT_DIGIT_0);
    coin1 = sprite->FindParam(RES_CREDIT_DIGIT_0 + 1);
    per10 = sprite->FindParam(RES_CREDIT_DIGIT_0 + 2);
    per1 = sprite->FindParam(RES_CREDIT_DIGIT_0 + 3);
    slash = sprite->FindParam(RES_CREDIT_SLASH);
    int m = mode;
    if (m <= -1 || m >= 4) {
        m = 0;
    }
    g_creditHudMode = m;
    Update();
}

CreditHud::~CreditHud() { ReleaseResource(RES_CREDIT_LABEL); }

extern "C" void CreditHud_SetActiveSlot(int slot) { g_creditHudSlot = slot; }

/* The "coins / coins per credit" readout. The price shows 0 when the card
 * action of the active slot (buy, renew, rewrite) is set free in the
 * operator settings; leading zeros are blanked (a one-digit price moves
 * left). Without a coin acceptor it shows the "unavailable" picture. */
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
        if (g_creditHudSlot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCard.buy == 1) {
            free = 1;
        }
        if (g_creditHudSlot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCard.renew == 1) {
            free = 1;
        }
        if (g_creditHudSlot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCard.rewrite == 1) {
            free = 1;
        }
        int coins = CreditMgr_GetCoinCount(0);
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
    sprite->AdvanceAnim(0.0165f);
}

void CreditHud::Draw() { sprite->Draw(); }
