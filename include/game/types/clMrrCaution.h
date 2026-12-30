#ifndef GAME_CLMRRCAUTION_H
#define GAME_CLMRRCAUTION_H
#include "game/FlowScene.h"
#include "game/GameIds.h"
struct clMrrCaution {
    virtual ~clMrrCaution();
    int kart, layer;
    float x, y, scale;
    std::auto_ptr<clIntCounter> fade;
    clMrrCaution(int kartSlot, int drawLayer) : kart(kartSlot), layer(drawLayer), x(0.0f), y(0.0f), scale(1.0f), fade(new clIntCounter) {
        fade->Set(0, 255, 5);
    }
    void SetPosition(float px,float py) { x=px; y=py; }
    static void ShowYX(ResCtrl &r,float py,float px,float pz) {
        r.centered=1; r.x=px; r.y=py; r.z=pz;
    }
    void Draw(unsigned char visible) {
        ResCtrl r;
        int l = layer;

        float s = scale;
        r.resId = RES_NAM_TARGET_FRAME_RED;
        ShowYX(r,y,x,1.0f);
        r.SetScale(s);
        if (visible) r.DrawOnce(l);
        fade->Step();
        if (fade->Done()) {
            if (fade->Value() == 255) fade->Set(255,0,5);
            else fade->Set(0,255,5);
        }
    }
};
#endif
