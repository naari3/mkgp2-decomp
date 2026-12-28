#ifndef GAME_SPRITEGROUPCREATE_H
#define GAME_SPRITEGROUPCREATE_H

/* The free functions of SpriteAnimHandle.cpp. */

struct SpriteAnimHandle;

extern "C" {

unsigned char IsCardPlayAvailable(void);
/* Unless *out is set: a new handle for *resource, with mode as the sprite's flag, at x, y. */
void SpriteGroup_CreateOrInit(struct SpriteAnimHandle **out, const int *resource, int mode, float x, float y);
unsigned char VsBonus_IsEnabled(void);

}

#endif /* GAME_SPRITEGROUPCREATE_H */
