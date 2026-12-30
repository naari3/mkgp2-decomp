#ifndef GAME_SPRITEGROUPCREATE_H
#define GAME_SPRITEGROUPCREATE_H

/* The free functions of SpriteAnimHandle.cpp. */

struct SpriteAnimHandle;
struct Sprite;
struct SpriteResourceId;

unsigned char IsCardPlayAvailable(void);
/* Unless *out is set: a new handle for *resource, with mode as the sprite's flag, at x, y. */
void SpriteGroup_CreateOrInit(struct SpriteAnimHandle **out, const int *resource, int mode, float x, float y);
unsigned char VsBonus_IsEnabled(void);
/* Unless *self is set: a new sprite of *resource at x, y, looping if loop. */
void Sprite_CreateOnce(struct Sprite **self, const struct SpriteResourceId *resource, int loop, float x, float y);

#endif /* GAME_SPRITEGROUPCREATE_H */
