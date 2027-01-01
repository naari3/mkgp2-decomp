/*
 * The credit counter HUD: draw, update, the active slot setter, destructor,
 * constructor and the resource preload.
 */
#include "game/SpriteAnimIds.h"
#include "game/GameIds.h"
#include "game/CreditHud.h"
#include "game/types/BackupData.h"
#include "game/SpriteHandle.h"
#include "game/CreditMgr.h"

/* "CREDIT(S)" of credit.tpl, loaded and released with the counter. The
 * counter's own sprite (tab_credit.bin) has only RES_CREDITS and the digits
 * (tpl2_sp_credit.tpl), so it never draws this one. */
enum { RES_CREDIT_LABEL = 0x46 };

extern "C" {
int g_creditHudMode;
int g_creditHudSlot;
}

void CreditHud_Load(void) { PreloadResource(RES_CREDIT_LABEL); }

CreditHud::CreditHud(int mode) : sprite(new Sprite(SPR_TAB_CREDIT)) {
    sprite->layer = 7;
    sprite->SetPos(560.0f, 453.0f);
    coin10 = sprite->FindParam(RES_CREDITS_DIGIT_0);
    coin1 = sprite->FindParam(RES_CREDITS_DIGIT_1);
    per10 = sprite->FindParam(RES_CREDITS_DIGIT_2);
    per1 = sprite->FindParam(RES_CREDITS_DIGIT_3);
    label = sprite->FindParam(RES_CREDITS);
    int m = mode;
    if (m <= -1 || m >= 4) {
        m = 0;
    }
    g_creditHudMode = m;
    Update();
}

CreditHud::~CreditHud() { ReleaseResource(RES_CREDIT_LABEL); }

void CreditHud_SetActiveSlot(int slot) { g_creditHudSlot = slot; }

/* The "coins / coins per credit" readout. The price shows 0 when the card
 * action of the active slot (buy, renew, rewrite) is set free in the
 * operator settings; leading zeros are blanked (a one-digit price moves
 * left). In free play it shows "FREE PLAY". */
void CreditHud::Update() {
    unsigned int paid = CreditMgr_IsPaidPlay();
    unsigned char free = 0;
    if (paid == 0) {
        *label = RES_CREDITS_FREE_PLAY;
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
        int per = CreditMgr_GetCoinsPerStart(-1);
        if (free == 1) {
            per = 0;
        }
        *label = RES_CREDITS;
        *coin10 = (coins / 10) % 10 + RES_CREDITS_DIGIT_0;
        *coin1 = coins % 10 + RES_CREDITS_DIGIT_0;
        *per10 = (per / 10) % 10 + RES_CREDITS_DIGIT_0;
        *per1 = per % 10 + RES_CREDITS_DIGIT_0;
        if (*coin10 == RES_CREDITS_DIGIT_0) {
            *coin10 = RES_BLANK;
        }
        if (*per10 == RES_CREDITS_DIGIT_0) {
            *per10 = *per1;
            *per1 = RES_BLANK;
        }
    }
    sprite->AdvanceAnim(0.0165f);
}

void CreditHud::Draw() { sprite->Draw(); }
