/* The race sound controller g_weatherSystem (BGM, ambience, weather) and
 * the SoundMgr_ front end that the rest of the game calls: each wrapper does
 * nothing while the controller does not exist, and the SE starters are
 * suppressed while it is muted.
 *
 * Built with -inline deferred, which emits the functions in reverse source
 * order: the file reads from WeatherSystem_Init (0x8016C730) down to
 * WeatherSystem_Update (0x8016B32C).
 *
 * Names from the callers: StartRace when Lakitu's countdown releases the
 * karts, OnLap / OnFinalLap at a lap change, OnFinish(first place) at the
 * goal, SetReverseWarning from Lakitu's reverse-driving flag (SE 0x47).
 * Commands 6, 7 and 8 (item states and SE 0xBF) are not understood yet. */
#include "game/types/WeatherSystem.h"
#include "game/GameIds.h"

typedef struct Vec16B { float x,y,z; } Vec16B;
#include "game/types/KartDriver.h"
extern KartDriver *GetKartSlotKartVariant(int);
extern float *KartDriver_GetKartRootMtx(KartDriver *);
extern void PSMTXCopy(const float *, float *);
extern void Vec3_Subtract(const Vec16B *, const Vec16B *, Vec16B *);
extern float PSVECSquareMag(const Vec16B *);
extern float Vec3_Magnitude(const Vec16B *);
extern void Vec3_Normalize(const Vec16B *, Vec16B *);
extern float Vec3_Dot(const Vec16B *, const Vec16B *);
extern float Saturate_Double(float, float, float);
extern void clStream_setVolume(int, unsigned char);
extern unsigned char ClSound_PlayBgmStream(int, int);
extern void clStream_fade(int, int);

extern unsigned int g_cupId;
unsigned char g_weatherSystemInitialized = 1;
extern WeatherSystem *g_weatherSystem;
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
extern unsigned char WeatherSystem_PickVariant(int x);
extern unsigned char clStream_IsPlaying(int);
extern void clStream_stop(int);
extern void ClSound_FadeOutGroup(int, int);
extern void MemoryManager_TimedFree(void *);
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

void WeatherSystem_Command(WeatherSystem *c, unsigned int cmd, int arg);

WeatherSystem *WeatherSystem_Init(WeatherSystem *w, unsigned char kind) {
    w->kind = kind;
    w->volume = WeatherSystem_PickVariant(-1);
    switch (g_cupId) {
    case CUP_MR: w->bgm = kBgmIdList_Cup1; break;
    case CUP_DK: w->bgm = kBgmIdList_Cup2; break;
    case CUP_WC: w->bgm = kBgmIdList_Cup3; break;
    case CUP_PC: w->bgm = kBgmIdList_Cup4; break;
    case CUP_KP: w->bgm = kBgmIdList_Cup5; break;
    case CUP_RB: w->bgm = kBgmIdList_Cup6; break;
    case CUP_YI: w->bgm = kBgmIdList_Cup7; break;
    case CUP_DN: w->bgm = kBgmIdList_Cup8; break;
    case CUP_MR_CHALLENGE: case CUP_DK_CHALLENGE: case CUP_WC_CHALLENGE: case CUP_PC_CHALLENGE: case CUP_KP_CHALLENGE: case CUP_RB_CHALLENGE: case CUP_YI_CHALLENGE: case CUP_DN_CHALLENGE:
        w->bgm = kBgmIdList_CupsExtra; break;
    }
    if (w->bgm == 0) w->bgm = kBgmIdList_DefaultFallback;
    w->mode = 0;
    w->phase = 0;
    w->loopA8On = 0;
    w->loopA8Fade = 0.0f;
    w->loopCAOn = 0;
    w->loopCAFade = 0.0f;
    w->level = 0;
    w->loopBFFade = 0.0f;
    w->duck = 1.0f;
    w->muted = 0;
    w->player = -1;
    g_weatherSystemInitialized = 1;
    return w;
}

WeatherSystem *WeatherSystem_Dtor(WeatherSystem *self, short flag) {
    if (self) {
        ClSound_Stop(0x40000050);
        ClSound_Stop(0x40000051);
        if (self->bgm) {
            if (clStream_IsPlaying(self->bgm[0])) {
                clStream_stop(self->bgm[0]);
            }
            if (clStream_IsPlaying(self->bgm[1])) {
                clStream_stop(self->bgm[1]);
            }
        }
        self->bgm = 0;
        ClSound_FadeOutGroup(2, 5);
        ClSound_FadeOutGroup(3, 5);
        ClSound_FadeOutGroup(4, 5);
        ClSound_FadeOutGroup(5, 5);
        ClSound_FadeOutGroup(6, 5);
        ClSound_FadeOutGroup(7, 5);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

void WeatherSystem_StartRace(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 0, 0);
    }
}

void WeatherSystem_OnLap(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 2, 0);
    }
}

void WeatherSystem_OnFinalLap(void) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 3, 0);
    }
}

void WeatherSystem_OnFinish(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 4, on != 0);
    }
}

void WeatherSystem_SetReverseWarning(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 5, on != 0);
    }
}

/* The next three start/stop the looping SEs 0xA8, 0xCA and 0xBF (counted:
 * 0xBF plays while any request is open); WeatherSystem_Update fades them in
 * and out and ducks the BGM under them. */
void WeatherSystem_SetDuckLoopA8(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 6, on != 0);
    }
}

void WeatherSystem_SetDuckLoopCA(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 7, on != 0);
    }
}

void WeatherSystem_CountDuckLoopBF(unsigned char on) {
    if (g_weatherSystem) {
        WeatherSystem_Command(g_weatherSystem, 8, on != 0);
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

void WeatherSystem_Command(WeatherSystem *c, unsigned int cmd, int arg) {
    if (c->bgm == 0) return;
    switch (cmd) {
    case 0:
        c->mode = 2;
        c->phase = 0;
        break;
    case 1:
        c->mode = 1;
        c->phase = 0;
        break;
    case 2:
        c->mode = 3;
        c->phase = 0;
        break;
    case 3:
        c->mode = 4;
        c->phase = 0;
        break;
    case 4:
        if (arg != 0) {
            c->mode = 6;
            c->phase = 0;
        } else {
            c->mode = 5;
            c->phase = 0;
        }
        break;
    case 5:
        if (arg != 0) {
            SoundMgr_PlaySE(0x47);
        } else {
            if (g_weatherSystem != 0) ClSound_Stop(0x47);
        }
        break;
    case 6:
        if (arg != 0) c->loopA8On = 1;
        else c->loopA8On = 0;
        break;
    case 7:
        if (arg != 0) c->loopCAOn = 1;
        else c->loopCAOn = 0;
        break;
    case 8:
        if (arg != 0) {
            c->level++;
        } else {
            c->level--;
            if (c->level < 0) c->level = 0;
        }
        break;
    }
}

static inline void KartPosition(KartDriver *k, Vec16B *p) {
    p->x=KartDriver_GetKartRootMtx(k)[3];
    p->y=KartDriver_GetKartRootMtx(k)[7];
    p->z=KartDriver_GetKartRootMtx(k)[11];
}
void WeatherSystem_Update(WeatherSystem *w) {
    if (g_weatherSystemInitialized) {
        int i;
        g_weatherSystemInitialized=0;
        for (i=0;i<8;++i) {
            KartDriver *k=GetKartSlotKartVariant(i);
            if (k) {
                if (k->localPlayer) w->player=i;
                PSMTXCopy(KartDriver_GetKartRootMtx(k), &w->matrix[i][0][0]);
            }
        }
    } else {
        float old=w->duck;
        if (!w->muted) {
            if (w->player >= 0) {
                Vec16B p, q, delta;
                int i;
                int nearest=-1;
                float dist;
                KartDriver *k=GetKartSlotKartVariant(w->player);
                KartPosition(k,&p);
                for (i=0;i<8;++i) {
                    if (i != w->player) {
                        k=GetKartSlotKartVariant(i);
                        if (k) {
                            float d;
                            KartPosition(k,&q);
                            Vec3_Subtract(&q,&p,&delta);
                            d=PSVECSquareMag(&delta);
                            if (nearest < 0) { dist=d; nearest=i; }
                            else if (d<dist) { nearest=i; dist=d; }
                        }
                    }
                }
                if (nearest >= 0) {
                    unsigned short pitch;
                    float speed;
                    k=GetKartSlotKartVariant(nearest);
                    KartPosition(k,&p);
                    q.x=w->matrix[nearest][0][3];
                    q.y=w->matrix[nearest][1][3];
                    q.z=w->matrix[nearest][2][3];
                    Vec3_Subtract(&p,&q,&delta);
                    speed=Saturate_Double(Vec3_Magnitude(&delta)/18.0f,0.0f,1.0f);
                    pitch=(int)(8191.0f*speed)+0x2000;
                    if (!(unsigned char)SoundMgr_IsActive(0x40000050)) { SoundMgr_PlaySE(0x40000050); SoundMgr_SetVolumeScale(0x40000050,0.8f); }
                    SoundMgr_SetPitch(0x40000050,pitch);
                    SoundMgr_SetPos(0x40000050,&p);
                    if (speed < 0.2f) {
                        if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    } else {
                        q.x=w->matrix[nearest][0][2];
                        q.y=w->matrix[nearest][1][2];
                        q.z=w->matrix[nearest][2][2];
                        Vec3_Normalize(&q,&q);
                        Vec3_Normalize(&delta,&delta);
                        if (Vec3_Dot(&q,&delta) < 0.98f) {
                            if (!(unsigned char)SoundMgr_IsActive(0x40000051)) { SoundMgr_PlaySE(0x40000051); SoundMgr_SetVolumeScale(0x40000051,0.8f); }
                            SoundMgr_SetPos(0x40000051,&p);
                        } else if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    }
                }
                for (i=0;i<8;++i) {
                    k=GetKartSlotKartVariant(i);
                    if (k) PSMTXCopy(KartDriver_GetKartRootMtx(k), &w->matrix[i][0][0]);
                }
            }
            if (w->loopA8On) {
                w->loopA8Fade += 0.02f;
                if (w->loopA8Fade > 1.0f) w->loopA8Fade=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xa8)) SoundMgr_PlaySE(0xa8);
                SoundMgr_SetVolume(0xa8,(int)(127.0f*w->loopA8Fade));
            } else {
                w->loopA8Fade -= 0.02f;
                if (w->loopA8Fade < 0.0f) w->loopA8Fade=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xa8)) {
                    SoundMgr_SetVolume(0xa8,(int)(127.0f*w->loopA8Fade));
                    if (0.0f == w->loopA8Fade) SoundMgr_Stop(0xa8);
                }
            }
            if (w->loopCAOn) {
                w->loopCAFade += 0.02f;
                if (w->loopCAFade > 1.0f) w->loopCAFade=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_PlaySE(0xca);
            } else {
                w->loopCAFade -= 0.02f;
                if (w->loopCAFade < 0.0f) w->loopCAFade=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_Stop(0xca);
            }
            if (w->level > 0) {
                if (!(unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_PlaySE(0xbf);
                w->loopBFFade += 0.02f;
                if (w->loopBFFade > 1.0f) w->loopBFFade=1.0f;
            } else {
                w->loopBFFade -= 0.02f;
                if (w->loopBFFade < 0.0f) {
                    w->loopBFFade=0.0f;
                    if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_Stop(0xbf);
                }
            }
            if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_SetVolume(0xbf,(int)(127.0f*w->loopBFFade));
            w->duck = 1.0f - Saturate_Double(w->loopBFFade+(w->loopA8Fade+w->loopCAFade),0.0f,1.0f);
        }
        if (old != w->duck) {
            if (clStream_IsPlaying(w->bgm[0])) clStream_setVolume(w->bgm[0],(float)w->volume*w->duck);
            if (clStream_IsPlaying(w->bgm[1])) clStream_setVolume(w->bgm[1],(float)w->volume*w->duck);
        }
    }
    if (w->bgm && w->mode) {
        switch (w->mode) {
        case 1:
            if (clStream_IsPlaying(w->bgm[0])) clStream_stop(w->bgm[0]);
            if (clStream_IsPlaying(w->bgm[1])) clStream_stop(w->bgm[1]);
            w->mode=0; w->phase=0;
            break;
        case 2:
            if (clStream_IsPlaying(w->bgm[0])) clStream_stop(w->bgm[0]);
            if (w->kind) {
                if (ClSound_PlayBgmStream(w->bgm[0],0)) {
                    clStream_setVolume(w->bgm[0],(float)w->volume*w->duck);
                    w->mode=0; w->phase=0;
                }
            } else { w->mode=0; w->phase=0; }
            break;
        case 3:
            if ((unsigned char)SoundMgr_Play(0x49)) { w->mode=0; w->phase=0; }
            break;
        case 4:
            switch (w->phase) {
            case 0:
                if (w->kind) {
                    if (ClSound_PlayBgmStream(w->bgm[1],0)) {
                        clStream_setVolume(w->bgm[1],(float)w->volume*w->duck);
                        w->phase++;
                    }
                } else w->phase++;
                break;
            case 1:
                if (clStream_IsPlaying(w->bgm[0])) clStream_fade(w->bgm[0],1);
                w->mode=0; w->phase=0;
                break;
            }
            break;
        case 5: case 6:
            switch (w->phase) {
            case 0:
                if (w->mode==6) { if ((unsigned char)SoundMgr_Play(0x1c)) w->phase++; }
                else { if ((unsigned char)SoundMgr_Play(0x1e)) w->phase++; }
                w->muted=1;
                ClSound_FadeOutGroup(4,2); ClSound_FadeOutGroup(5,2); ClSound_FadeOutGroup(6,2); ClSound_FadeOutGroup(7,2);
                break;
            case 1:
                if (clStream_IsPlaying(w->bgm[0])) clStream_fade(w->bgm[0],1);
                if (clStream_IsPlaying(w->bgm[1])) clStream_fade(w->bgm[1],1);
                w->mode=0; w->phase=0;
                break;
            }
            break;
        }
    }
}

