#ifndef GAME_HUDMANAGER_H
#define GAME_HUDMANAGER_H

/*
 * HUD manager (built by HUD_Init.c): a FlowSceneList at +0x00 and 23 HUD
 * part slots at +0x10.
 */

#include "game/FlowScene.h"

struct HudPart {
    virtual ~HudPart();
    virtual void Update();
    virtual void Draw();
    virtual void SetDelay(int n);
};

struct HudManager {
    VHolder<FlowSceneList> list;
    int phase;
    int warnSecond;
    int mode;
    HudPart *parts[23];
    int lap;
    float timeLeft;
    float bestLapTime; /* HudManager_SetBestLapTime; no reader in this build */
    float lapScale;
    int style;
    HudPart *CreatePart(int idx, unsigned char force);
    void DrawMasked(unsigned int mask);
    void DrawAll();
    void Delay(int i, int n) {
        if (parts[i]) {
            parts[i]->SetDelay(n);
        }
    }
    void HideAll();
    ~HudManager();
    void SetLapScale(float v);
    void SetSpeed(float v);
};

#endif
