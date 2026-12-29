#ifndef GAME_HUDMANAGER_H
#define GAME_HUDMANAGER_H

#include "game/FlowScene.h"
#include "game/types/clCTaskManager.h"
#include "game/types/clCDispInterface.h"

/*
 * HUD manager: its task list (count-down numbers, result overlays) at +0x00
 * and 23 part slots at +0x10.
 */

extern "C++" {
}

/* The part slots (HudManager::parts, RegisterOverlay's kind), named after
 * the display CreatePart makes for them. The UNUSED slots get no part in
 * this build, though the race scenes still register some of them. */
enum HudPartId {
    HUD_ENEMY_FACE = 0,
    HUD_UNUSED_1 = 1,
    HUD_UNUSED_2 = 2,
    HUD_LAP = 3,
    HUD_RANK = 4,
    HUD_RECORD = 5,
    HUD_TIMER = 6,
    HUD_UNUSED_7 = 7,
    HUD_COIN = 8,
    HUD_TITLE = 9,
    HUD_COURSE = 10,
    HUD_FACE_RANK = 11,
    HUD_RIVALS = 12,
    HUD_UNUSED_13 = 13,
    HUD_UNUSED_14 = 14,
    HUD_UNUSED_15 = 15,
    HUD_UNUSED_16 = 16,
    HUD_UNUSED_17 = 17,
    HUD_UNUSED_18 = 18,
    HUD_UNUSED_19 = 19,
    HUD_UNUSED_20 = 20,
    HUD_NAME = 21,
    HUD_CARD_NO = 22,
    HUD_PART_COUNT = 23
};

struct HudManager {
    std::auto_ptr<clCTaskManager> list;
    int phase;
    int warnSecond;
    struct PathManager *path; /* HUDInitView's constructor argument; the course and mirror
                               * displays are pointed at it */
    clCDispInterface *parts[HUD_PART_COUNT];
    int lap;
    float timeLeft;
    float bestLapTime; /* SetBestLapTime; no reader in this build */
    float lapTime;
    int style;
    clCDispInterface *CreatePart(int idx, unsigned char force);
    void DrawMasked(unsigned int mask);
    void DrawAll();
    /* Slides one part out after `delay` frames. */
    void HidePart(int i, int delay) {
        if (parts[i]) {
            parts[i]->Start(delay);
        }
    }
    void HideAll();
    ~HudManager();
    void SetLapTime(float v);
    void SetTimeLeft(float v);
    void SetScale(float);
    void SetSpeedPercent(float);
    void SetKartSpeed(float);
    void FrameUpdate();
    void RegisterOverlay(int kind, unsigned char flag = 0);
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
