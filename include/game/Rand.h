#ifndef GAME_RAND_H
#define GAME_RAND_H

unsigned char RandSeedDebug_SetEnable(unsigned char enable);
extern "C" {

int Rand15();
void Rand_SetSeedDebug(unsigned int seed);

void ReplayRandCursor_Reset();
int ReplayRandCursor_Advance(void *items, int count, int unused);

}

#endif /* GAME_RAND_H */
