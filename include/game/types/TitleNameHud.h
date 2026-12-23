#ifndef GAME_TYPES_TITLENAMEHUD_H
#define GAME_TYPES_TITLENAMEHUD_H

#include "game/types/HudPart.h"

/* Declare before including (each user already does): clFloatCounter, VHolder, name */

struct TitleNameHud : HudPart {
    int layer;
    int sprites[24];
    int count;
    int state;
    int title;
    int pad_78;
    int pad_7C;
    std::auto_ptr<clFloatCounter> slide;
    std::auto_ptr<clFloatCounter> scale;
    char name[0x200];
    float xs[22];
    TitleNameHud(int layer_);
    ~TitleNameHud();
    void Update();
    void Draw();
    void SetDelay(int n);
    virtual void _key();
};

#endif /* GAME_TYPES_TITLENAMEHUD_H */
