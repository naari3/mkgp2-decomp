#ifndef GAME_SHARED_UNUSED_VECS_H
#define GAME_SHARED_UNUSED_VECS_H

/* Three vectors, (0, 0, -300) and two zero ones, that some shared header
 * defined as a static const: units that included it carry their own copy
 * in .rodata, next to the speed curves of game/speed_curves.h. Nothing
 * reads them. */
static const float sSharedUnusedVecs[9] = { 0.0f, 0.0f, -300.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f };

#endif
