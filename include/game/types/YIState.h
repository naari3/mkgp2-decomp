#ifndef GAME_TYPES_YISTATE_H
#define GAME_TYPES_YISTATE_H

#include "game/types/clCamera.h"
#include "game/clGame.h"
#include "dolphin/mtx.h"
#include "game/RaceSound.h"
#include "game/SoundIds.h"

/* The Yoshi cup courses' ambient sounds (clMapEffectYI): one before the
 * start that fades out once the race runs, and sounds the camera sets off
 * in one area of the short course and two areas of the long one. */
struct YIState {
    unsigned char introSeOn;
    float introSeVolume;
    unsigned char shortSeOn;
    int unused0C; /* never used */
    unsigned char loopSeOn;
    float loopSeVolume;
    unsigned char timedSeOn;
    float timedSeVolume;
    int shortSeFrames;
    int timedSeFrames;
    int unused28; /* never used */
    int unused2C; /* cleared, never read */

    YIState() {
        shortSeFrames = 0;
        timedSeFrames = 0;
        unused2C = 0;
        introSeOn = 0;
        shortSeOn = 0;
        loopSeOn = 0;
        timedSeOn = 0;
        loopSeVolume = 0.0f;
        timedSeVolume = 0.0f;
    }

    ~YIState() {
        if (introSeOn == 1) {
            SoundMgr_Stop(SE_AMBIENCE_YI);
        }
        if (timedSeOn == 1) {
            SoundMgr_Stop(0x3F);
        }
        if (loopSeOn == 1) {
            SoundMgr_Stop(0x40);
        }
        if (shortSeOn == 1) {
            SoundMgr_Stop(0x3B);
        }
    }

    void Update();
};

static inline float QuadCross(float edgeX, float posZ, float edgeZ, float posX) {
    return edgeX * posZ - edgeZ * posX;
}

static inline unsigned char InQuad(const float (*q)[2], const Vec *p) {
    float z0, x3, z3, x2, z2, pz, px, x1, z1, x0;
    x0 = q[0][0]; px = p->x; z0 = q[0][1]; z1 = q[1][1]; x1 = q[1][0]; pz = p->z;
    if ((QuadCross(x1 - x0, pz - z0, z1 - z0, px - x0) <= 0.0f) == 0) {
        return 0;
    }
    z2 = q[2][1]; x2 = q[2][0];
    if ((QuadCross(x2 - x1, pz - z1, z2 - z1, px - x1) <= 0.0f) == 0) {
        return 0;
    }
    z3 = q[3][1]; x3 = q[3][0];
    if ((QuadCross(x3 - x2, pz - z2, z3 - z2, px - x2) <= 0.0f) == 0) {
        return 0;
    }
    if ((QuadCross(x0 - x3, pz - z3, z0 - z3, px - x3) <= 0.0f) == 0) {
        return 0;
    }
    return 1;
}

inline void YIState::Update() {
    Vec pos;

    if (!IsRaceStarted()) {
        if (!introSeOn) {
            SoundMgr_PlaySE(SE_AMBIENCE_YI);
            introSeOn = 1;
            introSeVolume = 1.0f;
        }
    } else if (introSeOn == 1) {
        introSeVolume -= 0.003f;
        SoundMgr_SetVolumeScale(SE_AMBIENCE_YI, introSeVolume);
        if (introSeVolume <= 0.0f) {
            introSeOn = 0;
            SoundMgr_Stop(SE_AMBIENCE_YI);
        }
    }
    GetCourseScene3D()->GetEyePosition(&pos);
    if (!g_longRoundFlag) {
        if (InQuad(kYIShortRoundSoundQuad, &pos) == 1) {
            if (++shortSeFrames >= 0x78) {
                shortSeFrames = 0;
            }
            if (shortSeFrames == 0x1A) {
                SoundMgr_PlaySE(0x3B);
            }
        }
    } else {
        if (InQuad(kYILongLoopQuad, &pos) == 1) {
            if (!loopSeOn) {
                SoundMgr_PlaySE(0x40);
                loopSeOn = 1;
            } else if (loopSeVolume < 1.0f) {
                loopSeVolume += 0.005f;
                if (loopSeVolume >= 1.0f) {
                    loopSeVolume = 1.0f;
                }
                SoundMgr_SetVolumeScale(0x40, loopSeVolume);
            }
        } else if (loopSeOn == 1) {
            loopSeVolume -= 0.003f;
            SoundMgr_SetVolumeScale(0x40, loopSeVolume);
            if (loopSeVolume <= 0.0f) {
                loopSeOn = 0;
                SoundMgr_Stop(0x40);
            }
        }
        if (InQuad(kYILongTimerQuad, &pos) == 1) {
            timedSeFrames++;
            if (timedSeFrames >= 0x168) {
                SoundMgr_Stop(0x3F);
                timedSeOn = 0;
                timedSeFrames = 0;
            }
            if (timedSeFrames > 0x96) {
                if (!timedSeOn) {
                    SoundMgr_PlaySE(0x3F);
                    timedSeOn = 1;
                    timedSeVolume = 1.0f;
                } else if (timedSeVolume < 1.0f) {
                    timedSeVolume += 0.005f;
                    if (timedSeVolume >= 1.0f) {
                        timedSeVolume = 1.0f;
                    }
                    SoundMgr_SetVolumeScale(0x3F, timedSeVolume);
                }
            }
        } else if (timedSeOn == 1) {
            timedSeVolume -= 0.003f;
            SoundMgr_SetVolumeScale(0x3F, timedSeVolume);
            if (timedSeVolume <= 0.0f) {
                timedSeOn = 0;
                SoundMgr_Stop(0x3F);
            }
        }
    }
}

#endif /* GAME_TYPES_YISTATE_H */
