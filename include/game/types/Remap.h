#ifndef GAME_TYPES_REMAP_H
#define GAME_TYPES_REMAP_H

/* A sprite anim id remap (g_spriteAnimRegionRemap, ended by from == -1; the
 * table holds only the end mark). */
typedef struct Remap {
    int from;
    int to;
} Remap;

#endif /* GAME_TYPES_REMAP_H */
