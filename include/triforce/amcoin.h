#ifndef TRIFORCE_AMCOIN_H
#define TRIFORCE_AMCOIN_H

/* Functions of src/triforce/amcoin.c that other units call, as it defines them. */

struct CoinConfig;
struct CoinSlot;
struct CoinStats;

/* AmCoin_CanStart's result. */
enum {
    AMCOIN_START_EMPTY = 0,   /* no credit, no coin (or the slot is out of range) */
    AMCOIN_START_PARTIAL = 1, /* some, not enough for the game */
    AMCOIN_START_OK = 2       /* enough, or free play */
};

#ifdef __cplusplus
extern "C" {
#endif

char* AmCoin_GetCreditString(unsigned long slot);
unsigned long AmCoin_CanStart(unsigned long slot, unsigned long game);
int AmCoin_StartGame(unsigned long slot, unsigned long game);
long AmCoin_GetStats(struct CoinStats* stats);
long AmCoin_GetSlots(struct CoinSlot* slots);
long AmCoin_GetConfig(struct CoinConfig* cfg);
unsigned long AmCoin_TakeDirty(unsigned long i);
long AmCoin_SetCreditMax(unsigned char max);
long AmCoin_Clear(void);
long AmCoin_Init(struct CoinConfig* cfg, struct CoinSlot* slots, struct CoinStats* stats);
long AmCoin_ApplyConfigBytes(struct CoinConfig* dst, unsigned char* src);
long AmCoin_SetChuteModes(unsigned long mode1, unsigned long mode2);

#ifdef __cplusplus
}
#endif

#endif
