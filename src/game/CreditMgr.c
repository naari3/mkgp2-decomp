#define CREDITMGR_OWNER
#include "game/CreditMgr.h"
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * Credit manager: coin/credit banner, queries and acceptor polling,
 * 0x80081184..0x8008299C.
 */

#include "game/types/CoinCounters.h"



#include "triforce/coin_config.h"

#include "game/types/BackupData.h"
int g_creditQueriedSlot; /* last queried slot */
int g_creditActiveSlot; /* active slot */
unsigned char g_testModeActive; /* polling disabled */
unsigned char g_noCreditAtTitle;

unsigned int AmCoin_GetCreditString(int ch);
int AmCoin_StartGame(int ch, int kind);
unsigned int AmCoin_CanStart(int ch, int alt);
void AmCoin_GetStats(CoinCounters *out);
void AmCoin_GetSlots(CoinSlot *out);
void AmCoin_GetConfig(CoinConfig *out);
void PlayStats_IncCoinInserted(void);
void PlayStats_IncServiceCredit(void);
void PlayStats_PublishCoinCreditShadow(void);
#include "game/PlayStats.h"
void PlayStats_IncCardBuy(void);
void PlayStats_IncCardOut(void);
void PlayStats_IncFreeCardService(void);
int CreditMgr_GetCreditCount(int slot);

double fmod(double x, double y);

void CreditMgr_PollInsertAndPlay(unsigned char silent);
int CreditMgr_GetCoinCount(unsigned char noClamp);
int CreditMgr_GetCoinsPerCredit(int slot);

C_REGION_END
#pragma cplusplus on
#include "game/clsound/ClSound.h"

/* Sprite draw request (ResCtrl_Init / __dt__7ResCtrlFv). */
#define RESCTRL_EXTERN_DTOR
#include "game/types/ResCtrl.h"
#include "game/ResCtrlDtor.h"
#include "game/BootDispatcher.h"
#include "game/SpriteHandle.h"



static void DrawBannerSprite(int id, float x, float y, unsigned int color) {
    ResCtrl ctrl;
    ResCtrl_Clear(&ctrl);
    ctrl.resId = id;
    ctrl.Show(x, y, 1.0f);
    ctrl.SetColor(color);
    SpriteHandle_DrawOnce(&ctrl, 6);
}

/* Same body as CreditMgr_GetPlayState below. */
static int BannerPlayState(int slot) {
    int state = PLAYSTATE_CAN_START;
    unsigned int canStart;

    if (AmCoin_GetCreditString(0) != 0) {
        int game = 0;
        if (slot == CREDIT_SLOT_NEXT_RACE) {
            game = 1;
        }
        canStart = AmCoin_CanStart(0, game);
        if (canStart == 0) {
            state = PLAYSTATE_NO_COIN;
        }
        if (canStart == 1) {
            state = PLAYSTATE_PARTIAL;
        }
        if (canStart == 2) {
            state = PLAYSTATE_CAN_START;
        }
    } else {
        state = PLAYSTATE_FREE_PLAY;
    }
    return state;
}

/* Same body as CreditMgr_GetCoinCount(0) below. */
static int BannerCoinCount(void) {
    CoinConfig cfg;
    CoinSlot st[4];
    unsigned int ok;
    int n;

    ok = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (ok == 0) {
        return 99;
    }
    AmCoin_GetConfig(&cfg);
    if (cfg.coinMul[0] > 1) {
        n = st[0].credit;
    } else {
        n = st[0].coin + st[0].credit * st[0].perCredit;
    }
    if (n > 99) {
        n = 99;
    }
    return n;
}

extern "C" void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int frame) {
    static unsigned char sLatched = 0;
    static unsigned char sBlinkOn = 1;
    unsigned char showIdle = 0;
    int state;

    state = BannerPlayState(slot);
    if (state < PLAYSTATE_CAN_START) {
        if (CreditMgr_GetCreditCount(slot) <= 0) {
            showIdle = 1;
        }
    } else {
        showIdle = 1;
    }

    if (frame > 1) {
        if ((color & 0xFF) < 4) {
            if (sLatched == 0) {
                sLatched = 1;
                sBlinkOn = sBlinkOn != 1;
            }
        } else {
            sLatched = 0;
        }
    } else {
        sBlinkOn = 0;
        sLatched = 0;
    }

    if (isJapanese() == 0) {
        if (showIdle) {
            if (sBlinkOn) {
                DrawBannerSprite(frame + 0x1B54, 226.0f, 345.0f, color);
                DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x1B4E, 320.0f, 345.0f, color);
            }
            return;
        }
        int credits = CreditMgr_GetCreditCount(slot);
        int tens = credits / 10 + 0x1B54;
        int ones = credits % 10 + 0x1B54;
        if (g_backupData.coin == 0) {
            if (BannerCoinCount() == 0) {
                if (sBlinkOn) {
                    DrawBannerSprite(frame + 0x1B54, 226.0f, 345.0f, color);
                    DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
                } else {
                    DrawBannerSprite(0x1B4F, 215.0f, 345.0f, color);
                    if (tens != 0x1B54) {
                        DrawBannerSprite(tens, 275.0f, 345.0f, color);
                    }
                    DrawBannerSprite(ones, 291.0f, 345.0f, color);
                    DrawBannerSprite(0x1B51, 395.0f, 345.0f, color);
                }
            } else {
                DrawBannerSprite(0x1B4F, 189.0f, 345.0f, color);
                DrawBannerSprite(0x1B50, 265.0f, 345.0f, color);
                if (tens != 0x1B54) {
                    DrawBannerSprite(tens, 301.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 317.0f, 345.0f, color);
                DrawBannerSprite(0x1B51, 421.0f, 345.0f, color);
            }
        } else {
            if (BannerCoinCount() == 0) {
                if (sBlinkOn) {
                    DrawBannerSprite(frame + 0x1B54, 226.0f, 345.0f, color);
                    DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
                } else {
                    if (tens != 0x1B54) {
                        DrawBannerSprite(tens, 208.0f, 345.0f, color);
                    }
                    DrawBannerSprite(ones, 224.0f, 345.0f, color);
                    DrawBannerSprite(0x1B52, 347.0f, 345.0f, color);
                }
            } else {
                DrawBannerSprite(0x1B50, 199.0f, 345.0f, color);
                if (tens != 0x1B54) {
                    DrawBannerSprite(tens, 235.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 251.0f, 345.0f, color);
                DrawBannerSprite(0x1B52, 374.0f, 345.0f, color);
            }
        }
    } else {
        if (showIdle) {
            if (sBlinkOn) {
                DrawBannerSprite(frame + 0x3BA, 184.0f, 345.0f, color);
                DrawBannerSprite(0x3B9, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x3B5, 322.0f, 346.0f, color);
            }
            return;
        }
        int jpCredits = CreditMgr_GetCreditCount(slot);
        int jpTens = jpCredits / 10 + 0x3BA;
        int jpOnes = jpCredits % 10 + 0x3BA;
        if (BannerCoinCount() == 0) {
            if (sBlinkOn) {
                DrawBannerSprite(frame + 0x3BA, 184.0f, 345.0f, color);
                DrawBannerSprite(0x3B9, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x3B8, 269.0f, 346.0f, color);
                if (jpTens != 0x3BA) {
                    DrawBannerSprite(jpTens, 355.0f, 346.0f, color);
                }
                DrawBannerSprite(jpOnes, 371.0f, 346.0f, color);
                DrawBannerSprite(0x3B6, 421.0f, 346.0f, color);
            }
        } else {
            DrawBannerSprite(0x3B8, 237.0f, 346.0f, color);
            DrawBannerSprite(0x3B7, 344.0f, 346.0f, color);
            if (jpTens != 0x3BA) {
                DrawBannerSprite(jpTens, 388.0f, 346.0f, color);
            }
            DrawBannerSprite(jpOnes, 404.0f, 346.0f, color);
            DrawBannerSprite(0x3B6, 454.0f, 346.0f, color);
        }
    }
}

#pragma cplusplus reset
C_REGION_BEGIN

/* The rest of the unit is code-generated deferred: CW emits deferred
 * functions back to front, so they are written in reverse address order.
 * ~ResCtrl comes from game/ResCtrlDtor.h: with -sym on it is generated
 * first and placed after the unit's own functions, as in the target. */
#pragma defer_codegen on

int CreditMgr_ResetState(void) {
    g_noCreditAtTitle = 0;
    g_testModeActive = 0;
    g_creditActiveSlot = 0;
    g_creditQueriedSlot = 0;
    CreditMgr_PollInsertAndPlay(1);
    return 1;
}

/* CreditMgr_PollInsertAndPlay: what came in since the last poll. A coin
 * that completes a credit counts as a credit (the credit sound plays). */
enum InsertEvent {
    INSERT_NONE = 0,
    INSERT_COIN = 1,
    INSERT_CREDIT = 2
};

void CreditMgr_PollInsertAndPlay(unsigned char silent) {
    CoinCounters cnt;
    BackupData *cfg;
    int event = INSERT_NONE;
    unsigned char sound = 1;
    int coins;
    int per;

    if (g_testModeActive == 1) {
        return;
    }
    if (AmCoin_GetCreditString(0) == 0) {
        sound = 0;
    }
    cfg = &g_backupData;
    AmCoin_GetStats(&cnt);
    while (cfg->coinsSeen != cnt.totalCoins) {
        PlayStats_IncCoinInserted();
        event = INSERT_COIN;
        cfg->coinsSeen++;
    }
    while (cfg->creditsSeen != cnt.serviceCredits) {
        PlayStats_IncServiceCredit();
        event = INSERT_CREDIT;
        cfg->creditsSeen++;
    }
    if (silent) {
        return;
    }
    if (event == INSERT_COIN) {
        coins = CreditMgr_GetCoinCount(1);
        per = CreditMgr_GetCoinsPerCredit(g_creditQueriedSlot);
        if (per == -1) {
            event = INSERT_CREDIT;
        } else if (coins % per == 0) {
            event = INSERT_CREDIT;
        }
    }
    if (sound && event > INSERT_NONE) {
        if (event == INSERT_COIN) {
            SoundMgr_Play(1);
        } else if (event == INSERT_CREDIT) {
            SoundMgr_Play(2);
        }
    }
    if (event != INSERT_NONE) {
        PlayStats_PublishCoinCreditShadow();
    }
}

int CreditMgr_GetPlayState(int slot) {
    int state = PLAYSTATE_CAN_START;
    unsigned int canStart;

    if (AmCoin_GetCreditString(0) != 0) {
        int game = 0;
        if (slot == CREDIT_SLOT_NEXT_RACE) {
            game = 1;
        }
        canStart = AmCoin_CanStart(0, game);
        if (canStart == 0) {
            state = PLAYSTATE_NO_COIN;
        }
        if (canStart == 1) {
            state = PLAYSTATE_PARTIAL;
        }
        if (canStart == 2) {
            state = PLAYSTATE_CAN_START;
        }
    } else {
        state = PLAYSTATE_FREE_PLAY;
    }
    return state;
}

int CreditMgr_AcceptorIsAbsent(void) {
    return AmCoin_GetCreditString(0) == 0;
}

int CreditMgr_PollAcceptor(void) {
    return AmCoin_GetCreditString(0);
}

int CreditMgr_SetActiveSlot(int slot) {
    if (slot == g_creditActiveSlot) {
        return 0;
    }
    g_creditActiveSlot = slot;
    g_creditQueriedSlot = slot;
    return 1;
}

int CreditMgr_GetCreditCount(int slot) {
    CoinConfig cfg;
    CoinSlot st[4];
    unsigned int ok;
    int n;
    int count;
    int r;

    ok = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (ok == 0) {
        return -1;
    }
    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCardBuy == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCardRenew == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCardRewrite == 1) {
        return 0;
    }
    AmCoin_GetConfig(&cfg);
    if (slot == CREDIT_SLOT_ACTIVE) {
        slot = g_creditActiveSlot;
    }
    g_creditQueriedSlot = slot;
    if ((unsigned int)st[0].credit >= cfg.startCost[slot]) {
        return 0;
    }
    n = st[0].credit;
    count = 0;
    while (n < cfg.startCost[slot]) {
        n += cfg.coinMul[0];
        count++;
    }
    if (st[0].perCredit == 1) {
        if (fmod(count, cfg.coinsPerCredit) == 0.0) {
            r = count / cfg.coinsPerCredit;
        } else {
            r = count / cfg.coinsPerCredit + 1;
        }
    } else {
        r = st[0].perCredit * count - st[0].coin;
    }
    if (r > 99) {
        r = 99;
    }
    return r;
}

int CreditMgr_GetCoinsPerCredit(int slot) {
    CoinConfig cfg;
    CoinSlot st[4];
    unsigned int ok;
    int n;

    ok = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (ok == 0) {
        return -1;
    }
    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCardBuy == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCardRenew == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCardRewrite == 1) {
        return 0;
    }
    AmCoin_GetConfig(&cfg);
    if (slot == CREDIT_SLOT_ACTIVE) {
        slot = g_creditActiveSlot;
    }
    g_creditQueriedSlot = slot;
    if (cfg.coinMul[0] > 1) {
        n = cfg.startCost[slot];
    } else {
        n = st[0].perCredit * cfg.startCost[slot];
    }
    if (n > 99) {
        n = 99;
    }
    return n;
}

int CreditMgr_GetCoinCount(unsigned char noClamp) {
    CoinConfig cfg;
    CoinSlot st[4];
    unsigned int ok;
    int n;

    ok = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (ok == 0) {
        return 99;
    }
    AmCoin_GetConfig(&cfg);
    if (cfg.coinMul[0] > 1) {
        n = st[0].credit;
    } else {
        n = st[0].coin + st[0].credit * st[0].perCredit;
    }
    if (!noClamp && n > 99) {
        n = 99;
    }
    return n;
}

int CreditMgr_TryConfirmPlay(int slot) {
    int kind; /* AmCoin_StartGame's kind: the slot, 4 for any other */

    if (slot == CREDIT_SLOT_GAME) {
        kind = 0;
    } else if (slot == CREDIT_SLOT_NEXT_RACE) {
        kind = 1;
    } else if (slot == CREDIT_SLOT_CARD_BUY) {
        kind = 2;
    } else if (slot == CREDIT_SLOT_CARD_RENEW) {
        kind = 3;
    } else {
        kind = 4;
    }

    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCardBuy == 1) {
        PlayStats_IncCardBuy();
        PlayStats_IncCardOut();
        return 1;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCardRenew == 1) {
        PlayStats_IncCardOut();
        PlayStats_IncFreeCardService();
        return 1;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCardRewrite == 1) {
        PlayStats_IncCardRewrite();
        PlayStats_IncFreeCardService();
        return 1;
    }

    if (AmCoin_StartGame(0, kind) == 0) {
        return 0;
    }
    if (slot == CREDIT_SLOT_GAME) {
        PlayStats_IncPlayCount();
        PlayStats_BeginPlaySession();
    }
    if (slot == CREDIT_SLOT_NEXT_RACE) {
        PlayStats_IncPlayCount();
    }
    if (slot == CREDIT_SLOT_CARD_BUY) {
        PlayStats_IncCardBuy();
        PlayStats_IncCardOut();
    }
    if (slot == CREDIT_SLOT_CARD_RENEW) {
        PlayStats_IncCardOut();
        PlayStats_IncFreeCardService();
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE) {
        PlayStats_IncCardRewrite();
        PlayStats_IncFreeCardService();
    }
    return 1;
}
C_REGION_END
