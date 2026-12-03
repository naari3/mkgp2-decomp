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

typedef struct Vec16B { float x,y,z; } Vec16B;
typedef struct Kart16B { char pad[0x2d0]; unsigned char player; } Kart16B;
extern const float lbl_806D8AD0, kWeatherInitFloatA, kWeatherInitFloatB;
extern const float lbl_806D8ADC, lbl_806D8AE0, lbl_806D8AE4, lbl_806D8AE8;
extern const float lbl_806D8AEC, lbl_806D8AF0;
extern Kart16B *GetKartSlotKartVariant(int);
extern float *KartDriver_GetKartRootMtx(Kart16B *);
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
extern unsigned char g_weatherSystemInitialized;
extern WeatherSystem *g_weatherSystem;
extern const int kBgmIdList_Cup1[2];
extern const int kBgmIdList_Cup2[2];
extern const int kBgmIdList_Cup3[2];
extern const int kBgmIdList_Cup4[2];
extern const int kBgmIdList_Cup5[2];
extern const int kBgmIdList_Cup6[2];
extern const int kBgmIdList_Cup7[2];
extern const int kBgmIdList_Cup8[2];
extern const int kBgmIdList_CupsExtra[2];
extern const int kBgmIdList_DefaultFallback[2];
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
    case 1: w->bgm = kBgmIdList_Cup1; break;
    case 2: w->bgm = kBgmIdList_Cup2; break;
    case 3: w->bgm = kBgmIdList_Cup3; break;
    case 4: w->bgm = kBgmIdList_Cup4; break;
    case 5: w->bgm = kBgmIdList_Cup5; break;
    case 6: w->bgm = kBgmIdList_Cup6; break;
    case 7: w->bgm = kBgmIdList_Cup7; break;
    case 8: w->bgm = kBgmIdList_Cup8; break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15: case 16:
        w->bgm = kBgmIdList_CupsExtra; break;
    }
    if (w->bgm == 0) w->bgm = kBgmIdList_DefaultFallback;
    w->mode = 0;
    w->phase = 0;
    w->flag10 = 0;
    w->fade14 = kWeatherInitFloatA;
    w->flag18 = 0;
    w->fade1c = kWeatherInitFloatA;
    w->level = 0;
    w->fade24 = kWeatherInitFloatA;
    w->duck = kWeatherInitFloatB;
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
        if (arg != 0) c->flag10 = 1;
        else c->flag10 = 0;
        break;
    case 7:
        if (arg != 0) c->flag18 = 1;
        else c->flag18 = 0;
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

static inline void KartPosition(Kart16B *k, Vec16B *p) {
    p->x=KartDriver_GetKartRootMtx(k)[3];
    p->y=KartDriver_GetKartRootMtx(k)[7];
    p->z=KartDriver_GetKartRootMtx(k)[11];
}
void WeatherSystem_Update(WeatherSystem *w) {
    if (g_weatherSystemInitialized) {
        int i;
        g_weatherSystemInitialized=0;
        for (i=0;i<8;++i) {
            Kart16B *k=GetKartSlotKartVariant(i);
            if (k) {
                if (k->player) w->player=i;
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
                Kart16B *k=GetKartSlotKartVariant(w->player);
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
                    speed=Saturate_Double(Vec3_Magnitude(&delta)/lbl_806D8AD0,kWeatherInitFloatA,kWeatherInitFloatB);
                    pitch=(int)(lbl_806D8ADC*speed)+0x2000;
                    if (!(unsigned char)SoundMgr_IsActive(0x40000050)) { SoundMgr_PlaySE(0x40000050); SoundMgr_SetVolumeScale(0x40000050,lbl_806D8AE0); }
                    SoundMgr_SetPitch(0x40000050,pitch);
                    SoundMgr_SetPos(0x40000050,&p);
                    if (speed < lbl_806D8AE4) {
                        if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    } else {
                        q.x=w->matrix[nearest][0][2];
                        q.y=w->matrix[nearest][1][2];
                        q.z=w->matrix[nearest][2][2];
                        Vec3_Normalize(&q,&q);
                        Vec3_Normalize(&delta,&delta);
                        if (Vec3_Dot(&q,&delta) < lbl_806D8AE8) {
                            if (!(unsigned char)SoundMgr_IsActive(0x40000051)) { SoundMgr_PlaySE(0x40000051); SoundMgr_SetVolumeScale(0x40000051,lbl_806D8AE0); }
                            SoundMgr_SetPos(0x40000051,&p);
                        } else if ((unsigned char)SoundMgr_IsActive(0x40000051)) SoundMgr_Stop(0x40000051);
                    }
                }
                for (i=0;i<8;++i) {
                    k=GetKartSlotKartVariant(i);
                    if (k) PSMTXCopy(KartDriver_GetKartRootMtx(k), &w->matrix[i][0][0]);
                }
            }
            if (w->flag10) {
                w->fade14 += lbl_806D8AEC;
                if (w->fade14 > 1.0f) w->fade14=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xa8)) SoundMgr_PlaySE(0xa8);
                SoundMgr_SetVolume(0xa8,(int)(lbl_806D8AF0*w->fade14));
            } else {
                w->fade14 -= lbl_806D8AEC;
                if (w->fade14 < 0.0f) w->fade14=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xa8)) {
                    SoundMgr_SetVolume(0xa8,(int)(lbl_806D8AF0*w->fade14));
                    if (kWeatherInitFloatA == w->fade14) SoundMgr_Stop(0xa8);
                }
            }
            if (w->flag18) {
                w->fade1c += lbl_806D8AEC;
                if (w->fade1c > 1.0f) w->fade1c=1.0f;
                if (!(unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_PlaySE(0xca);
            } else {
                w->fade1c -= lbl_806D8AEC;
                if (w->fade1c < 0.0f) w->fade1c=0.0f;
                if ((unsigned char)SoundMgr_IsActive(0xca)) SoundMgr_Stop(0xca);
            }
            if (w->level > 0) {
                if (!(unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_PlaySE(0xbf);
                w->fade24 += lbl_806D8AEC;
                if (w->fade24 > 1.0f) w->fade24=1.0f;
            } else {
                w->fade24 -= lbl_806D8AEC;
                if (w->fade24 < 0.0f) {
                    w->fade24=0.0f;
                    if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_Stop(0xbf);
                }
            }
            if ((unsigned char)SoundMgr_IsActive(0xbf)) SoundMgr_SetVolume(0xbf,(int)(lbl_806D8AF0*w->fade24));
            w->duck = kWeatherInitFloatB - Saturate_Double(w->fade24+(w->fade14+w->fade1c),kWeatherInitFloatA,kWeatherInitFloatB);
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

