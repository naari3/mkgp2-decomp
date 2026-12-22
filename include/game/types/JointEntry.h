#ifndef GAME_TYPES_JOINTENTRY_H
#define GAME_TYPES_JOINTENTRY_H

/* One joint of a debug model joint table (DbgMenu.cpp, the joint table data). */
typedef struct JointEntry JointEntry;
struct JointEntry {
    /* 0x000 */ char name[0x10];
    /* 0x010 */ int a;
    /* 0x014 */ int b;
};

#endif /* GAME_TYPES_JOINTENTRY_H */
