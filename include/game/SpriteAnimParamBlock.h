#ifndef GAME_SPRITEANIMPARAMBLOCK_H
#define GAME_SPRITEANIMPARAMBLOCK_H

/* The C-linkage sprite-animation handle functions (SpriteAnimParamBlock.cpp),
 * as defined there. */

struct SpriteAnimHandle;

#ifdef __cplusplus
extern "C" {
#endif

void SpriteAnimParamBlock_SetAnimParamCached(struct SpriteAnimHandle *block, int oldParam, int newParam);
void SpriteAnimHandle_Flush(struct SpriteAnimHandle *self);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SPRITEANIMPARAMBLOCK_H */
