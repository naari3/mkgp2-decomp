#ifndef GAME_TYPES_JOINTTABLE_H
#define GAME_TYPES_JOINTTABLE_H

#include "game/types/JointEntry.h"

/* A debug model's joint table (DbgMenu.cpp, the joint table data). */
typedef struct JointTable JointTable;
struct JointTable {
    /* 0x000 */ JointEntry e[0x22];
};

#endif /* GAME_TYPES_JOINTTABLE_H */
