#ifndef GAME_PTRVECTOR_CONSTRUCTFILL_PRIVATE_H
#define GAME_PTRVECTOR_CONSTRUCTFILL_PRIVATE_H

extern "C" {
unsigned long strlen(const char *);
char *strcpy(char *, const char *);
void *AllocArray(unsigned long);
void SharedPtr_Init(void *, void *);
void *Alloc(unsigned long);
}

#include "game/types/StdLengthError.h"

struct PointerTable162 {
    unsigned long capacity;
    unsigned long count;
    void **data;
};

#endif
