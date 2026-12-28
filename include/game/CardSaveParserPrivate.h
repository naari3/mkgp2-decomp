#ifndef CARD_SAVE_PARSER_PRIVATE_H
#define CARD_SAVE_PARSER_PRIVATE_H

#include "game/Debug.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef struct CardUnlockRule {
    int id, category, savedFlag, group, slot;
} CardUnlockRule;
extern u8 bitpack_read_field_by_name(void *, const char *, u32 *, int);
#endif
