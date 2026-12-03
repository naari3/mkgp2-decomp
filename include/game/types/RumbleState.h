#ifndef GAME_TYPES_RUMBLESTATE_H
#define GAME_TYPES_RUMBLESTATE_H

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct RumbleState RumbleState;
struct RumbleState {
    /* 0x000 */ unsigned char useJvs;
    /* 0x001 */ unsigned char base[2];
    /* 0x003 */ unsigned char out[2];
    /* 0x005 */ unsigned char pad_005[0x3];
    /* 0x008 */ unsigned int mode[2];
    /* 0x010 */ int duration[2];
    /* 0x018 */ int timer[2];
};

#endif /* GAME_TYPES_RUMBLESTATE_H */
