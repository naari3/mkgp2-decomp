/* The race sound controller g_raceSound (the cup's BGM, the engine sound
 * of the kart nearest this cabinet's player, the item loops) and
 * the SoundMgr_ front end that the rest of the game calls: each wrapper does
 * nothing while the controller does not exist, and the SE starters are
 * suppressed while it is muted.
 *
 * Built with -inline deferred, which emits the functions in reverse source
 * order: the file reads from the constructor (0x8016C730) down to
 * Update (0x8016B32C).
 *
 * Names from the callers: StartRace when Lakitu's countdown releases the
 * karts, OnLap / OnFinalLap at a lap change, OnFinish(first place) at the
 * goal, SetReverseWarning from Lakitu's reverse-driving flag (SE 0x47).
 * Commands 6 to 8 start and stop the looping SEs 0xA8 (the speaker item),
 * 0xCA (the power-up items) and 0xBF, which SoundMgr_PlaySE_Positional and
 * SoundMgr_StopSE_OrSpecial route here as a count. */
#include "game/Clamp.h"
#include "game/types/RaceSound.h"
#include "dolphin/mtx.h"
#include "game/GameIds.h"

#include "game/types/Vec.h"
#include "game/types/KartDriver.h"
extern "C" {
#include "game/KartItem.h"
#include "game/StrPcbDevice.h"

#include "game/clGame.h"
unsigned char g_raceSoundFirstUpdate = 1;
RaceSound *g_raceSound;
/* the two BGM streams of each cup */
static const int kBgmIdList_Cup1[2] = { BGM_STG1, BGM_STG1_S };
static const int kBgmIdList_Cup2[2] = { BGM_STG2, BGM_STG2_S };
static const int kBgmIdList_Cup3[2] = { BGM_STG3, BGM_STG3_S };
static const int kBgmIdList_Cup4[2] = { BGM_STG4, BGM_STG4_S };
static const int kBgmIdList_Cup5[2] = { BGM_STG5, BGM_STG5_S };
static const int kBgmIdList_Cup6[2] = { BGM_STG6, BGM_STG6_S };
static const int kBgmIdList_Cup7[2] = { BGM_STG7, BGM_STG7_S };
static const int kBgmIdList_Cup8[2] = { BGM_STG8, BGM_STG8_S };
static const int kBgmIdList_CupsExtra[2] = { BGM_CHA_GAM, BGM_CHA_GAM };
static const int kBgmIdList_DefaultFallback[2] = { BGM_STG1, BGM_STG1_S };
#include "game/clsound/ClSound.h"
#include "game/RaceSound.h"
#include "game/types/operator_new.h"
#include "game/MtxTranslationInline.h"

/* RaceSound::Command's commands, one per wrapper below. */
enum RaceSoundCommand {
    RSCMD_START_RACE = 0,
    RSCMD_STOP = 1,
    RSCMD_LAP = 2,
    RSCMD_FINAL_LAP = 3,
    RSCMD_FINISH = 4,
    RSCMD_REVERSE_WARNING = 5,
    RSCMD_SPEAKER_LOOP = 6,
    RSCMD_POWERUP_LOOP = 7,
    RSCMD_DUCK_LOOP_BF = 8
};

/* The BGM request Command leaves in `mode` for Update to carry out over a
 * few frames (`phase`); Update sets it back to RSBGM_NONE when done. */
enum RaceSoundBgmRequest {
    RSBGM_NONE = 0,
    RSBGM_STOP = 1,        /* stop both streams */
    RSBGM_START = 2,       /* start the course stream */
    RSBGM_LAP = 3,         /* lap jingle (SE 0x49) */
    RSBGM_FINAL_LAP = 4,   /* start the final-lap stream, fade the course one */
    RSBGM_FINISH = 5,      /* SE 0x1E, fade everything */
    RSBGM_FINISH_ON = 6    /* the same with SE 0x1C (RaceSound_OnFinish(1)) */
};

RaceSound::RaceSound(unsigned char kind) {
    this->kind = kind;
    volume = ClSound_CardVolumeLevel(-1);
    switch (g_cupId) {
    case CUP_MR:
        bgm = kBgmIdList_Cup1;
        break;
    case CUP_DK:
        bgm = kBgmIdList_Cup2;
        break;
    case CUP_WC:
        bgm = kBgmIdList_Cup3;
        break;
    case CUP_PC:
        bgm = kBgmIdList_Cup4;
        break;
    case CUP_KP:
        bgm = kBgmIdList_Cup5;
        break;
    case CUP_RB:
        bgm = kBgmIdList_Cup6;
        break;
    case CUP_YI:
        bgm = kBgmIdList_Cup7;
        break;
    case CUP_DN:
        bgm = kBgmIdList_Cup8;
        break;
    case CUP_MR_CHALLENGE:
    case CUP_DK_CHALLENGE:
    case CUP_WC_CHALLENGE:
    case CUP_PC_CHALLENGE:
    case CUP_KP_CHALLENGE:
    case CUP_RB_CHALLENGE:
    case CUP_YI_CHALLENGE:
    case CUP_DN_CHALLENGE:
        bgm = kBgmIdList_CupsExtra;
        break;
    }
    if (bgm == 0) {
        bgm = kBgmIdList_DefaultFallback;
    }
    EndMode();
    speakerLoopOn = 0;
    speakerLoopFade = 0.0f;
    powerUpLoopOn = 0;
    powerUpLoopFade = 0.0f;
    level = 0;
    loopBFFade = 0.0f;
    duck = 1.0f;
    muted = 0;
    player = -1;
    g_raceSoundFirstUpdate = 1;
}

RaceSound::~RaceSound() {
    ClSound_Stop(0x40000050);
    ClSound_Stop(0x40000051);
    if (bgm) {
        StopBgm(0);
        StopBgm(1);
    }
    bgm = 0;
    ClSound_FadeOutGroup(2, 5);
    ClSound_FadeOutGroup(3, 5);
    ClSound_FadeOutGroup(4, 5);
    ClSound_FadeOutGroup(5, 5);
    ClSound_FadeOutGroup(6, 5);
    ClSound_FadeOutGroup(7, 5);
}

void RaceSound_StartRace(void) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_START_RACE, 0);
    }
}

void RaceSound_OnLap(void) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_LAP, 0);
    }
}

void RaceSound_OnFinalLap(void) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_FINAL_LAP, 0);
    }
}

void RaceSound_OnFinish(unsigned char on) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_FINISH, on != 0);
    }
}

void RaceSound_SetReverseWarning(unsigned char on) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_REVERSE_WARNING, on != 0);
    }
}

/* The next three start/stop the looping SEs 0xA8 (the tone-deaf speaker
 * item), 0xCA (the star and the other power-up items) and 0xBF (counted:
 * 0xBF plays while any request is open); Update fades them in and out and
 * ducks the BGM under them. */
void RaceSound_SetSpeakerLoop(unsigned char on) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_SPEAKER_LOOP, on != 0);
    }
}

void RaceSound_SetPowerUpLoop(unsigned char on) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_POWERUP_LOOP, on != 0);
    }
}

void RaceSound_CountDuckLoopBF(unsigned char on) {
    if (g_raceSound) {
        g_raceSound->Command(RSCMD_DUCK_LOOP_BF, on != 0);
    }
}

/* The SoundMgr_* calls pass to ClSound while a race's RaceSound exists, and
 * return 0 without one. PlaySE also stays silent (returning 1) while the race
 * sound is muted for the goal. */
unsigned char SoundMgr_PlaySE(int id) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted != 0) {
        return 1;
    }
    return SoundMgr_Play(id);
}

unsigned char SoundMgr_FadeOut(unsigned int id, unsigned char step) {
    if (g_raceSound == 0) {
        return 0;
    }
    return ClSound_FadeOut(id, step);
}

unsigned char SoundMgr_Stop(unsigned int id) {
    if (g_raceSound == 0) {
        return 0;
    }
    return ClSound_Stop(id);
}

unsigned char SoundMgr_IsActive(unsigned int id) {
    if (g_raceSound == 0) {
        return 0;
    }
    return ClSound_IsActive(id);
}

unsigned char SoundMgr_IsReady(unsigned int id) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 0;
    }
    return ClSound_IsReady(id);
}

unsigned char SoundMgr_SetPosXYZ(unsigned int id, float x, float y, float z) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetPosXYZ(id, x, y, z);
}

unsigned char SoundMgr_SetPos(unsigned int id, const Vec *pos) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetPos(id, pos);
}

unsigned char SoundMgr_SetPosNearest(unsigned int id, const Vec *points, int count) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetPosNearest(id, points, count);
}

unsigned char SoundMgr_SetVolumeScale(unsigned int id, float scale) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetVolumeScale(id, scale);
}

unsigned char SoundMgr_SetVolume(unsigned int id, unsigned char volume) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetVolume(id, volume);
}

unsigned char SoundMgr_SetPan(unsigned int id, unsigned char pan) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetPan(id, pan);
}

unsigned char SoundMgr_SetSurround(unsigned int id, unsigned char surround) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetSurround(id, surround);
}

unsigned char SoundMgr_SetPitch(unsigned int id, unsigned short pitch) {
    if (g_raceSound == 0) {
        return 0;
    }
    if (g_raceSound->muted) {
        return 1;
    }
    return ClSound_SetPitch(id, pitch);
}

unsigned char SoundMgr_Calc3DParams(unsigned int id, const Vec *position, unsigned char *volume,
                                    unsigned char *pan, unsigned char *surround) {
    if (g_raceSound == 0) {
        return 0;
    }
    return ClSound_Calc3DParams(id, position, volume, pan, surround);
}

/* Takes a race event (RSCMD_*): the start, stop, lap, final lap and finish
 * events set the BGM step that Update runs next (on: the finish with its own
 * sound); the reverse warning plays or stops at once; the loops are turned on
 * or off for Update (the 0xBF loop counts its requests). */
void RaceSound::Command(unsigned int cmd, int on) {
    if (this->bgm == 0) {
        return;
    }
    switch (cmd) {
    case RSCMD_START_RACE:
        this->mode = RSBGM_START;
        this->phase = 0;
        break;
    case RSCMD_STOP:
        this->mode = RSBGM_STOP;
        this->phase = 0;
        break;
    case RSCMD_LAP:
        this->mode = RSBGM_LAP;
        this->phase = 0;
        break;
    case RSCMD_FINAL_LAP:
        this->mode = RSBGM_FINAL_LAP;
        this->phase = 0;
        break;
    case RSCMD_FINISH:
        if (on != 0) {
            this->mode = RSBGM_FINISH_ON;
            this->phase = 0;
        } else {
            this->mode = RSBGM_FINISH;
            this->phase = 0;
        }
        break;
    case RSCMD_REVERSE_WARNING:
        if (on != 0) {
            SoundMgr_PlaySE(0x47);
        } else {
            if (g_raceSound != 0) {
                ClSound_Stop(0x47);
            }
        }
        break;
    case RSCMD_SPEAKER_LOOP:
        if (on != 0) {
            this->speakerLoopOn = 1;
        } else {
            this->speakerLoopOn = 0;
        }
        break;
    case RSCMD_POWERUP_LOOP:
        if (on != 0) {
            this->powerUpLoopOn = 1;
        } else {
            this->powerUpLoopOn = 0;
        }
        break;
    case RSCMD_DUCK_LOOP_BF:
        if (on != 0) {
            this->level++;
        } else {
            this->level--;
            if (this->level < 0) {
                this->level = 0;
            }
        }
        break;
    }
}

static inline void KartPosition(KartDriver *k, Vec *p) {
    p->x = k->GetKartRootMtx()[0][3];
    p->y = k->GetKartRootMtx()[1][3];
    p->z = k->GetKartRootMtx()[2][3];
}
/* Each frame: the engine sound (SE 0x40000050, its pitch from the speed) and
 * the skid sound (0x40000051, while the kart moves off its heading) of the
 * kart nearest this cabinet's player, placed at that kart; the fades of the
 * three item loops, with the BGM ducked under them; then the BGM request
 * Command left in mode / phase. The first call only records the karts. */
void RaceSound::StopBgm(int i) {
    if (clStream_IsPlaying(this->bgm[i])) {
        clStream_stop(this->bgm[i]);
    }
}

void RaceSound::FadeBgm(int i) {
    if (clStream_IsPlaying(this->bgm[i])) {
        clStream_fade(this->bgm[i], 1);
    }
}

void RaceSound::UpdateBgmVolume(int i) {
    if (clStream_IsPlaying(this->bgm[i])) {
        clStream_setVolume(this->bgm[i], (float)this->volume * this->duck);
    }
}

void RaceSound::EndMode() {
    this->mode = RSBGM_NONE;
    this->phase = 0;
}

/* Once a frame. The first frame finds the local player's kart. After that,
 * unless muted for the goal: the engine sound of the nearest other kart
 * (0x40000050, pitched by its speed) and its skid sound (0x40000051, while it
 * slides off its heading), and the speaker, power-up and 0xBF loops fading in
 * or out over 50 frames, the BGM ducked while they play. Then one step of the
 * BGM mode (RSBGM_*). */
void RaceSound::Update() {
    if (g_raceSoundFirstUpdate) {
        int i;
        g_raceSoundFirstUpdate = 0;
        for (i = 0; i < 8; ++i) {
            KartDriver *k = RaceSlot_GetDriverPtr(i);
            if (k) {
                if (k->localPlayer) {
                    this->player = i;
                }
                PSMTXCopy(k->GetKartRootMtx(), this->matrix[i]);
            }
        }
    } else {
        float old = this->duck;
        if (!this->muted) {
            if (this->player >= 0) {
                Vec p, q, delta;
                int i;
                int nearest = -1;
                float dist;
                KartDriver *k = RaceSlot_GetDriverPtr(this->player);
                KartPosition(k, &p);
                for (i = 0; i < 8; ++i) {
                    if (i != this->player) {
                        k = RaceSlot_GetDriverPtr(i);
                        if (k) {
                            float d;
                            KartPosition(k, &q);
                            PSVECSubtract(&q, &p, &delta);
                            d = PSVECSquareMag(&delta);
                            if (nearest < 0) {
                                dist = d;
                                nearest = i;
                            } else if (d < dist) {
                                nearest = i;
                                dist = d;
                            }
                        }
                    }
                }
                if (nearest >= 0) {
                    unsigned short pitch;
                    float speed;
                    k = RaceSlot_GetDriverPtr(nearest);
                    KartPosition(k, &p);
                    Mtx_GetTranslation(&q, this->matrix[nearest]);
                    PSVECSubtract(&p, &q, &delta);
                    speed = Saturate<float>(PSVECMag(&delta) / 18.0f, 0.0f, 1.0f);
                    pitch = (int)(8191.0f * speed) + 0x2000;
                    if (!SoundMgr_IsActive(0x40000050)) {
                        SoundMgr_PlaySE(0x40000050);
                        SoundMgr_SetVolumeScale(0x40000050, 0.8f);
                    }
                    SoundMgr_SetPitch(0x40000050, pitch);
                    SoundMgr_SetPos(0x40000050, &p);
                    if (speed < 0.2f) {
                        if (SoundMgr_IsActive(0x40000051)) {
                            SoundMgr_Stop(0x40000051);
                        }
                    } else {
                        Mtx_GetAxisZ(&q, this->matrix[nearest]);
                        PSVECNormalize(&q, &q);
                        PSVECNormalize(&delta, &delta);
                        if (PSVECDotProduct(&q, &delta) < 0.98f) {
                            if (!SoundMgr_IsActive(0x40000051)) {
                                SoundMgr_PlaySE(0x40000051);
                                SoundMgr_SetVolumeScale(0x40000051, 0.8f);
                            }
                            SoundMgr_SetPos(0x40000051, &p);
                        } else if (SoundMgr_IsActive(0x40000051)) {
                            SoundMgr_Stop(0x40000051);
                        }
                    }
                }
                for (i = 0; i < 8; ++i) {
                    k = RaceSlot_GetDriverPtr(i);
                    if (k) {
                        PSMTXCopy(k->GetKartRootMtx(), this->matrix[i]);
                    }
                }
            }
            if (this->speakerLoopOn) {
                this->speakerLoopFade += 0.02f;
                if (this->speakerLoopFade > 1.0f) {
                    this->speakerLoopFade = 1.0f;
                }
                if (!SoundMgr_IsActive(0xa8)) {
                    SoundMgr_PlaySE(0xa8);
                }
                SoundMgr_SetVolume(0xa8, 127.0f * this->speakerLoopFade);
            } else {
                this->speakerLoopFade -= 0.02f;
                if (this->speakerLoopFade < 0.0f) {
                    this->speakerLoopFade = 0.0f;
                }
                if (SoundMgr_IsActive(0xa8)) {
                    SoundMgr_SetVolume(0xa8, 127.0f * this->speakerLoopFade);
                    if (0.0f == this->speakerLoopFade) {
                        SoundMgr_Stop(0xa8);
                    }
                }
            }
            if (this->powerUpLoopOn) {
                this->powerUpLoopFade += 0.02f;
                if (this->powerUpLoopFade > 1.0f) {
                    this->powerUpLoopFade = 1.0f;
                }
                if (!SoundMgr_IsActive(0xca)) {
                    SoundMgr_PlaySE(0xca);
                }
            } else {
                this->powerUpLoopFade -= 0.02f;
                if (this->powerUpLoopFade < 0.0f) {
                    this->powerUpLoopFade = 0.0f;
                }
                if (SoundMgr_IsActive(0xca)) {
                    SoundMgr_Stop(0xca);
                }
            }
            if (this->level > 0) {
                if (!SoundMgr_IsActive(0xbf)) {
                    SoundMgr_PlaySE(0xbf);
                }
                this->loopBFFade += 0.02f;
                if (this->loopBFFade > 1.0f) {
                    this->loopBFFade = 1.0f;
                }
            } else {
                this->loopBFFade -= 0.02f;
                if (this->loopBFFade < 0.0f) {
                    this->loopBFFade = 0.0f;
                    if (SoundMgr_IsActive(0xbf)) {
                        SoundMgr_Stop(0xbf);
                    }
                }
            }
            if (SoundMgr_IsActive(0xbf)) {
                SoundMgr_SetVolume(0xbf, 127.0f * this->loopBFFade);
            }
            this->duck =
                1.0f - Saturate<float>(this->loopBFFade + (this->speakerLoopFade + this->powerUpLoopFade), 0.0f, 1.0f);
        }
        if (old != this->duck) {
            UpdateBgmVolume(0);
            UpdateBgmVolume(1);
        }
    }
    if (this->bgm && this->mode) {
        switch (this->mode) {
        case RSBGM_STOP:
            StopBgm(0);
            StopBgm(1);
            EndMode();
            break;
        case RSBGM_START:
            StopBgm(0);
            if (this->kind) {
                if (ClSound_PlayBgmStream(this->bgm[0], 0)) {
                    clStream_setVolume(this->bgm[0], (float)this->volume * this->duck);
                    EndMode();
                }
            } else {
                EndMode();
            }
            break;
        case RSBGM_LAP:
            if ((unsigned char)SoundMgr_Play(0x49)) {
                EndMode();
            }
            break;
        case RSBGM_FINAL_LAP:
            switch (this->phase) {
            case 0:
                if (this->kind) {
                    if (ClSound_PlayBgmStream(this->bgm[1], 0)) {
                        clStream_setVolume(this->bgm[1], (float)this->volume * this->duck);
                        this->phase++;
                    }
                } else {
                    this->phase++;
                }
                break;
            case 1:
                FadeBgm(0);
                EndMode();
                break;
            }
            break;
        case RSBGM_FINISH:
        case RSBGM_FINISH_ON:
            switch (this->phase) {
            case 0:
                if (this->mode == RSBGM_FINISH_ON) {
                    if ((unsigned char)SoundMgr_Play(0x1c)) {
                        this->phase++;
                    }
                } else {
                    if ((unsigned char)SoundMgr_Play(0x1e)) {
                        this->phase++;
                    }
                }
                this->muted = 1;
                ClSound_FadeOutGroup(4, 2);
                ClSound_FadeOutGroup(5, 2);
                ClSound_FadeOutGroup(6, 2);
                ClSound_FadeOutGroup(7, 2);
                break;
            case 1:
                FadeBgm(0);
                FadeBgm(1);
                EndMode();
                break;
            }
            break;
        }
    }
}

} /* extern "C" */
