/*
 * Credit manager: coin/credit banner, queries and acceptor polling,
 * 0x80081184..0x8008299C. -inline deferred: the functions are written in
 * reverse address order.
 */
#include "game/GameIds.h"
#include "game/SoundIds.h"
#include "game/CreditMgr.h"

#include "triforce/amcoin.h"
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

/* What CreditMgr_PollInsertAndPlay found since the last poll. A coin that
 * completes a credit counts as a credit (the credit sound plays). */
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
    CoinStats cnt;
    int event = INSERT_NONE;
    unsigned char sound = 1;

    if (g_testModeActive == 1) {
        return;
    }
    if (AmCoin_GetCreditString(0) == 0) {
        sound = 0;
    }
    BackupData *cfg = &g_backupData;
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
        int coins = CreditMgr_GetCoinCount(1);
        int per = CreditMgr_GetCoinsPerCredit(g_creditQueriedSlot);
        if (per == -1) {
            event = INSERT_CREDIT;
        } else if (coins % per == 0) {
            event = INSERT_CREDIT;
        }
    }
    if (sound && event > INSERT_NONE) {
        if (event == INSERT_COIN) {
            SoundMgr_Play(SE_COIN_INSERTED);
        } else if (event == INSERT_CREDIT) {
            SoundMgr_Play(SE_CREDIT_ADDED);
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

    if (AmCoin_GetCreditString(0) != 0) {
        int game = 0;
        if (slot == CREDIT_SLOT_NEXT_RACE) {
            game = 1;
        }
        unsigned int canStart = AmCoin_CanStart(0, game);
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
    return (int)AmCoin_GetCreditString(0);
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

static void ResolveSlot(int &slot) {
    if (slot == CREDIT_SLOT_ACTIVE) {
        slot = g_creditActiveSlot;
    }
    g_creditQueriedSlot = slot;
}

/* The coins still needed to start (0 once the credit is enough or the card
 * service is free, -1 in free play, at most 99). */
int CreditMgr_GetCoinsNeeded(int slot) {
    CoinConfig cfg;
    CoinSlot st[4];
    int r;

    char *credits = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (credits == 0) {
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
    ResolveSlot(slot);
    if (st[0].credit >= cfg.startCost[slot]) {
        return 0;
    }
    int n = st[0].credit;
    int count = 0;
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
    int n;

    char *credits = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (credits == 0) {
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
    ResolveSlot(slot);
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
    int n;

    char *credits = AmCoin_GetCreditString(0);
    AmCoin_GetSlots(st);
    if (credits == 0) {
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
    int kind; /* AmCoin_StartGame's game: the slot, CREDIT_SLOT_CARD_REWRITE for any other */

    if (slot == CREDIT_SLOT_GAME) {
        kind = CREDIT_SLOT_GAME;
    } else if (slot == CREDIT_SLOT_NEXT_RACE) {
        kind = CREDIT_SLOT_NEXT_RACE;
    } else if (slot == CREDIT_SLOT_CARD_BUY) {
        kind = CREDIT_SLOT_CARD_BUY;
    } else if (slot == CREDIT_SLOT_CARD_RENEW) {
        kind = CREDIT_SLOT_CARD_RENEW;
    } else {
        kind = CREDIT_SLOT_CARD_REWRITE;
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

/* The coin banner of the attract screen, in Japanese or English
 * (RES_TITLE_COIN_*). joined is
 * PcbSync_CountJoinedPcbsAdvancedKarts (the linked cabinets whose scene has
 * not reached FLOW_ENTRY + 1): with two or more nothing is drawn and the
 * blink only keeps time; otherwise the blink alternates the joined count with
 * the coins still needed, or with one fixed image once no more coins are
 * needed or a game can start. */
void CreditMgr_DrawCoinCreditBanner(int slot, unsigned int color, int joined) {
    static unsigned char sLatched = 0;
    static unsigned char sBlinkOn = 1;
    unsigned char showIdle = 0;

    int state = CreditMgr_GetPlayState(slot);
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
                DrawBannerSprite(joined + RES_TITLE_COIN_DIGIT_0, 226.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_VERSUS, 333.0f, 345.0f, color);
            } else {
                DrawBannerSprite(RES_TITLE_COIN_START, 320.0f, 345.0f, color);
            }
            return;
        }
        int credits = CreditMgr_GetCoinsNeeded(slot);
        int tens = credits / 10 + RES_TITLE_COIN_DIGIT_0;
        int ones = credits % 10 + RES_TITLE_COIN_DIGIT_0;
        if (g_backupData.options.coin == 0) {
            if (CreditMgr_GetCoinCount(0) == 0) {
                if (sBlinkOn) {
                    DrawBannerSprite(joined + RES_TITLE_COIN_DIGIT_0, 226.0f, 345.0f, color);
                    DrawBannerSprite(RES_TITLE_COIN_VERSUS, 333.0f, 345.0f, color);
                } else {
                    DrawBannerSprite(RES_TITLE_COIN_COINS, 215.0f, 345.0f, color);
                    if (tens != RES_TITLE_COIN_DIGIT_0) {
                        DrawBannerSprite(tens, 275.0f, 345.0f, color);
                    }
                    DrawBannerSprite(ones, 291.0f, 345.0f, color);
                    DrawBannerSprite(RES_TITLE_COIN_INSERT, 395.0f, 345.0f, color);
                }
            } else {
                DrawBannerSprite(RES_TITLE_COIN_COINS, 189.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_MORE, 265.0f, 345.0f, color);
                if (tens != RES_TITLE_COIN_DIGIT_0) {
                    DrawBannerSprite(tens, 301.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 317.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_INSERT, 421.0f, 345.0f, color);
            }
        } else if (CreditMgr_GetCoinCount(0) == 0) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_TITLE_COIN_DIGIT_0, 226.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_VERSUS, 333.0f, 345.0f, color);
            } else {
                if (tens != RES_TITLE_COIN_DIGIT_0) {
                    DrawBannerSprite(tens, 208.0f, 345.0f, color);
                }
                DrawBannerSprite(ones, 224.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_YEN, 347.0f, 345.0f, color);
            }
        } else {
            DrawBannerSprite(RES_TITLE_COIN_MORE, 199.0f, 345.0f, color);
            if (tens != RES_TITLE_COIN_DIGIT_0) {
                DrawBannerSprite(tens, 235.0f, 345.0f, color);
            }
            DrawBannerSprite(ones, 251.0f, 345.0f, color);
            DrawBannerSprite(RES_TITLE_COIN_YEN, 374.0f, 345.0f, color);
        }
    } else {
        if (showIdle) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_TITLE_COIN_DIGIT_0_E, 184.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_VERSUS_E, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(RES_TITLE_COIN_START_E, 322.0f, 346.0f, color);
            }
            return;
        }
        int enCredits = CreditMgr_GetCoinsNeeded(slot);
        int enTens = enCredits / 10 + RES_TITLE_COIN_DIGIT_0_E;
        int enOnes = enCredits % 10 + RES_TITLE_COIN_DIGIT_0_E;
        if (CreditMgr_GetCoinCount(0) == 0) {
            if (sBlinkOn) {
                DrawBannerSprite(joined + RES_TITLE_COIN_DIGIT_0_E, 184.0f, 345.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_VERSUS_E, 332.0f, 345.0f, color);
            } else {
                DrawBannerSprite(RES_TITLE_COIN_INSERT_E, 269.0f, 346.0f, color);
                if (enTens != RES_TITLE_COIN_DIGIT_0_E) {
                    DrawBannerSprite(enTens, 355.0f, 346.0f, color);
                }
                DrawBannerSprite(enOnes, 371.0f, 346.0f, color);
                DrawBannerSprite(RES_TITLE_COIN_COINS_E, 421.0f, 346.0f, color);
            }
        } else {
            DrawBannerSprite(RES_TITLE_COIN_INSERT_E, 237.0f, 346.0f, color);
            DrawBannerSprite(RES_TITLE_COIN_MORE_E, 344.0f, 346.0f, color);
            if (enTens != RES_TITLE_COIN_DIGIT_0_E) {
                DrawBannerSprite(enTens, 388.0f, 346.0f, color);
            }
            DrawBannerSprite(enOnes, 404.0f, 346.0f, color);
            DrawBannerSprite(RES_TITLE_COIN_COINS_E, 454.0f, 346.0f, color);
        }
    }
}
} /* extern "C" */

static void DrawBannerSprite(int id, float x, float y, unsigned int color) {
    ResCtrl ctrl;
    ctrl.Clear();
    ctrl.resId = id;
    ctrl.Show(x, y);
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
