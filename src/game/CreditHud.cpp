/*
 * The credit counter HUD @ 0x80218B5C..0x80218F40: draw, update, the
 * active slot setter, destructor, constructor and the resource preload.
 */
#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
#include "game/types/BackupData.h"
#include "game/SpriteHandle.h"
#include "game/CreditMgr.h"

void CreditHud::Draw() {
    sprite.p->Draw();
}

extern "C" {
int g_creditHudMode;
int g_creditHudSlot;
unsigned int CreditMgr_PollAcceptor(void);
}

void CreditHud::Update() {
    unsigned int ok = CreditMgr_PollAcceptor();
    unsigned char free = 0;
    if (ok == 0) {
        *slash = 0x1D6D;
        *coin10 = 0x1ECD;
        *coin1 = 0x1ECD;
        *per10 = 0x1ECD;
        *per1 = 0x1ECD;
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
        *slash = 0x1D62;
        *coin10 = (coins / 10) % 10 + 0x1D63;
        *coin1 = coins % 10 + 0x1D63;
        *per10 = (per / 10) % 10 + 0x1D63;
        *per1 = per % 10 + 0x1D63;
        if (*coin10 == 0x1D63) {
            *coin10 = 0x1ECD;
        }
        if (*per10 == 0x1D63) {
            *per10 = *per1;
            *per1 = 0x1ECD;
        }
    }
    sprite.p->AdvanceAnim(0.0165f);
}

extern "C" void CreditHud_SetActiveSlot(int value) {
    g_creditHudSlot = value;
}


CreditHud::~CreditHud() {
    ReleaseResource(0x46);
}

CreditHud::CreditHud(int mode) : sprite(new Sprite(0x17E, 1, 0)) {
    sprite.p->layer = 7;
    sprite.p->SetPos(560.0f, 453.0f);
    coin10 = sprite.p->FindParam(0x1D63);
    coin1 = sprite.p->FindParam(0x1D64);
    per10 = sprite.p->FindParam(0x1D65);
    per1 = sprite.p->FindParam(0x1D66);
    slash = sprite.p->FindParam(0x1D62);
    int m = mode;
    if (m <= -1 || m >= 4) {
        m = 0;
    }
    g_creditHudMode = m;
    Update();
}


extern "C" void CreditHud_Load(void) {
    PreloadResource(70);
}
