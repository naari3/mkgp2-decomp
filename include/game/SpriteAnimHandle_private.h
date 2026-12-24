#ifndef GAME_SPRITEANIMHANDLE_PRIVATE_H
#define GAME_SPRITEANIMHANDLE_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
struct HandleAnimResource { char pad[0x1c]; short *params; };
struct HandleSpriteView { char pad[0x28]; HandleAnimResource *res; };
extern "C" {
#include "game/MemoryManager_Alloc.h"
}
/* A Sprite with a cached copy of its animation parameters (0xCC bytes):
 * keys are the values to show, params what the sprite has now; Flush pushes
 * the changed ones. Constructor SpriteAnimHandle_Create, deleting destructor
 * SpriteAnimHandle_Destroy. */
struct SpriteAnimHandle {
    Sprite *sprite;
    short keys[50];
    short params[50];
    ~SpriteAnimHandle();
#ifndef SPRITE_HANDLE_OUTLINE
    SpriteAnimHandle(int resource) : sprite(0) {
        sprite = new Sprite(resource, 1, 0);
        short *src = ((HandleSpriteView *)sprite)->res->params;
        for (int i = 0; i < 50; ++i) {
            keys[i] = src[i];
            params[i] = src[i];
            if (src[i] == -1) break;
        }
    }
    SpriteAnimHandle(const int *source) : sprite(0) {
        int resource = *source;
        sprite = new Sprite(resource, 1, 0);
        short *src = ((HandleSpriteView *)sprite)->res->params;
        for (int i = 0; i < 50; ++i) {
            keys[i] = src[i];
            params[i] = src[i];
            if (src[i] == -1) break;
        }
    }
#else
    SpriteAnimHandle(int resource);
#endif
    void Flush() {
        if (sprite) {
            for (int i = 0; i < 50; ++i) {
                if (keys[i] == -1) break;
                if (params[i] != keys[i]) {
                    Sprite_SetAnimParam(sprite, params[i], keys[i]);
                    params[i] = keys[i];
                }
            }
            SpriteAnim_Release(sprite);
        }
    }
#ifdef __cplusplus
    void SetKey(int key, int param);
    void SetAnimParamCached(int oldParam, int newParam);
    void Reload(int arg);
#endif
};
#endif
