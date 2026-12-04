#ifndef GAME_TYPES_CLFACEEFFECT_H
#define GAME_TYPES_CLFACEEFFECT_H
/* clFaceEffect (game/FaceEffect.cpp): the reaction icon (tears, sweat,
 * pencil scribble, ...) drawn on a rival's face icon. */
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/Sprite.h"
struct clNormal3D;
extern "C" {
unsigned char SpriteAnim_IsPlaying(Sprite *s);
void Sprite_SetAnimTime(Sprite *s, float t);
}

class clFaceEffect {
public:
    virtual ~clFaceEffect();
    KartDriver *kart;
    int prio;
    float x, y;
    float scale;
    Sprite *sprL;
    Sprite *sprR;
    unsigned char animOn;
    int mode;
    int timer;
    int resId;
    int state;
    int counter;
    float glow;
    float glowSpeed;
    int i40;
    int sub;
    clNormal3D *model;
    float penX, penY, penAlpha, penRot;
    float alpha;

    clFaceEffect(KartDriver *k, int p);
    bool IsIdle();
    void Hide();
    void FadeOut();
    void Request(int m);
    void Force(int m);
    void SetMode(int m);
    void UpdateSpecial(unsigned char draw, float px, float py);
    void Dummy(unsigned char draw);
    void Update(unsigned char draw);
    void UpdateIcon(unsigned char draw, float px, float py);

    void UpdateSprites(unsigned char draw, float px, float py) {
        ItemEffectBus *st = kart->itemBus;
        if (!SpriteAnim_IsPlaying(sprL)) {
            animOn = 0;
        }
        unsigned long long b = st->mask;
        b |= st->snapshot;
        if (b & 0x10000) {
            Sprite_SetAnimTime(sprL, 0.0f);
            Sprite_SetAnimTime(sprR, 0.0f);
            animOn = 1;
        }
        if (draw == 1) {
            sprL->alpha = 1.0f;
            sprR->alpha = 1.0f;
        } else {
            sprL->alpha = 0.0f;
            sprR->alpha = 0.0f;
        }
        sprL->SetPos(px, py);
        sprR->SetPos(px, py);
        sprL->SetScale(scale, scale);
        sprR->SetScale(-scale, scale);
    }
};

#endif /* GAME_TYPES_CLFACEEFFECT_H */
