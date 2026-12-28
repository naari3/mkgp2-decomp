#ifndef GAME_SPRITE_SPRITE_H
#define GAME_SPRITE_SPRITE_H

/* The animated 2D sprite functions (src/game/sprite/Sprite.cpp). The
 * object is struct Sprite (game/types/Sprite.h); the C code calls it
 * SpriteAnim. Only the functions other files call are declared here.
 *
 * The callers' view decides three return types: Sprite_AdvanceAnim,
 * SpriteAnim_IsPlaying and SpriteAnim_IsPlaying2 return unsigned char,
 * and SpriteAnim_SetFlag takes the flag as an int. clCSPartsConquer.cpp casts
 * its sample id to short (the conversion its caller code shows);
 * clFlowGpPlease.cpp (int key and value for Sprite_SetAnimParam) keeps its
 * own prototype. */

#include "game/types/Sprite.h"

#ifdef __cplusplus
extern "C" {
#endif

struct SpriteAnimSample;

/* The sprite system and the animation resources. */
int SpriteSystem_EnsureInit(void);
int SpriteSystem_Begin(void);
int SpriteSystem_End(unsigned char force);
int SpriteSystem_ReleaseResources(void);

/* Construction and destruction (the C++ constructors and destructor of
 * struct Sprite are these functions). */
struct Sprite *Sprite_InitWithAnim(struct Sprite *s, int id, unsigned char preload, short *params);
struct Sprite *SpriteAnim_Create(struct Sprite *s, int id, unsigned char flag, float x, float y);
struct Sprite *Sprite_CreateWithParams(struct Sprite *s, int id, unsigned char flag, float c0, float c1, float c2, float c3, float c4, float c5);
void *Sprite_Destroy(struct Sprite *self, short deleteFlag);
void Sprite_SetupAnim(struct Sprite *s, int id, unsigned char preload, short *params);
unsigned char SpriteAnim_Load(struct Sprite *s, int id, unsigned char preload, short *params);
int SpriteAnim_Preload(struct Sprite *s);
int SpriteAnim_Release(struct Sprite *s);

/* Playback. */
unsigned char Sprite_AdvanceAnim(struct Sprite *s, float dt);
int SpriteAnim_Draw(struct Sprite *s);
unsigned char SpriteAnim_IsPlaying(struct Sprite *s);
unsigned char SpriteAnim_IsPlaying2(struct Sprite *s);
unsigned char SpriteAnim_IsLooping(struct Sprite *s);
int SpriteAnim_SetFlag(struct Sprite *s, int flag);
float SpriteAnim_GetTime(struct Sprite *s);
float SpriteAnim_GetLength(struct Sprite *s);
int Sprite_SetAnimTime(struct Sprite *s, float t);
int SpriteAnim_SeekEnd(struct Sprite *s);
const char *SpriteAnim_GetName(struct Sprite *s);
unsigned char SpriteAnim_Sample(struct Sprite *s, int wanted, struct SpriteAnimSample *out);
short *SpriteAnim_FindParam(struct Sprite *s, short key);
int Sprite_SetAnimParam(struct Sprite *, short key, const short value);

/* The immediate sprite slot (SprSlot_Create, then the setters, then
 * SprSlot_Commit). */
void SprSlot_Create(int id, int layer, short a, short b, short c);
void SprSlot_SetPos(float x, float y);
void SprSlot_SetScale(float x, float y);
void SprSlot_SetColor(float r, float g, float b, float a);
void SprSlot_Commit(void);
void SprSlot_ClearAll(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITE_SPRITE_H */
