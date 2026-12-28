#ifndef GAME_SPRITEANIMHANDLE_PRIVATE_H
#define GAME_SPRITEANIMHANDLE_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
#include "game/types/SpriteAnimData.h"
extern "C" {
#include "game/types/operator_new.h"
}
/* A Sprite with a cached copy of its animation parameters (0xCC bytes):
 * keys are the values to show, params what the sprite has now; Flush pushes
 * the changed ones. Constructor SpriteAnimHandle::SpriteAnimHandle(int), deleting destructor
 * ~SpriteAnimHandle. */
struct SpriteAnimHandle {
    Sprite *sprite;
    short keys[50];
    short params[50];
    ~SpriteAnimHandle();
    SpriteAnimHandle(int resource);
    /* Fill keys and params from the sprite's own list. (Reload expands this;
     * the constructor has the loop written out.) */
    void LoadKeys() {
        short *src = sprite->data->params;
        for (int i = 0; i < 50; ++i) {
            keys[i] = src[i];
            params[i] = src[i];
            if (src[i] == -1) break;
        }
    }
    void Flush();
    void SetKey(int key, int param);
    void SetAnimParamCached(int oldParam, int newParam);
    void Reload(int arg);
    void SetCharaGroupFrame(const int &which, int index);
    void SetSpecialCharaCards(int res);
};
#endif
