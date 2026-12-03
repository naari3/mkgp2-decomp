#ifndef TRIFORCE_COIN_CONFIG_H
#define TRIFORCE_COIN_CONFIG_H

/* The coin settings AmCoin keeps and AmCoin_GetConfig copies out
 * (amcoin.c; CreditMgr.c reads it for the credit banner). */
typedef struct CoinConfig {
    /* 0x00 */ unsigned char creditMax;
    /* 0x01 */ unsigned char serviceMax;
    /* 0x02 */ unsigned char numPlayers;
    /* 0x03 */ unsigned char separate;
    /* 0x04 */ unsigned char commonService;
    /* 0x05 */ unsigned char serviceSplit;
    /* 0x06 */ unsigned char coinSetting;
    /* 0x07 */ unsigned char freePlay;
    /* 0x08 */ unsigned char coinMul[2];
    /* 0x0A */ unsigned char bonusDiv;
    /* 0x0B */ unsigned char coinsPerCredit;
    /* 0x0C */ unsigned char startCost[8];
    /* 0x14 */ unsigned char pad[0xC];
} CoinConfig;

#endif
