#ifndef TRIFORCE_RANDOM_H
#define TRIFORCE_RANDOM_H

/* Functions of src/triforce/random.c that other units call, as it defines them. */

#ifdef __cplusplus
extern "C" {
#endif

void AmRand_Seed(unsigned long seed);
unsigned long AmRand_Range(unsigned long min, unsigned long max);
int AmRand_Chance(unsigned long num, unsigned short den);

#ifdef __cplusplus
}
#endif

#endif
