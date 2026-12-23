#ifndef GAME_HUDMANAGER_H
#define GAME_HUDMANAGER_H

/*
 * HUD manager (built by HUD_Init.c): a FlowSceneList at +0x00 and 23 HudManager
 * part slots at +0x10.
 */

#include "game/FlowScene.h"

#include "game/types/HudPart.h"

struct HudManager {
    VHolder<FlowSceneList> list;
    int phase;
    int warnSecond;
    struct PathManager *path; /* HUD_Init's argument; the course and mirror
                               * displays are pointed at it */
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
    HudManager(struct PathManager *path);
    bool ResultOverlayDone() const;
    void ShowTimeUp();
    void ShowChallengeResult(unsigned char active, int unused, int mode);
    void ShowFinish();
    void ShowFinalLap();
    void SetCoinCount(int value);
    void SetBestLapTime(float time);
};

#endif
