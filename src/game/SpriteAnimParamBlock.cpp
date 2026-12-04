/*
 * SpriteAnimParamBlock / SpriteAnimHandle (0x8023EF38..0x8023F444): a Sprite
 * with a cached copy of its animation parameters. One C++ file (GC/1.3.2,
 * -Cpp_exceptions on): the three C-linkage ParamBlock functions, then
 * SpriteAnimHandle's Flush, deleting destructor and constructor (joined
 * 12-04 from SpriteAnimParamBlock.c, SpriteAnimHandleFlush.cpp,
 * SpriteAnimHandleDestroy.cpp and SpriteAnimHandleCtor.cpp).
 *
 * SpriteAnimParamBlock_SetKey             @ 0x8023EF38 (size 0x8C)
 * SpriteAnimParamBlock_SetAnimParamCached @ 0x8023EFC4 (size 0x98)
 * SpriteAnimParamBlock_Reload             @ 0x8023F05C (size 0x16C)
 *
 * SpriteAnimParamBlock:
 *   +0x00 : Sprite* sprite (0 = unbound)
 *   +0x04 : s16 keys[50]   (-1 terminated)
 *   +0x68 : s16 params[50] (cached anim params, mirrors keys layout)
 *
 * In Reload the flush and template-copy loops are inline helpers; the
 * copy loop is a flat 50-element loop that CW unrolls 5x (ctr=10), which
 * leaves the dead `li r4,0` / `addi r4,r4,4` index update seen in the
 * target (the same fragment appears in SpriteAnimHandle_Create /
 * SpriteGroup_CreateOrInit). Inlining the flush loop also gives the
 * target's i=r31 / cursor=r30 register assignment.
 */

typedef struct SpriteAnimRes {
    unsigned char pad00[0x1C];
    short *params; /* +0x1C */
} SpriteAnimRes;

#include "game/types/Sprite.h"

#include "game/types/SpriteAnimParamBlock.h"
#define SPRITE_HANDLE_OUTLINE
#include "game/SpriteAnimHandle_private.h"

extern "C" {

extern void Sprite_SetAnimParam(Sprite *sprite, short oldParam, short newParam);
extern void SpriteAnim_Release(Sprite *sprite);
extern void SpriteAnim_Load(Sprite *sprite, int arg, int a, int b);


void SpriteAnimParamBlock_SetKey(SpriteAnimParamBlock *block, int key, int param) {
    int i;

    if (block->sprite) {
        for (i = 0; i < 50; i++) {
            if (block->keys[i] == -1) {
                break;
            }
            if (key == block->keys[i]) {
                Sprite_SetAnimParam(block->sprite, block->params[i], param);
                block->params[i] = param;
                break;
            }
        }
    }
}

void SpriteAnimParamBlock_SetAnimParamCached(SpriteAnimParamBlock *block, int oldParam, int newParam) {
    int i;

    if (block->sprite) {
        for (i = 0; i < 50; i++) {
            if (block->keys[i] == -1) {
                break;
            }
            if (oldParam == block->params[i]) {
                Sprite_SetAnimParam(block->sprite, oldParam, newParam);
                block->params[i] = newParam;
                break;
            }
        }
    }
}

static inline void SpriteAnimParamBlock_Flush(SpriteAnimParamBlock *block) {
    int i;

    if (block->sprite) {
        for (i = 0; i < 50; i++) {
            if (block->keys[i] == -1) {
                break;
            }
            if (block->params[i] != block->keys[i]) {
                Sprite_SetAnimParam(block->sprite, block->params[i], block->keys[i]);
                block->params[i] = block->keys[i];
            }
        }
        SpriteAnim_Release(block->sprite);
    }
}

static inline void SpriteAnimParamBlock_LoadKeys(SpriteAnimParamBlock *block) {
    int i;
    short *src;

    src = ((SpriteAnimRes *)block->sprite->data)->params;
    for (i = 0; i < 50; i++) {
        block->keys[i] = src[i];
        block->params[i] = src[i];
        if (src[i] == -1) {
            break;
        }
    }
}

void SpriteAnimParamBlock_Reload(SpriteAnimParamBlock *block, int arg) {
    SpriteAnimParamBlock_Flush(block);
    if (block->sprite) {
        SpriteAnim_Load(block->sprite, arg, 1, 0);
        SpriteAnimParamBlock_LoadKeys(block);
    }
}
}

extern "C" void SpriteAnimHandle_Flush(SpriteAnimHandle *self) {
    if (self->sprite) {
        SpriteAnimHandle *cursor;
        int i;
        for (i = 0, cursor = self; i < 50; ++i, cursor = (SpriteAnimHandle *)((char *)cursor + 2)) {
            if (cursor->keys[0] == -1) break;
            if (cursor->params[0] != cursor->keys[0]) {
                Sprite_SetAnimParam(self->sprite, cursor->params[0], cursor->keys[0]);
                cursor->params[0] = cursor->keys[0];
            }
        }
        SpriteAnim_Release(self->sprite);
    }
}

extern "C" SpriteAnimHandle *SpriteAnimHandle_Destroy(SpriteAnimHandle *self, short flag) {
    if (self) {
        self->Flush();
        if (self->sprite) {
            Sprite_Destroy(self->sprite, 1);
            self->sprite = 0;
        }
        if (flag > 0) MemoryManager_TimedFree(self);
    }
    return self;
}

SpriteAnimHandle::SpriteAnimHandle(int resource) : sprite(0) {
        sprite = new Sprite(resource, 1, 0);
        short *src = ((HandleSpriteView *)sprite)->res->params;
        for (int i = 0; i < 50; ++i) {
            keys[i] = src[i];
            params[i] = src[i];
            if (src[i] == -1) break;
        }
    }
