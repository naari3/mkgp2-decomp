#ifndef GAME_SPRITE_SPRITE_H
#define GAME_SPRITE_SPRITE_H

/* The animated 2D sprite functions (src/game/sprite/Sprite.cpp and
 * src/game/sprite/SpriteAnimData.cpp). The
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
struct SpriteAnimData;
SpriteAnimData *SpriteAnimData_Load(const char *name, unsigned char preload, short *params);
int SpriteAnimData_Preload(SpriteAnimData *d);
int SpriteAnimData_Free(SpriteAnimData *d);

/* Playback. Sprite_SetAnimParam replaces the first parameter of the
 * sprite's file equal to key with value: 1 if one was found, 0 if not or
 * without a file. */
int Sprite_SetAnimParam(struct Sprite *s, short key, const short value);

/* The immediate sprite slot (SprSlot_Create, then the setters, then
 * SprSlot_Commit). */
void SprSlot_Create(int id, int layer, short addR, short addG, short addB);
void SprSlot_SetPos(float x, float y);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_SetColorOffset(short r, short g, short b, short a);
void SprSlot_SetUV(void *uv);
void SprSlot_Commit(void);
void SprSlot_ClearAll(void);

}

#endif /* GAME_SPRITE_SPRITE_H */
