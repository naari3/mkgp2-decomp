#ifndef GAME_SPRITEPAIROWNER_H
#define GAME_SPRITEPAIROWNER_H
#include "game/FlowScene.h"
#include "game/types/Sprite.h"
struct SpritePairOwner {
    Sprite *sprites[2];
    int handles[2];
    int resources[2];
    float alpha, speed;
    SpritePairOwner(int back, int front, int backHandle, int frontHandle, int layer);
    ~SpritePairOwner();
    void Tick();
    void Reset();
};
extern "C" {
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_SetPos(int, float, float);
void SpriteAnim_Draw(Sprite *);
unsigned char Sprite_AdvanceAnim(Sprite *, float);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_Destroy(int);
void SpriteAnim_SetFlag(Sprite *, int);
void ResCtrl_Clear(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
extern const float lbl_806DB9D8, lbl_806DB9DC, lbl_806DB9E0, lbl_806DB9E4;
}
#endif
