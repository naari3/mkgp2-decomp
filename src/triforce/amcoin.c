/* Triforce coin and credit accounting: coin chutes, credits per play, service
 * credits, the operator settings and the coin event queue. */
#include <triforce/amcoin_private.h>
#include "triforce/amcoin.h"
#include <stdio.h>
#include <string.h>

const CoinConfig DefaultConfig = {
    99, 9, 4, 0, 1, 1, 1, 0, {1, 1}, 0, 1, {1, 1, 1, 1, 1, 1, 1, 1},
};

/* The operator's coin settings 0-10: 0 custom, 1-5 one credit for 1-5 coins,
 * 6-9 one coin counted as 2-5, 10 free play. */
const CoinTableEntry CoinTable[11] = {
    {0, 1, 1, 0, 1}, {0, 1, 1, 0, 1}, {0, 1, 1, 0, 2}, {0, 1, 1, 0, 3},
    {0, 1, 1, 0, 4}, {0, 1, 1, 0, 5}, {0, 2, 1, 0, 1}, {0, 3, 1, 0, 1},
    {0, 4, 1, 0, 1}, {0, 5, 1, 0, 1}, {1, 1, 1, 0, 1},
};


/* The credit text of slot ("3 ", "1/2", "3 1/2"): credits, then coins
 * toward the next credit when a credit costs more than one coin. NULL on
 * free play; one shared slot unless the slots are separate. Builds the text
 * with sprintf(StrBuf, "%s...", StrBuf), which reads and writes the same
 * buffer (undefined in C; it works with this library). */
char* AmCoin_GetCreditString(u32 slot) {
    CoinState* st = &Coin;
    OSSemaphore* sem = &st->sem;
    char* ret;
    CoinSlot* s;

    OSWaitSemaphore(sem);
    if (st->cfg.freePlay == 1) {
        ret = NULL;
    } else {
        if (st->cfg.separate == 0) {
            slot = 0;
        }
        s = &Coin.slot[slot];
        StrBuf[0] = 0;
        if (s->perCredit <= 1 || s->credit != 0) {
            sprintf(StrBuf, "%s%d ", StrBuf, s->credit);
        }
        if (s->perCredit > 1 && (s->credit == 0 || s->coin != 0)) {
            sprintf(StrBuf, "%s%d/%d", StrBuf, s->coin, s->perCredit);
        }
        ret = StrBuf;
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Queues a coin event for acLib (16 entries). Returns TRUE when the queue is
 * full and the event is dropped. */
BOOL AmCoin_PushEvent(u32 type, u32 chute, u32 index, u32 value) {
    OSSemaphore* sem = &Coin.sem;
    EventQueue* q = &Coin.event;
    BOOL full;
    CoinEvent* e;

    OSWaitSemaphore(sem);
    if (q->tail == q->head - 1 || (q->tail == 15 && q->head == 0)) {
        full = TRUE;
    } else {
        full = FALSE;
        e = &q->buf[q->tail];
        e->type = type;
        e->chute = chute;
        e->index = index;
        e->value = value;
        if (++q->tail >= 16) {
            q->tail = 0;
        }
    }
    OSSignalSemaphore(sem);
    return full;
}

/* The oldest coin event (copied to Event), or NULL. */
CoinEvent* AmCoin_PopEvent(void) {
    OSSemaphore* sem = &Coin.sem;
    EventQueue* q = &Coin.event;
    CoinEvent* ret = NULL;

    OSWaitSemaphore(sem);
    if (q->head != q->tail) {
        Event = q->buf[q->head];
        if (++q->head >= 16) {
            q->head = 0;
        }
        ret = &Event;
    }
    OSSignalSemaphore(sem);
    return ret;
}

unsigned long AmCoin_CanStart(unsigned long slot, unsigned long game);

/* Takes the start cost of game from slot when AmCoin_CanStart allows it
 * (nothing on free play) and clears the bonus coins. TRUE if started. */
BOOL AmCoin_StartGame(u32 slot, u32 game) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem;
    CoinSlot* s;

    if (AmCoin_CanStart(slot, game) == 2) {
        sem = &Coin.sem;
        OSWaitSemaphore(sem);
        if (cfg->separate == 0) {
            slot = 0;
        }
        s = &Coin.slot[slot];
        if (cfg->freePlay != 1) {
            s->credit -= cfg->startCost[game];
            s->bonus = 0;
            Coin.dirty[AMCOIN_PART_SLOTS] = 1;
        }
        OSSignalSemaphore(sem);
        return TRUE;
    }
    return FALSE;
}

/* 2 when slot has enough credits for game (or free play), 1 when it has
 * some credit or coins but not enough, 0 when empty or out of range. */
u32 AmCoin_CanStart(u32 slot, u32 game) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem = &Coin.sem;
    u32 ret = 0;
    CoinSlot* s;

    OSWaitSemaphore(sem);
    if (slot <= Coin.cfg.numPlayers - 1 && game <= 7) {
        if (cfg->separate == 0) {
            slot = 0;
        }
        s = &Coin.slot[slot];
        if (cfg->freePlay == 1 || s->credit >= cfg->startCost[game]) {
            ret = 2;
        } else if (s->credit != 0 || s->coin != 0) {
            ret = 1;
        } else {
            ret = 0;
        }
    }
    OSSignalSemaphore(sem);
    return ret;
}

/* Queues a status (2 a new credit, 1 coins only) in the status queue, which
 * nothing in this game reads; dropped when the 16 places are full. */
static inline void PushStatus(OSSemaphore* sem, u32 status) {
    StatusQueue* q = &Coin.status;

    OSWaitSemaphore(sem);
    if (q->tail != q->head - 1 && (q->tail != 15 || q->head != 0)) {
        q->buf[q->tail] = status;
        if (++q->tail >= 16) {
            q->tail = 0;
        }
    }
    OSSignalSemaphore(sem);
}

/* AmCoin_AddService for one slot; the credits actually added. */
static inline u32 AddService(CoinConfig* cfg, u32 slot, u32 n) {
    CoinSlot* s = &Coin.slot[slot];
    u32 prev = s->credit;

    if (s->service < cfg->serviceMax && prev < cfg->creditMax) {
        s->service++;
        s->credit += n;
        if (s->credit >= cfg->creditMax) {
            s->credit = cfg->creditMax;
            s->coin = 0;
        }
    }
    prev = s->credit - prev;
    return prev;
}

/* Adds n service credits to slot, up to serviceMax services and creditMax
 * credits. With separate slots and servicePerSlot 0, every slot gets them
 * and slot 0 keeps the one count. Returns the credits added and queues
 * AMCOIN_STATUS_CREDIT if any. */
u32 AmCoin_AddService(u32 slot, u32 n) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem = &Coin.sem;
    u32 status = 0;
    u32 added = 0;
    u32 prev;
    CoinSlot* s;

    OSWaitSemaphore(sem);
    if (Coin.cfg.freePlay != 1) {
        if (cfg->separate == 1 && cfg->servicePerSlot == 0) {
            for (slot = 0; slot < cfg->numPlayers; slot++) {
                s = &Coin.slot[slot];
                prev = s->credit;
                if (Coin.slot[0].service < cfg->serviceMax && prev < cfg->creditMax) {
                    s->credit = prev + n;
                    if (s->credit >= cfg->creditMax) {
                        s->credit = cfg->creditMax;
                        s->coin = 0;
                    }
                }
                added += s->credit - prev;
            }
            if (added != 0) {
                Coin.slot[0].service++;
            }
        } else {
            added = AddService(cfg, slot, n);
        }
        Coin.dirty[AMCOIN_PART_SLOTS] = 1;
        if (added != 0) {
            status = AMCOIN_STATUS_CREDIT;
        }
    }
    OSSignalSemaphore(sem);
    if (status != 0) {
        PushStatus(sem, status);
    }
    return added;
}

/* Turns coins into credits: every bonusDiv coins add one bonus coin, every
 * coinsPerCredit coins one credit, capped at creditMax (the leftover coins
 * are dropped at the cap). Resets the service count. Queues AMCOIN_STATUS_CREDIT
 * for a new credit or AMCOIN_STATUS_COINS for coins only, and returns the credits added. */
s32 AmCoin_InsertCoins(u32 slot, u32 coins) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem;
    CoinSlot* s;
    u32 status;
    s32 added;
    u32 prev;
    u32 bonus;
    u32 credits;
    u32 n;

    status = 0;
    s = &Coin.slot[slot];
    sem = &Coin.sem;
    added = 0;

    OSWaitSemaphore(sem);
    if (cfg->freePlay != 1) {
        bonus = 0;
        prev = s->credit;
        if (cfg->bonusDiv != 0) {
            bonus = (s->bonus + coins) / cfg->bonusDiv;
            s->bonus = (s->bonus + coins) % cfg->bonusDiv;
        }
        credits = (coins + bonus + s->coin) / cfg->coinsPerCredit;
        s->coin = (coins + bonus + s->coin) % cfg->coinsPerCredit;
        s->credit += credits;
        if (s->credit >= cfg->creditMax) {
            s->credit = cfg->creditMax;
            s->coin = 0;
        }
        if (cfg->separate == 1 && cfg->servicePerSlot == 0) {
            Coin.slot[0].service = 0;
        } else {
            s->service = 0;
        }
        Coin.dirty[AMCOIN_PART_SLOTS] = 1;
        if (prev < cfg->creditMax) {
            if (credits != 0) {
                status = AMCOIN_STATUS_CREDIT;
            } else if (coins != 0) {
                status = AMCOIN_STATUS_COINS;
            }
        }
        added = s->credit - prev;
    }
    OSSignalSemaphore(sem);
    if (status != 0) {
        PushStatus(sem, status);
    }
    return added;
}

/* The player slot that input index of chute pays into, by the chute's mode
 * (one slot, or one per input from a base); 0 when the slots are shared or
 * the result is out of range. */
u32 AmCoin_ChuteToSlot(u32 chute, u32 index) {
    CoinState* st = &Coin;
    OSSemaphore* sem = &st->sem;
    u32 slot;
    u32 mode;

    OSWaitSemaphore(sem);
    if (Coin.cfg.separate == 0) {
        slot = 0;
    } else {
        if (!(chute <= 2)) {
            chute = 1;
        }
        mode = Coin.chuteMode[chute];
        switch (mode & ~0xF) {
        case AMCOIN_CHUTE_ONE_SLOT:
            slot = mode & 0xF;
            break;
        case AMCOIN_CHUTE_PER_INPUT:
            slot = (mode & 0xF) + index;
            break;
        default:
            slot = 0;
            break;
        }
    }
    if (slot >= st->cfg.numPlayers) {
        slot = 0;
    }
    OSSignalSemaphore(sem);
    return slot;
}

/* Credits per coin of chute input i (one value for all with separate slots). */
static inline u32 GetCoinMul(s32 i) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem = &Coin.sem;
    u32 mul;

    OSWaitSemaphore(sem);
    if (Coin.cfg.separate == 1) {
        mul = cfg->coinMul[0];
    } else {
        mul = cfg->coinMul[i & 1];
    }
    OSSignalSemaphore(sem);
    return mul;
}

/* The stats counter of a chute's coin input: chute 2 counts in 2 and 3. */
static inline u32 GetCoinStatsIndex(u32 chute, u32 index) {
    return chute == 2 ? index + 2 : index;
}

/* Adds paid coins and credits to the bookkeeping stats (not with bit 31 of
 * buttons, or for a counter past 3). */
static inline void AddCoinStats(u32 buttons, u32 idx, s32 coins, s32 credits) {
    if ((buttons & 0x80000000) || idx > 3) {
        return;
    }
    {
        CoinStats* stats = &Coin.stats;
        OSSemaphore* sem = &Coin.sem;
        OSWaitSemaphore(sem);
        stats->coins[idx] += coins;
        stats->totalCoins += coins;
        stats->paidCredits += credits;
        stats->allCredits += credits;
        Coin.dirty[AMCOIN_PART_STATS] = 1;
        OSSignalSemaphore(sem);
    }
}

/* Once a frame per chute. Chutes 1 and up read the board's coin counters
 * (12-bit, up to 4) and credit the difference; when a counter reaches a
 * multiple of 0x1000, event 1 has acLib take that off the board's counter. Chute 0 takes coin switch
 * pulses (bits 0-3 of buttons, on release) and sends them out again as
 * coin meter pulses, one every 13 frames (event 2, which acLib takes and
 * drops). On every chute a
 * service switch (bits 4-7) held 7 frames gives one service credit. Bit 31
 * of buttons keeps the coins out of the bookkeeping stats. */
s32 AmCoin_UpdateChute(u32 chute, s32 n, u16* counters, u32 buttons) {
    u32 idx;
    s32 added;
    s32 i;
    CoinState* st = &Coin;
    s32 d;
    CoinChute* c;
    u32 bits;

    if (chute > st->numChutes || (chute != 0 && counters == NULL)) {
        return 1;
    }
    c = &Coin.chute[chute];
    if (chute != 0 && Coin.chuteMode[chute] != 0) {
        if (n > 4) {
            n = 4;
        }
        for (i = 0; i < n; i++) {
            if (!((counters[i] | c->count[i]) & ~0x3FFF)) {
                d = (counters[i] - c->count[i]) & 0xFFF;
                if (d > 0) {
                    u32 slot;
                    slot = AmCoin_ChuteToSlot(chute, i);
                    idx = GetCoinStatsIndex(chute, i);
                    added = AmCoin_InsertCoins(slot, d * GetCoinMul(i));
                    AddCoinStats(buttons, idx, d, added);
                    if (!(counters[i] & 0xFFF)) {
                        AmCoin_PushEvent(1, chute, i + 1, counters[i] & ~0xFFF);
                    }
                }
            }
            c->count[i] = counters[i];
        }
    }
    if (chute == 0 && Coin.chuteMode[chute] != 0) {
        for (i = 0; i < 4; i++) {
            if ((1 << i) & (c->prev & ~buttons)) {
                u32 slot;
                slot = AmCoin_ChuteToSlot(chute, i);
                added = AmCoin_InsertCoins(slot, GetCoinMul(i));
                AddCoinStats(buttons, i, 1, added);
                if (st->cfg.meterPerInput == 0) {
                    c->count[0]++;
                } else {
                    c->count[i]++;
                }
            }
        }
        if (c->timer == 0) {
            bits = 0;
            for (i = 0; i < 4; i++) {
                if (c->count[i] != 0) {
                    c->count[i]--;
                    bits |= 1 << i;
                }
            }
            if (bits != 0) {
                AmCoin_PushEvent(2, bits, 0, 0);
                c->timer = 13;
            }
        } else {
            c->timer--;
        }
    }
    if (Coin.chuteMode[chute] != 0) {
        for (i = 0; i < 4; i++) {
            if (buttons & (1 << (i + 4))) {
                if (++c->hold[i] == 7) {
                    added = AmCoin_AddService(AmCoin_ChuteToSlot(chute, i), 1);
                    if (!(buttons & 0x80000000)) {
                        OSWaitSemaphore(&Coin.sem);
                        Coin.stats.serviceCredits += added;
                        Coin.stats.allCredits += added;
                        Coin.dirty[AMCOIN_PART_STATS] = 1;
                        OSSignalSemaphore(&Coin.sem);
                    }
                }
            } else {
                c->hold[i] = 0;
            }
        }
    }
    c->prev = buttons;
    return 0;
}

/* AmCoin_GetStats, _GetSlots and _GetConfig copy the current state out (for
 * the backup). */
s32 AmCoin_GetStats(CoinStats* stats) {
    OSSemaphore* sem;

    if (stats == NULL) {
        return 1;
    }
    sem = &Coin.sem;
    OSWaitSemaphore(sem);
    memcpy(stats, &Coin.stats, sizeof(CoinStats));
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmCoin_GetSlots(CoinSlot* slots) {
    OSSemaphore* sem;

    if (slots == NULL) {
        return 1;
    }
    sem = &Coin.sem;
    OSWaitSemaphore(sem);
    memcpy(slots, Coin.slot, Coin.cfg.numPlayers * sizeof(CoinSlot));
    OSSignalSemaphore(sem);
    return 0;
}

s32 AmCoin_GetConfig(CoinConfig* cfg) {
    OSSemaphore* sem;

    if (cfg == NULL) {
        return 1;
    }
    sem = &Coin.sem;
    OSWaitSemaphore(sem);
    memcpy(cfg, &Coin.cfg, sizeof(CoinConfig));
    OSSignalSemaphore(sem);
    return 0;
}

/* Whether part i (AMCOIN_PART_*) changed since the last call,
 * and clears the flag; the caller saves the parts that did. */
u32 AmCoin_TakeDirty(u32 i) {
    OSSemaphore* sem;
    u32 ret;

    if (i > 2) {
        return 0;
    }
    sem = &Coin.sem;
    OSWaitSemaphore(sem);
    ret = Coin.dirty[i];
    Coin.dirty[i] = 0;
    OSSignalSemaphore(sem);
    return ret;
}

/* Chute 0 (the coin switches) takes one slot per input; chutes 1 and 2 get
 * mode1 and mode2, and a 0 ends the list. */
s32 AmCoin_SetChuteModes(u32 mode1, u32 mode2) {
    OSSemaphore* sem = &Coin.sem;

    OSWaitSemaphore(sem);
    Coin.numChutes = 0;
    Coin.chuteMode[0] = AMCOIN_CHUTE_PER_INPUT;
    OSSignalSemaphore(sem);
    if (mode1 == 0) {
        return 0;
    }
    OSWaitSemaphore(sem);
    Coin.numChutes = 1;
    Coin.chuteMode[1] = mode1;
    OSSignalSemaphore(sem);
    if (mode2 == 0) {
        return 0;
    }
    OSWaitSemaphore(sem);
    Coin.numChutes = 2;
    Coin.chuteMode[2] = mode2;
    OSSignalSemaphore(sem);
    return 0;
}

/* Sets the credit cap (9-99) and cuts any slot above it. 1 if out of range. */
s32 AmCoin_SetCreditMax(u8 max) {
    CoinConfig* cfg = &Coin.cfg;
    OSSemaphore* sem;
    CoinSlot* slots = Coin.slot;
    s32 i;

    if (max < 9 || max > 99) {
        return 1;
    }
    sem = &Coin.sem;
    OSWaitSemaphore(sem);
    cfg->creditMax = max;
    Coin.dirty[AMCOIN_PART_CONFIG] = 1;
    for (i = 0; i < cfg->numPlayers; i++) {
        if (slots[i].credit > cfg->creditMax) {
            slots[i].credit = cfg->creditMax;
            slots[i].coin = 0;
            Coin.dirty[AMCOIN_PART_SLOTS] = 1;
        }
    }
    OSSignalSemaphore(sem);
    return 0;
}

/* Forgets everything (AmSys_Shutdown). */
s32 AmCoin_Clear(void) {
    memset(&Coin, 0, sizeof(CoinState));
    return 0;
}

/* FALSE if a slot was saved with another coins-per-credit; otherwise clamps
 * the credits to the cap (it changes slots) and returns TRUE. */
BOOL AmCoin_ValidateSlots(CoinSlot* slots, CoinConfig* cfg) {
    CoinSlot* s;
    s32 i;

    if (slots == NULL || cfg == NULL) {
        return FALSE;
    }
    for (i = 0, s = slots; i < cfg->numPlayers; i++, s++) {
        if (cfg->coinsPerCredit != s->perCredit) {
            return FALSE;
        }
    }
    for (i = 0; i < cfg->numPlayers; i++) {
        if (slots->credit > cfg->creditMax) {
            slots->credit = cfg->creditMax;
        }
        slots++;
    }
    return TRUE;
}

/* Range checks of every setting, and for a preset coin setting (not 0) that
 * the multipliers, bonus and price agree with CoinTable. */
BOOL AmCoin_ValidateConfig(CoinConfig* cfg) {
    const CoinTableEntry* t;
    u8 bonusDiv;
    u8 freePlay;
    u8 setting;
    u8 mul0;
    u8 separate;
    u8 perCredit;
    u8 mul1;

    if (cfg == NULL) {
        return FALSE;
    }
    if (cfg->creditMax < 9 || cfg->creditMax > 99) {
        return FALSE;
    }
    if (cfg->numPlayers < 1 || cfg->numPlayers > 4) {
        return FALSE;
    }
    if (cfg->serviceMax < 1 || cfg->serviceMax > 99) {
        return FALSE;
    }
    separate = cfg->separate;
    if (separate > 1) {
        return FALSE;
    }
    if (cfg->servicePerSlot > 1) {
        return FALSE;
    }
    if (cfg->meterPerInput > 1) {
        return FALSE;
    }
    setting = cfg->coinSetting;
    if (setting > 10) {
        return FALSE;
    }
    freePlay = cfg->freePlay;
    if (freePlay > 1) {
        return FALSE;
    }
    mul0 = cfg->coinMul[0];
    if (mul0 < 1 || mul0 > 9) {
        return FALSE;
    }
    mul1 = cfg->coinMul[1];
    if (mul1 < 1 || mul1 > 9) {
        return FALSE;
    }
    bonusDiv = cfg->bonusDiv;
    if (bonusDiv > 9 || bonusDiv == 1) {
        return FALSE;
    }
    perCredit = cfg->coinsPerCredit;
    if (perCredit < 1 || perCredit > 9) {
        return FALSE;
    }
    if (cfg->startCost[0] < 1 || cfg->startCost[0] > 9) {
        return FALSE;
    }
    if (cfg->startCost[1] < 1 || cfg->startCost[1] > 9) {
        return FALSE;
    }
    if (cfg->startCost[2] < 1 || cfg->startCost[2] > 9) {
        return FALSE;
    }
    if (cfg->startCost[3] < 1 || cfg->startCost[3] > 9) {
        return FALSE;
    }
    if (cfg->startCost[4] < 1 || cfg->startCost[4] > 9) {
        return FALSE;
    }
    if (cfg->startCost[5] < 1 || cfg->startCost[5] > 9) {
        return FALSE;
    }
    if (cfg->startCost[6] < 1 || cfg->startCost[6] > 9) {
        return FALSE;
    }
    if (cfg->startCost[7] < 1 || cfg->startCost[7] > 9) {
        return FALSE;
    }
    t = &CoinTable[setting];
    if (freePlay != t->freePlay) {
        return FALSE;
    }
    if (setting != 0 &&
        (mul0 != t->mul0 || (separate == 0 && perCredit != 1 && mul1 != t->mul1) ||
         bonusDiv != t->bonusDiv || perCredit != t->perCredit))
    {
        return FALSE;
    }
    return TRUE;
}

/* Starts from the saved config, slots and stats; a bad or missing config
 * falls back to DefaultConfig and clears the slots (returns 2), bad slots
 * are cleared too. Whatever was replaced is marked dirty to be saved. */
s32 AmCoin_Init(CoinConfig* cfg, CoinSlot* slots, CoinStats* stats) {
    s32 ret = 0;
    s32 i;
    s32 n;
    CoinChute* c;

    memset(&Coin, 0, sizeof(CoinState));
    OSInitSemaphore(&Coin.sem, 1);
    for (i = 0; i < 3; i++) {
        c = &Coin.chute[i];
        Coin.chuteMode[i] = AMCOIN_CHUTE_PER_INPUT;
        if (i == 0) {
            for (n = 0; n < 4; n++) c->count[n] = 0;
        } else {
            for (n = 0; n < 4; n++) c->count[n] = 0x8000;
        }
        c->timer = 13;
    }
    if (cfg != NULL) {
        memcpy(&Coin.cfg, cfg, sizeof(CoinConfig));
    }
    if (cfg == NULL || !AmCoin_ValidateConfig(&Coin.cfg)) {
        Coin.dirty[AMCOIN_PART_CONFIG] = 1;
        ret = 2;
        memcpy(&Coin.cfg, &DefaultConfig, sizeof(CoinConfig));
    }
    n = Coin.cfg.numPlayers;
    if (slots != NULL) {
        memcpy(Coin.slot, slots, n * sizeof(CoinSlot));
    }
    if (ret == 2 || !AmCoin_ValidateSlots(Coin.slot, &Coin.cfg)) {
        Coin.dirty[AMCOIN_PART_SLOTS] = 1;
        memset(Coin.slot, 0, n * sizeof(CoinSlot));
        for (i = 0; i < n; i++) {
            Coin.slot[i].perCredit = Coin.cfg.coinsPerCredit;
        }
    }
    if (stats == NULL) {
        Coin.dirty[AMCOIN_PART_STATS] = 1;
    } else {
        memcpy(&Coin.stats, stats, sizeof(CoinStats));
    }
    return ret;
}

/* Applies the coin settings in the 16 bytes of AmSys_Init's options (src[0] 0:
 * none; src[1] three set/value bit pairs) over dst. A preset coin setting
 * overrides the multipliers, bonus and price with CoinTable's. 2 if the
 * result is invalid (dst unchanged). */
s32 AmCoin_ApplyConfigBytes(CoinConfig* dst, u8* src) {
    CoinConfig tmp;
    const CoinTableEntry* t;
    u8 flags;

    if (src == NULL || dst == NULL) {
        return 1;
    }
    memcpy(&tmp, dst, sizeof(CoinConfig));
    if (src[0] == 0) {
        return 0;
    }
    flags = src[1];
    if (flags & 2) {
        tmp.separate = flags & 1;
    }
    flags >>= 2;
    if (flags & 2) {
        tmp.servicePerSlot = flags & 1;
    }
    flags >>= 2;
    if (flags & 2) {
        tmp.meterPerInput = flags & 1;
    }
    tmp.coinSetting = src[3];
    if (tmp.coinSetting == 10) {
        tmp.freePlay = 1;
    } else {
        tmp.freePlay = 0;
    }
    tmp.coinMul[0] = src[4];
    tmp.coinMul[1] = src[5];
    tmp.bonusDiv = src[6];
    tmp.coinsPerCredit = src[7];
    {
        CoinConfig* cfg = &tmp;
        if (cfg->coinSetting != 0) {
            t = &CoinTable[cfg->coinSetting];
            cfg->coinMul[0] = t->mul0;
            if (cfg->separate == 0 && t->perCredit != 1) {
                cfg->coinMul[1] = t->mul1;
            }
            cfg->bonusDiv = t->bonusDiv;
            cfg->coinsPerCredit = t->perCredit;
        }
    }
    tmp.startCost[0] = src[8];
    tmp.startCost[1] = src[9];
    tmp.startCost[2] = src[10];
    tmp.startCost[3] = src[11];
    tmp.startCost[4] = src[12];
    tmp.startCost[5] = src[13];
    tmp.startCost[6] = src[14];
    tmp.startCost[7] = src[15];
    if (!AmCoin_ValidateConfig(&tmp)) {
        return 2;
    }
    memcpy(dst, &tmp, sizeof(CoinConfig));
    return 0;
}

CoinState Coin;
CoinEvent Event;
char StrBuf[0x10];
