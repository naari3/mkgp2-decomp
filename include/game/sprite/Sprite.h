#ifndef GAME_SPRITE_SPRITE_H
#define GAME_SPRITE_SPRITE_H

/* The animated 2D sprite functions (src/game/sprite/Sprite.cpp). The
 * object is struct Sprite (game/types/Sprite.h). Only the functions other files call are declared here. clFlowGpPlease.cpp
 * (int key and value for Sprite_SetAnimParam) keeps its own prototype. */

#include "game/types/Sprite.h"

extern "C" {

struct SpriteAnimSample;

/* The sprite system and the animation resources. */
int SpriteSystem_EnsureInit(void);
int SpriteSystem_Begin(void);
int SpriteSystem_End(unsigned char force);
int SpriteSystem_ReleaseResources(void);

/* Construction and destruction (the C++ constructors and destructor of
 * struct Sprite are these functions). */
struct Sprite *Sprite_CreateWithParams(struct Sprite *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5);
void *Sprite_Destroy(struct Sprite *self, short deleteFlag);

/* Playback. */
int Sprite_SetAnimParam(struct Sprite *, short key, const short value);

/* The immediate sprite slot (SprSlot_Create, then the setters, then
 * SprSlot_Commit). */
void SprSlot_Create(int id, int layer, short addR, short addG, short addB);
void SprSlot_SetPos(float x, float y);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_Commit(void);
void SprSlot_ClearAll(void);

}

#endif /* GAME_SPRITE_SPRITE_H */
