#ifndef GAME_TIRESPRITE_H
#define GAME_TIRESPRITE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void TireSprite_Load(void);
struct TireSprite;
void TireSprite_Queue(struct TireSprite *s);

#ifdef __cplusplus
}
#endif

#endif /* GAME_TIRESPRITE_H */
