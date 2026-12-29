#ifndef TRIFORCE_COIN_CONFIG_H
#define TRIFORCE_COIN_CONFIG_H

/* The coin settings AmCoin keeps and AmCoin_GetConfig copies out, and the
 * per-player counts AmCoin_GetSlots copies out (amcoin.c; CreditMgr.cpp reads
 * both for the credit banner). */
typedef struct CoinConfig {
    /* 0x00 */ unsigned char creditMax;
    /* 0x01 */ unsigned char serviceMax;
    /* 0x02 */ unsigned char numPlayers;
    /* 0x03 */ unsigned char separate;
    /* 0x04 */ unsigned char servicePerSlot; /* 0: with separate slots, a service gives every slot credit and slot 0 keeps the one count */
    /* 0x05 */ unsigned char meterPerInput; /* chute 0: one coin meter per input instead of one for all */
    /* 0x06 */ unsigned char coinSetting;
    /* 0x07 */ unsigned char freePlay;
    /* 0x08 */ unsigned char coinMul[2];
    /* 0x0A */ unsigned char bonusDiv;
    /* 0x0B */ unsigned char coinsPerCredit;
    /* 0x0C */ unsigned char startCost[8];
    /* 0x14 */ unsigned char pad[0xC];
} CoinConfig;

typedef struct CoinSlot {
    /* 0x00 */ unsigned long credit;
    /* 0x04 */ unsigned long coin;
    /* 0x08 */ unsigned long perCredit;
    /* 0x0C */ unsigned short bonus;
    /* 0x0E */ unsigned short service;
} CoinSlot;

/* What AmCoin_GetStats fills: coins by chute and the credits they gave. */
typedef struct CoinStats {
    /* 0x00 */ unsigned long coins[4];
    /* 0x10 */ unsigned long totalCoins;
    /* 0x14 */ unsigned long paidCredits;
    /* 0x18 */ unsigned long serviceCredits;
    /* 0x1C */ unsigned long allCredits;
    /* 0x20 */ unsigned long pad[8];
} CoinStats;

#endif
