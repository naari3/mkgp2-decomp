#ifndef GAME_TYPES_CSPARTSARROW_H
#define GAME_TYPES_CSPARTSARROW_H

/* The CS arrow part CSParts_PlayTrack0/1 restart: the animation track handle at 0x18. */
typedef struct CSPartsArrow {
    unsigned char pad_0[0x18];
    int anim; /* 0x18 */
} CSPartsArrow;

#endif /* GAME_TYPES_CSPARTSARROW_H */
