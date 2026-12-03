#ifndef NAMECHECK_SCAN_BANNED_PRIVATE_H
#define NAMECHECK_SCAN_BANNED_PRIVATE_H

typedef unsigned short NameCode;
typedef unsigned char NameBool;
typedef struct NameCharacterSets {
    const NameCode *first;
    int first_count;
    const NameCode *second;
    int second_count;
} NameCharacterSets;
#include "game/types/NameDelimiterPair.h"

#endif
