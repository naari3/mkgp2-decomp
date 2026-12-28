/*
 * Credit manager: coin/credit banner, queries and acceptor polling,
 * 0x80081184..0x8008299C. -inline deferred: the functions are written in
 * reverse address order.
 */
#include "game/CreditMgr.h"

#include "game/types/CoinCounters.h"

#include "triforce/coin_config.h"

#include "game/types/BackupData.h"
#include "game/clsound/ClSound.h"
#include "game/types/ResCtrl.h"
#include "game/BootDispatcher.h"
#include "game/SpriteHandle.h"
#include "game/PlayStats.h"
#include "game/types/math_fns.h"
/* Defined at the end of the file: they follow the banner's statics. */
extern int g_creditActiveSlot;
extern int g_creditQueriedSlot;

extern "C" {
/* triforce/amcoin.h declares AmCoin_GetCreditString as char *(unsigned long) and the counters as CoinStats; this unit uses unsigned int (int) and its own counter views */
unsigned int AmCoin_GetCreditString(int ch);
int AmCoin_StartGame(unsigned long slot, unsigned long game);
unsigned long AmCoin_CanStart(unsigned long slot, unsigned long game);
void AmCoin_GetStats(CoinCounters *out);
void AmCoin_GetSlots(CoinSlot *out);
void AmCoin_GetConfig(CoinConfig *out);

}

/* Sprite draw request (ResCtrl). */

static void DrawBannerSprite(int id, float x, float y, unsigned int color);

extern "C" {
int CreditMgr_ResetState(int initialized) {
    g_creditReadyAtTitle = 0;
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

/* Counts coins and service credits that came in since the last poll into
 * the play statistics, and unless silent plays the coin sound (1) or, when
 * the coin completes a credit, the credit sound (2); nothing plays in free
 * play, nothing at all happens in test mode. */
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
        coins = CreditMgr_GetCoinCount(1, -1);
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

/* Whether the credit is enough to start (a game, or for
 * CREDIT_SLOT_NEXT_RACE the next race): NO_COIN, PARTIAL or CAN_START, or
 * FREE_PLAY. */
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

/* Free play: AmCoin_GetCreditString gives no credit string. */
bool CreditMgr_AcceptorIsAbsent() {
    return AmCoin_GetCreditString(0) == 0;
}

/* AmCoin_GetCreditString(0) as it is (0 in free play). */
int CreditMgr_PollAcceptor() {
    return AmCoin_GetCreditString(0);
}

/* The slot CREDIT_SLOT_ACTIVE stands for (1 when it changed). */
bool CreditMgr_SetActiveSlot(int slot) {
    if (slot == g_creditActiveSlot) {
        return 0;
    }
    g_creditActiveSlot = slot;
    g_creditQueriedSlot = slot;
    return 1;
}

/* The coins still needed to start (0 once the credit is enough or the card
 * service is free, -1 in free play, at most 99). */
int CreditMgr_GetCoinsNeeded(int slot) {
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
    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCard.buy == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCard.renew == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCard.rewrite == 1) {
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

/* The coins a start of slot costs (0 when the card service is free, -1 in
 * free play, at most 99). */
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
    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCard.buy == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCard.renew == 1) {
        return 0;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCard.rewrite == 1) {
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

/* The coins in the machine, credits counted as coins (99 in free play;
 * clamped to 99 unless noClamp). */
int CreditMgr_GetCoinCount(bool noClamp, int player) {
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

/* Pays for slot (a free card service pays nothing) and counts it in the
 * play statistics; 0 when AmCoin_StartGame refuses. */
bool CreditMgr_TryConfirmPlay(int slot) {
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

    if (slot == CREDIT_SLOT_CARD_BUY && g_backupData.freeCard.buy == 1) {
        PlayStats_IncCardBuy();
        PlayStats_IncCardOut();
        return 1;
    }
    if (slot == CREDIT_SLOT_CARD_RENEW && g_backupData.freeCard.renew == 1) {
        PlayStats_IncCardOut();
        PlayStats_IncFreeCardService();
        return 1;
    }
    if (slot == CREDIT_SLOT_CARD_REWRITE && g_backupData.freeCard.rewrite == 1) {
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

enum { RES_BANNER_JP_DIGIT_0 = 0x1B54, RES_BANNER_EN_DIGIT_0 = 0x3BA };
/* The coin banner of the attract screen, Japanese images 0x1B4E.. or English
 * ones 0x3B5..; the digits 0..9 start at the two RES_BANNER_*_DIGIT_0. joined is how many
 * linked cabinets have karts in (PcbSync_CountJoinedPcbsAdvancedKarts): with
 * two or more nothing is drawn and the blink only keeps time; otherwise the
 * blink alternates the joined count with the coins still needed, or with
 * one fixed image once no more coins are needed or a game can start. */
void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int joined) {
    static unsigned char sLatched = 0;
    static unsigned char sBlinkOn = 1;
    unsigned char showIdle = 0;
    int state;

    state = CreditMgr_GetPlayState(slot);
    if (state < PLAYSTATE_CAN_START) {
        if (CreditMgr_GetCoinsNeeded(slot) <= 0) {
            showIdle = 1;
        }
    } else {
        showIdle = 1;
    }

    if (joined > 1) {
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

    if (isEnglishVersion() == 0) {
        if (showIdle) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_BANNER_JP_DIGIT_0, 226.0f, 345.0f, color);
                DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x1B4E, 320.0f, 345.0f, color);
            }
            return;
        }
        int credits = CreditMgr_GetCoinsNeeded(slot);
        int tens = credits / 10 + RES_BANNER_JP_DIGIT_0;
        int ones = credits % 10 + RES_BANNER_JP_DIGIT_0;
        if (g_backupData.options.coin == 0) {
            if (CreditMgr_GetCoinCount(0, -1) == 0) {
                if (sBlinkOn) {
                    DrawBannerSprite(joined + RES_BANNER_JP_DIGIT_0, 226.0f, 345.0f, color);
                    DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
                } else {
                    DrawBannerSprite(0x1B4F, 215.0f, 345.0f, color);
                    if (tens != RES_BANNER_JP_DIGIT_0) {
                        DrawBannerSprite(tens, 275.0f, 345.0f, color);
                    }
                    DrawBannerSprite(ones, 291.0f, 345.0f, color);
                    DrawBannerSprite(0x1B51, 395.0f, 345.0f, color);
                }
            } else {
                DrawBannerSprite(0x1B4F, 189.0f, 345.0f, color);
                DrawBannerSprite(0x1B50, 265.0f, 345.0f, color);
                if (tens != RES_BANNER_JP_DIGIT_0) {
                    DrawBannerSprite(tens, 301.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 317.0f, 345.0f, color);
                DrawBannerSprite(0x1B51, 421.0f, 345.0f, color);
            }
        } else {
            if (CreditMgr_GetCoinCount(0, -1) == 0) {
                if (sBlinkOn) {
                    DrawBannerSprite(joined + RES_BANNER_JP_DIGIT_0, 226.0f, 345.0f, color);
                    DrawBannerSprite(0x1B53, 333.0f, 345.0f, color);
                } else {
                    if (tens != RES_BANNER_JP_DIGIT_0) {
                        DrawBannerSprite(tens, 208.0f, 345.0f, color);
                    }
                    DrawBannerSprite(ones, 224.0f, 345.0f, color);
                    DrawBannerSprite(0x1B52, 347.0f, 345.0f, color);
                }
            } else {
                DrawBannerSprite(0x1B50, 199.0f, 345.0f, color);
                if (tens != RES_BANNER_JP_DIGIT_0) {
                    DrawBannerSprite(tens, 235.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 251.0f, 345.0f, color);
                DrawBannerSprite(0x1B52, 374.0f, 345.0f, color);
            }
        }
    } else {
        if (showIdle) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_BANNER_EN_DIGIT_0, 184.0f, 345.0f, color);
                DrawBannerSprite(0x3B9, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x3B5, 322.0f, 346.0f, color);
            }
            return;
        }
        int enCredits = CreditMgr_GetCoinsNeeded(slot);
        int enTens = enCredits / 10 + RES_BANNER_EN_DIGIT_0;
        int enOnes = enCredits % 10 + RES_BANNER_EN_DIGIT_0;
        if (CreditMgr_GetCoinCount(0, -1) == 0) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_BANNER_EN_DIGIT_0, 184.0f, 345.0f, color);
                DrawBannerSprite(0x3B9, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(0x3B8, 269.0f, 346.0f, color);
                if (enTens != RES_BANNER_EN_DIGIT_0) {
                    DrawBannerSprite(enTens, 355.0f, 346.0f, color);
                }
                DrawBannerSprite(enOnes, 371.0f, 346.0f, color);
                DrawBannerSprite(0x3B6, 421.0f, 346.0f, color);
            }
        } else {
            DrawBannerSprite(0x3B8, 237.0f, 346.0f, color);
            DrawBannerSprite(0x3B7, 344.0f, 346.0f, color);
            if (enTens != RES_BANNER_EN_DIGIT_0) {
                DrawBannerSprite(enTens, 388.0f, 346.0f, color);
            }
            DrawBannerSprite(enOnes, 404.0f, 346.0f, color);
            DrawBannerSprite(0x3B6, 454.0f, 346.0f, color);
        }
    }
}

} /* extern "C" */

static void DrawBannerSprite(int id, float x, float y, unsigned int color) {
    ResCtrl ctrl;
    ctrl.Clear();
    ctrl.resId = id;
    ctrl.Show(x, y, 1.0f);
    ctrl.SetColor(color);
    ctrl.DrawOnce(6);
}

/* ASSUMED: a function nothing calls, written last and dropped by the linker.
 * The target's exception table has ~ResCtrl ahead of DrawBannerSprite, and the
 * compiler makes ~ResCtrl right behind its first user, so another user was
 * generated before DrawBannerSprite. Its name and body are not known. */
void CreditMgr_DroppedSprite(int id) {
    ResCtrl ctrl;
    ctrl.Clear();
    ctrl.resId = id;
    ctrl.DrawOnce(6);
}

bool g_creditReadyAtTitle;
bool g_testModeActive;   /* polling disabled */
int g_creditActiveSlot;  /* active slot */
int g_creditQueriedSlot; /* last queried slot */
