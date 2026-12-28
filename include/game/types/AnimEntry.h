#ifndef GAME_TYPES_ANIMENTRY_H
#define GAME_TYPES_ANIMENTRY_H

/* One track of an AnimState description (AnimState::Init and
 * Reset in AnimState.cpp): the track type in the first byte, then the key table.
 * A description is an array of these ended by ANIMTRACK_END. */
enum AnimTrackType {
    ANIMTRACK_KEYS = 0,    /* key frame times (int), ended by -1, or by -2 to loop;
                              the tracks after it until the next KEYS use them */
    ANIMTRACK_CURRENT = 1, /* int per key -> AnimState::current */
    ANIMTRACK_POS_X = 2,   /* float per key -> pos[n].x (y, z: 3, 4) */
    ANIMTRACK_POS_Y = 3,
    ANIMTRACK_POS_Z = 4,
    ANIMTRACK_ROT_X = 5,   /* rot[n], wrapped as an angle */
    ANIMTRACK_ROT_Y = 6,
    ANIMTRACK_ROT_Z = 7,
    ANIMTRACK_SCALE_X = 8, /* scale[n] */
    ANIMTRACK_SCALE_Y = 9,
    ANIMTRACK_SCALE_Z = 10,
    ANIMTRACK_VALUE = 11,  /* value[n] */
    ANIMTRACK_VALUE4 = 12, /* data itself -> AnimState::value4, set once */
    ANIMTRACK_END = 13
};

typedef struct AnimEntry {
    char type;
    unsigned char pad[3];
    union {
        const void *data;
        const int *ints;     /* KEYS, CURRENT */
        const float *floats; /* the other tracks */
    };
    int Spawn();
} AnimEntry;

#endif
