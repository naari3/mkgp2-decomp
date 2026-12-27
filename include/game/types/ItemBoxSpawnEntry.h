#ifndef GAME_TYPES_ITEMBOXSPAWNENTRY_H
#define GAME_TYPES_ITEMBOXSPAWNENTRY_H

/* One row of a course's item box table (game/ItemBoxSpawn.cpp; the
 * tables are in clGame.cpp): flags bit 0 = no height (the box drops to the
 * ground), bit 1 = end of the table. */
typedef struct ItemBoxSpawnEntry {
    float x, y, z;
    unsigned int flags;
} ItemBoxSpawnEntry;

#endif /* GAME_TYPES_ITEMBOXSPAWNENTRY_H */
