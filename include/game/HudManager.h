#ifndef GAME_HUDMANAGER_H
#define GAME_HUDMANAGER_H

/*
 * HUD manager: its task list (count-down numbers, result overlays) at +0x00
 * and 23 part slots at +0x10.
 */

#include "game/FlowScene.h"
extern "C++" {
#include "game/types/clCTaskManager.h"
}

#include "game/types/HudPart.h"

struct HudManager {
    std::auto_ptr<clCTaskManager> list;
    int phase;
    int warnSecond;
    struct PathManager *path; /* HUD_Init's argument; the course and mirror
                               * displays are pointed at it */
    HudPart *parts[23];
    int lap;
    float timeLeft;
    float bestLapTime; /* SetBestLapTime; no reader in this build */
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
    void SetScale(float);
    void SetSpeedPercent(float);
    void SetKartSpeed(float);
    void FrameUpdate();
    void RegisterOverlay(int kind, unsigned char flag);
    void SetRacePosition(int pos);
    void SetTotalLaps(int laps);
    void SetCurrentLap(int lap);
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
