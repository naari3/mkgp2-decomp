#ifndef GAME_TYPES_MOVETEXDESC_H
#define GAME_TYPES_MOVETEXDESC_H

/* A course material whose texture scrolls (sMoveTex* for clMoveTex): the
 * material name and its u and v scroll. */
typedef struct MoveTexDesc {
    const char *name;
    float u;
    float v;
} MoveTexDesc;

#endif /* GAME_TYPES_MOVETEXDESC_H */
