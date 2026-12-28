#ifndef GAME_TYPES_ANIMIDS_H
#define GAME_TYPES_ANIMIDS_H

/* Three anim ids, one per sprite of clFlowClass's class tiles (50, 100 and
 * 150 cc), copied from a const table so that they can be indexed. */
typedef struct AnimIds {
    int values[3];
} AnimIds;

#endif /* GAME_TYPES_ANIMIDS_H */
