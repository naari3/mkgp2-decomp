/* The race sound controller g_weatherSystem (BGM, ambience, weather) and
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
 * Commands 6, 7 and 8 (item states and SE 0xBF) are not understood yet. */
#include "game/types/WeatherSystem.h"
#include "game/GameIds.h"

#include "game/types/Vec.h"
#include "game/types/KartDriver.h"
extern "C" {
#include "game/KartItem.h"
/* SDK, C library and runtime prototypes: this unit cannot include the dolphin
 * or MSL headers (they clash with the game's Vec/Mtx types or are not on its
 * include path), and no shared game header declares these. */
extern void PSMTXCopy(const float *, float *);
extern void PSVECSubtract(const Vec *, const Vec *, Vec *);
extern float PSVECSquareMag(const Vec *);
extern float PSVECMag(const Vec *);
extern void PSVECNormalize(const Vec *, Vec *);
extern float PSVECDotProduct(const Vec *, const Vec *);
/* ClSound.c's view as these wrappers saw it (int volume, int results; see clsound/ClSound.h). */
extern int clStream_setVolume(unsigned int id, unsigned char vol);
#include "game/StrPcbDevice.h"
/* ClSound.c's view as these wrappers saw it (int volume, int results; see clsound/ClSound.h). */
extern unsigned char ClSound_PlayBgmStream(int, int);
extern void clStream_fade(int, int);

#include "game/clGame.h"
unsigned char g_weatherFirstUpdatePending = 1;
WeatherSystem *g_weatherSystem;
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
/* ClSound.c's view as these wrappers saw it (int volume, int results; see clsound/ClSound.h). */
extern unsigned char ClSound_CardVolumeLevel(int forcedId);
extern unsigned char clStream_IsPlaying(unsigned int id);
extern void clStream_stop(int);
extern void ClSound_FadeOutGroup(int, int);
#include "game/MemoryManager_Alloc.h"
/* ClSound.c's view as these wrappers saw it (int volume, int results; see clsound/ClSound.h). */
extern int SoundMgr_Play(int id);
extern int ClSound_SetPitch(unsigned int id, unsigned short pitch);
extern int ClSound_SetSurround(unsigned int id, unsigned char surround);
extern int ClSound_SetPan(unsigned int id, unsigned char pan);
extern int ClSound_SetVolume(unsigned int id, int volume);
extern int ClSound_SetVolumeScale(unsigned int id, float scale);
extern int ClSound_SetPosNearest(unsigned int id, const void *points, int count);
extern int ClSound_SetPos(unsigned int id, const void *pos);
extern int ClSound_SetPosXYZ(unsigned int id, float x, float y, float z);
extern int ClSound_IsReady(unsigned int id);
extern int ClSound_IsActive(unsigned int id);
extern int ClSound_Stop(unsigned int id);
extern int ClSound_FadeOut(unsigned int id, unsigned char step);
extern int ClSound_Calc3DParams(unsigned int id, const void *position, unsigned char *volume, unsigned char *pan, unsigned char *surround);

/* WeatherSystem::Command's commands, one per wrapper below. */
enum WeatherCommand {
    WCMD_START_RACE = 0,
    WCMD_STOP = 1,
    WCMD_LAP = 2,
    WCMD_FINAL_LAP = 3,
    WCMD_FINISH = 4,
    WCMD_REVERSE_WARNING = 5,
    WCMD_DUCK_LOOP_A8 = 6,
    WCMD_DUCK_LOOP_CA = 7,
    WCMD_DUCK_LOOP_BF = 8
};

/* The BGM request Command leaves in `mode` for Update to carry out over a
 * few frames (`phase`); Update sets it back to WBGM_NONE when done. */
enum WeatherBgmRequest {
    WBGM_NONE = 0,
    WBGM_STOP = 1,        /* stop both streams */
    WBGM_START = 2,       /* start the course stream */
    WBGM_LAP = 3,         /* lap jingle (SE 0x49) */
    WBGM_FINAL_LAP = 4,   /* start the final-lap stream, fade the course one */
    WBGM_FINISH = 5,      /* SE 0x1E, fade everything */
    WBGM_FINISH_ON = 6    /* the same with SE 0x1C (WeatherSystem_OnFinish(1)) */
};

WeatherSystem::WeatherSystem(unsigned char kind) {
    this->kind = kind;
    volume = ClSound_CardVolumeLevel(-1);
    switch (g_cupId) {
    case CUP_MR: bgm = kBgmIdList_Cup1; break;
    case CUP_DK: bgm = kBgmIdList_Cup2; break;
    case CUP_WC: bgm = kBgmIdList_Cup3; break;
    case CUP_PC: bgm = kBgmIdList_Cup4; break;
    case CUP_KP: bgm = kBgmIdList_Cup5; break;
    case CUP_RB: bgm = kBgmIdList_Cup6; break;
    case CUP_YI: bgm = kBgmIdList_Cup7; break;
    case CUP_DN: bgm = kBgmIdList_Cup8; break;
    case CUP_MR_CHALLENGE: case CUP_DK_CHALLENGE: case CUP_WC_CHALLENGE: case CUP_PC_CHALLENGE: case CUP_KP_CHALLENGE: case CUP_RB_CHALLENGE: case CUP_YI_CHALLENGE: case CUP_DN_CHALLENGE:
        bgm = kBgmIdList_CupsExtra; break;
    }
    if (bgm == 0) bgm = kBgmIdList_DefaultFallback;
    mode = WBGM_NONE;
    phase = 0;
    loopA8On = 0;
    loopA8Fade = 0.0f;
    loopCAOn = 0;
    loopCAFade = 0.0f;
    level = 0;
    loopBFFade = 0.0f;
    duck = 1.0f;
    muted = 0;
    player = -1;
    g_weatherFirstUpdatePending = 1;
}

WeatherSystem::~WeatherSystem() {
    ClSound_Stop(0x40000050);
    ClSound_Stop(0x40000051);
    if (bgm) {
        if (clStream_IsPlaying(bgm[0])) {
            clStream_stop(bgm[0]);
        }
        if (clStream_IsPlaying(bgm[1])) {
            clStream_stop(bgm[1]);
        }
    }
    bgm = 0;
    ClSound_FadeOutGroup(2, 5);
    ClSound_FadeOutGroup(3, 5);
    ClSound_FadeOutGroup(4, 5);
    ClSound_FadeOutGroup(5, 5);
    ClSound_FadeOutGroup(6, 5);
    ClSound_FadeOutGroup(7, 5);
}

void WeatherSystem_StartRace(void) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_START_RACE, 0);
    }
}

void WeatherSystem_OnLap(void) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_LAP, 0);
    }
}

void WeatherSystem_OnFinalLap(void) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_FINAL_LAP, 0);
    }
}

void WeatherSystem_OnFinish(unsigned char on) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_FINISH, on != 0);
    }
}

void WeatherSystem_SetReverseWarning(unsigned char on) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_REVERSE_WARNING, on != 0);
    }
}

/* The next three start/stop the looping SEs 0xA8, 0xCA and 0xBF (counted:
 * 0xBF plays while any request is open); Update fades them in
 * and out and ducks the BGM under them. */
void WeatherSystem_SetDuckLoopA8(unsigned char on) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_DUCK_LOOP_A8, on != 0);
    }
}

void WeatherSystem_SetDuckLoopCA(unsigned char on) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_DUCK_LOOP_CA, on != 0);
    }
}

void WeatherSystem_CountDuckLoopBF(unsigned char on) {
    if (g_weatherSystem) {
        g_weatherSystem->Command(WCMD_DUCK_LOOP_BF, on != 0);
    }
}

int SoundMgr_PlaySE(int sound_id) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted != 0) {
        return 1;
    }
    return SoundMgr_Play(sound_id);
}

int SoundMgr_FadeOut(unsigned int id, unsigned char step) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_FadeOut(id, step);
}

int SoundMgr_Stop(unsigned int id) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_Stop(id);
}

int SoundMgr_IsActive(unsigned int id) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_IsActive(id);
}

int SoundMgr_IsReady(unsigned int id) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 0;
    }
    return ClSound_IsReady(id);
}

int SoundMgr_SetPosXYZ(unsigned int id, float x, float y, float z) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetPosXYZ(id, x, y, z);
}

int SoundMgr_SetPos(unsigned int id, const void *pos) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetPos(id, pos);
}

int SoundMgr_SetPosNearest(unsigned int id, const void *points, int count) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetPosNearest(id, points, count);
}

int SoundMgr_SetVolumeScale(unsigned int id, float scale) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetVolumeScale(id, scale);
}

int SoundMgr_SetVolume(unsigned int id, int volume) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetVolume(id, volume);
}

int SoundMgr_SetPan(unsigned int id, unsigned char pan) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetPan(id, pan);
}

int SoundMgr_SetSurround(unsigned int id, unsigned char surround) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetSurround(id, surround);
}

int SoundMgr_SetPitch(unsigned int id, unsigned short pitch) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    if (g_weatherSystem->muted) {
        return 1;
    }
    return ClSound_SetPitch(id, pitch);
}

int SoundMgr_Calc3DParams(unsigned int id, const void *position, unsigned char *volume, unsigned char *pan, unsigned char *surround) {
    if (g_weatherSystem == 0) {
        return 0;
    }
    return ClSound_Calc3DParams(id, position, volume, pan, surround);
}

void WeatherSystem::Command(unsigned int cmd, int on) {
    if (this->bgm == 0) return;
    switch (cmd) {
    case WCMD_START_RACE:
        this->mode = WBGM_START;
        this->phase = 0;
        break;
    case WCMD_STOP:
        this->mode = WBGM_STOP;
        this->phase = 0;
        break;
    case WCMD_LAP:
        this->mode = WBGM_LAP;
        this->phase = 0;
        break;
    case WCMD_FINAL_LAP:
        this->mode = WBGM_FINAL_LAP;
        this->phase = 0;
        break;
    case WCMD_FINISH:
        if (on != 0) {
            this->mode = WBGM_FINISH_ON;
            this->phase = 0;
        } else {
            this->mode = WBGM_FINISH;
            this->phase = 0;
        }
        break;
    case WCMD_REVERSE_WARNING:
        if (on != 0) {
            SoundMgr_PlaySE(0x47);
        } else {
            if (g_weatherSystem != 0) ClSound_Stop(0x47);
        }
        break;
    case WCMD_DUCK_LOOP_A8:
        if (on != 0) this->loopA8On = 1;
        else this->loopA8On = 0;
        break;
    case WCMD_DUCK_LOOP_CA:
        if (on != 0) this->loopCAOn = 1;
        else this->loopCAOn = 0;
        break;
    case WCMD_DUCK_LOOP_BF:
        if (on != 0) {
            this->level++;
        } else {
            this->level--;
            if (this->level < 0) this->level = 0;
        }
        break;
    }
}

static inline void KartPosition(KartDriver *k, Vec *p) {
    p->x=KartDriver_GetKartRootMtx(k)[3];
    p->y=KartDriver_GetKartRootMtx(k)[7];
    p->z=KartDriver_GetKartRootMtx(k)[11];
}
void WeatherSystem::Update() {
    if (g_weatherFirstUpdatePending) {
        int i;
        g_weatherFirstUpdatePending=0;
        for (i=0;i<8;++i) {
            KartDriver *k=RaceSlot_GetDriverPtr(i);
            if (k) {
                if (k->localPlayer) this->player=i;
                PSMTXCopy(KartDriver_GetKartRootMtx(k), &this->matrix[i][0][0]);
            }
        }
    } else {
        float old=this->duck;
        if (!this->muted) {
            if (this->player >= 0) {
                Vec p, q, delta;
                int i;
                int nearest=-1;
                float dist;
                KartDriver *k=RaceSlot_GetDriverPtr(this->player);
                KartPosition(k,&p);
                for (i=0;i<8;++i) {
                    if (i != this->player) {
                        k=RaceSlot_GetDriverPtr(i);
                        if (k) {
                            float d;
                            KartPosition(k,&q);
                            PSVECSubtract(&q,&p,&delta);
                            d=PSVECSquareMag(&delta);
                            if (nearest < 0) { dist=d; nearest=i; }
                            else if (d<dist) { nearest=i; dist=d; }
                        }
                    }
                }
                if (nearest >= 0) {
                    unsigned short pitch;
                    float speed;
                    k=RaceSlot_GetDriverPtr(nearest);
                    KartPosition(k,&p);
                    q.x=this->matrix[nearest][0][3];
                    q.y=this->matrix[nearest][1][3];
                    q.z=this->matrix[nearest][2][3];
                    PSVECSubtract(&p,&q,&delta);
                    speed=Saturate_Double(PSVECMag(&delta)/18.0f,0.0f,1.0f);
                    pitch=(int)(8191.0f*speed)+0x2000;
                    if (!(unsigned char)SoundMgr_IsActive(0x40000050)) { SoundMgr_PlaySE(0x40000050); SoundMgr_SetVolumeScale(0x40000050,0.8f); }
                    SoundMgr_SetPitch(0x40000050,pitch);
                    SoundMgr_SetPos(0x40000050,&p);
                    if (speed < 0.2f) {
                        if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    } else {
                        q.x=this->matrix[nearest][0][2];
                        q.y=this->matrix[nearest][1][2];
                        q.z=this->matrix[nearest][2][2];
                        PSVECNormalize(&q,&q);
                        PSVECNormalize(&delta,&delta);
                        if (PSVECDotProduct(&q,&delta) < 0.98f) {
                            if (!(unsigned char)SoundMgr_IsActive(0x40000051)) { SoundMgr_PlaySE(0x40000051); SoundMgr_SetVolumeScale(0x40000051,0.8f); }
                            SoundMgr_SetPos(0x40000051,&p);
                        } else if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    }
                }
                for (i=0;i<8;++i) {
                    k=RaceSlot_GetDriverPtr(i);
                    if (k) PSMTXCopy(KartDriver_GetKartRootMtx(k), &this->matrix[i][0][0]);
                }
            }
            if (this->loopA8On) {
                this->loopA8Fade += 0.02f;
                if (this->loopA8Fade > 1.0f) this->loopA8Fade=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xa8)) SoundMgr_PlaySE(0xa8);
                SoundMgr_SetVolume(0xa8,(int)(127.0f*this->loopA8Fade));
            } else {
                this->loopA8Fade -= 0.02f;
                if (this->loopA8Fade < 0.0f) this->loopA8Fade=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xa8)) {
                    SoundMgr_SetVolume(0xa8,(int)(127.0f*this->loopA8Fade));
                    if (0.0f == this->loopA8Fade) SoundMgr_Stop(0xa8);
                }
            }
            if (this->loopCAOn) {
                this->loopCAFade += 0.02f;
                if (this->loopCAFade > 1.0f) this->loopCAFade=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_PlaySE(0xca);
            } else {
                this->loopCAFade -= 0.02f;
                if (this->loopCAFade < 0.0f) this->loopCAFade=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_Stop(0xca);
            }
            if (this->level > 0) {
                if (!(unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_PlaySE(0xbf);
                this->loopBFFade += 0.02f;
                if (this->loopBFFade > 1.0f) this->loopBFFade=1.0f;
            } else {
                this->loopBFFade -= 0.02f;
                if (this->loopBFFade < 0.0f) {
                    this->loopBFFade=0.0f;
                    if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_Stop(0xbf);
                }
            }
            if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_SetVolume(0xbf,(int)(127.0f*this->loopBFFade));
            this->duck = 1.0f - Saturate_Double(this->loopBFFade+(this->loopA8Fade+this->loopCAFade),0.0f,1.0f);
        }
        if (old != this->duck) {
            if (clStream_IsPlaying(this->bgm[0])) clStream_setVolume(this->bgm[0],(float)this->volume*this->duck);
            if (clStream_IsPlaying(this->bgm[1])) clStream_setVolume(this->bgm[1],(float)this->volume*this->duck);
        }
    }
    if (this->bgm && this->mode) {
        switch (this->mode) {
        case WBGM_STOP:
            if (clStream_IsPlaying(this->bgm[0])) clStream_stop(this->bgm[0]);
            if (clStream_IsPlaying(this->bgm[1])) clStream_stop(this->bgm[1]);
            this->mode=WBGM_NONE; this->phase=0;
            break;
        case WBGM_START:
            if (clStream_IsPlaying(this->bgm[0])) clStream_stop(this->bgm[0]);
            if (this->kind) {
                if (ClSound_PlayBgmStream(this->bgm[0],0)) {
                    clStream_setVolume(this->bgm[0],(float)this->volume*this->duck);
                    this->mode=WBGM_NONE; this->phase=0;
                }
            } else { this->mode=WBGM_NONE; this->phase=0; }
            break;
        case WBGM_LAP:
            if ((unsigned char)SoundMgr_Play(0x49)) { this->mode=WBGM_NONE; this->phase=0; }
            break;
        case WBGM_FINAL_LAP:
            switch (this->phase) {
            case 0:
                if (this->kind) {
                    if (ClSound_PlayBgmStream(this->bgm[1],0)) {
                        clStream_setVolume(this->bgm[1],(float)this->volume*this->duck);
                        this->phase++;
                    }
                } else this->phase++;
                break;
            case 1:
                if (clStream_IsPlaying(this->bgm[0])) clStream_fade(this->bgm[0],1);
                this->mode=WBGM_NONE; this->phase=0;
                break;
            }
            break;
        case WBGM_FINISH: case WBGM_FINISH_ON:
            switch (this->phase) {
            case 0:
                if (this->mode==WBGM_FINISH_ON) { if ((unsigned char)SoundMgr_Play(0x1c)) this->phase++; }
                else { if ((unsigned char)SoundMgr_Play(0x1e)) this->phase++; }
                this->muted=1;
                ClSound_FadeOutGroup(4,2); ClSound_FadeOutGroup(5,2); ClSound_FadeOutGroup(6,2); ClSound_FadeOutGroup(7,2);
                break;
            case 1:
                if (clStream_IsPlaying(this->bgm[0])) clStream_fade(this->bgm[0],1);
                if (clStream_IsPlaying(this->bgm[1])) clStream_fade(this->bgm[1],1);
                this->mode=WBGM_NONE; this->phase=0;
                break;
            }
            break;
        }
    }
}

} /* extern "C" */
