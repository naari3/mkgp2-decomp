#include "game/types/Vec3f.h"
#include "game/types/SlotDesc.h"
#include "game/types/SharedRef.h"
#include "game/types/EffectHandle.h"
#include "game/types/Vec2f.h"

/* ---- HomingMarkerUpdate.cpp ---- */
/* Homing-target marker animation. Constants and colors are owned by adjacent TUs. */
static inline float Interpolate(const float &from, const float &to, float t) {
    return t * (to - from) + from;
}

static inline float Approach(float from, float to, float t) {
    float delta = to - from;
    return delta * t + from;
}

struct MarkerPart {
    unsigned char visible;
    float sx, sy, angle;
    float color[4];
    void ApproachSize(float size, float t) {
        sx = Approach(sx, size, t);
        sy = Approach(sy, size, t);
    }
    void SetScalar(const float &scale, float rotation, float red, float green, float blue, float alpha) {
        visible = 1; sy = scale; sx = scale; angle = rotation;
        color[0] = red; color[1] = green; color[2] = blue; color[3] = alpha;
    }
    void Set(float scale, float rotation, const float *rgb, float alpha) {
        SetScalar(scale, rotation, rgb[0], rgb[1], rgb[2], alpha);
    }
    void SetRGBA(float scale, float rotation, const float *rgba) {
        visible = 1; sy = scale; sx = scale; angle = rotation;
        color[0] = rgba[0]; color[1] = rgba[1]; color[2] = rgba[2]; color[3] = rgba[3];
    }
    void Fade(float scale, float rotation, const float *rgb, float t) {
        ApproachSize(scale, t);
        angle = rotation;
        color[0] = Interpolate(color[0], rgb[0], t);
        color[1] = Interpolate(color[1], rgb[1], t);
        color[2] = Interpolate(color[2], rgb[2], t);
        color[3] += -color[3] * t;
    }
    void SetInterpolated(float scale, float rotation, const float *a, const float *b, float t, float alpha) {
        float blue = Interpolate(a[2], b[2], t);
        float green = Interpolate(a[1], b[1], t);
        visible = 1;
        sx = sy = scale;
        angle = rotation;
        color[0] = Interpolate(a[0], b[0], t);
        color[1] = green;
        color[2] = blue;
        color[3] = alpha;
    }
    void Blend(float scale, float rotation, const float *rgb, float alpha, float t) {
        ApproachSize(scale, t);
        angle = rotation;
        color[0] = Interpolate(color[0], rgb[0], t);
        color[1] = Interpolate(color[1], rgb[1], t);
        color[2] = Interpolate(color[2], rgb[2], t);
        color[3] = Approach(color[3], alpha, t);
    }
};
struct Marker {
    int state;
    float time;
    unsigned char active;
    float position[3];
    MarkerPart part[5];
};
extern "C" {
float ClampFloat(float, float, float);
float WrapFloat(float, float, float);
}
extern const float HomingMarkerUpdate_rodata_8036E924[4], HomingMarkerUpdate_rodata_8036E934[4], HomingMarkerUpdate_rodata_8036E944[4];
extern const float lbl_806D8D90;
#define C8D90 0.0f
extern const float lbl_806D8D94;
#define C8D94 1.0f
extern const float lbl_806D8D98;
extern const float lbl_806D8D9C;
extern const float lbl_806D8DA0;
extern const float lbl_806D8DA4;
#define C8DA4 10.0f
extern const float lbl_806D8DA8;
#define C8DA8 32.0f
extern const float lbl_806D8DAC;
#define C8DAC 116.0f
extern const float lbl_806D8DB0;
#define C8DB0 -74.0f
extern const float lbl_806D8DB4;
#define C8DB4 5.0f
extern const float lbl_806D8DB8;
#define C8DB8 42.0f
extern const float lbl_806D8DBC;
#define C8DBC 22.0f
extern const float lbl_806D8DC0;
#define C8DC0 15.0f
extern const float lbl_806D8DC4;
#define C8DC4 30.0f
extern const float lbl_806D8DC8;
#define C8DC8 54.0f
extern const float lbl_806D8DCC;
#define C8DCC 2.0f
extern const float lbl_806D8DD0;
#define C8DD0 0.5f
extern const float lbl_806D8DD4;
#define C8DD4 78.0f
extern const float lbl_806D8DD8;
#define C8DD8 13.0f
extern const float lbl_806D8DDC;
#define C8DDC 17.0f
extern const float lbl_806D8DE0;
#define C8DE0 300.0f
extern const float lbl_806D8DE4;
#define C8DE4 -244.0f
extern const float lbl_806D8DE8;
#define C8DE8 0.785398185f
extern const float lbl_806D8DEC;
#define C8DEC 7.0f
extern const float lbl_806D8DF0;
#define C8DF0 20.0f
extern const float lbl_806D8DF4;
#define C8DF4 800.0f
extern const float lbl_806D8DF8;
#define C8DF8 86.0f
extern const float lbl_806D8DFC;
#define C8DFC 120.0f
extern const float lbl_806D8E00;
#define C8E00 150.0f
extern const float lbl_806D8E04;
#define C8E04 -30.0f
extern const float lbl_806D8E08;
#define C8E08 56.0f
extern const float lbl_806D8E0C;
#define C8E0C 60.0f
extern const float lbl_806D8E10;
#define C8E10 0.87266463f

static inline float Clamp(float v) { return ClampFloat(v, C8D90, C8D94); }
static inline void PulsePhase(float sample, float &out) {
    if (sample >= C8DB4) out = C8D94 - (sample - C8DB4) / C8DB4;
    else out = sample / C8DB4;
}
static inline float Pulse(float v) {
    v = WrapFloat(v, C8D90, C8DA4);
    PulsePhase(v, v);
    return v;
}
extern "C" void HomingTargetRef_Update(Marker *self) {
    if (self->state == -1) return;
    switch (self->state) {
    case 0: {
        if (self->time < C8DA4) {
            float t = Clamp(self->time / C8DA4);
            self->part[0].Set(C8DA8 * t, C8D90, HomingMarkerUpdate_rodata_8036E924, t);
            self->part[1].Set(C8DB0 * t + C8DAC, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94);
            self->part[2].Set(C8DB0 * t + C8DAC, C8D90, HomingMarkerUpdate_rodata_8036E934, C8D94);
        } else {
            float t = Clamp((self->time - C8DA4) / C8DB4);
            self->part[0].Set(C8DA8, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94 - t);
            self->part[1].Set(C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94);
            self->part[2].Set(C8DBC * t + C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E934, C8D94 - t);
        }
        self->part[3].visible = 0; self->part[4].visible = 0;
        if (++self->time >= C8DC0) { self->time = C8D90; self->state = 1; }
        break;
    }
    case 1: {
        float t = Pulse(self->time);
        self->part[0].Set(C8DA8, C8D90, HomingMarkerUpdate_rodata_8036E924, t);
        self->part[1].Set(C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94);
        self->part[2].visible = 0; self->part[3].visible = 0; self->part[4].visible = 0;
        if (++self->time >= C8DC4) { if (self->active) self->state = 2; self->time = C8D90; }
        break;
    }
    case 2: {
        if (self->time < C8DC0) {
            float sample = WrapFloat(self->time, C8D90, C8DA4);
            float t;
            PulsePhase(sample, t);
            self->part[0].Set(C8DA8, C8D90, HomingMarkerUpdate_rodata_8036E924, t);
            self->part[1].Set(C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E924, t);
            self->part[2].visible = 0;
        } else {
            float t = Clamp((self->time - C8DC0) / C8DA4);
            self->part[0].SetInterpolated(C8DC8 * t + C8DA8, C8D90, HomingMarkerUpdate_rodata_8036E924, HomingMarkerUpdate_rodata_8036E934, t, C8D94);
            {
                float alpha = Clamp(C8DCC * (t - C8DD0));
                self->part[1].SetInterpolated(C8DD4 * t + C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E924, HomingMarkerUpdate_rodata_8036E944, t, alpha);
            }
            self->part[2].visible = 0;
        }
        if (self->time >= C8DD8) {
            float t = Clamp((self->time - C8DD8) / C8DDC);
            self->part[3].SetRGBA(C8DE4 * t + C8DE0, C8DE8 * (C8D94 - t), HomingMarkerUpdate_rodata_8036E944);
            self->part[3].color[3] = Clamp((self->time - C8DD8) / C8DEC);
        }
        if (self->time >= C8DCC) {
            float t = C8D94 - Clamp((self->time - C8DCC) / C8DF0);
            if (t > C8D90) self->part[4].Set(C8DF4 * t, C8DE8 * t, HomingMarkerUpdate_rodata_8036E944, t);
            else self->part[4].visible = 0;
        }
        if (++self->time >= C8DC4) { self->state = 3; self->time = C8D90; }
        break;
    }
    case 3: {
        float t = WrapFloat(self->time, C8D90, C8DA4);
        if (t < C8DB4) {
            t = Clamp(t / C8DB4);
            self->part[0].SetInterpolated(C8DF8, C8D90, HomingMarkerUpdate_rodata_8036E934, HomingMarkerUpdate_rodata_8036E944, t, C8D94);
        } else {
            t = Clamp((t - C8DB4) / C8DB4);
            self->part[0].SetInterpolated(C8DF8, C8D90, HomingMarkerUpdate_rodata_8036E944, HomingMarkerUpdate_rodata_8036E934, t, C8D94);
        }
        self->part[1].Set(C8DFC, C8D90, HomingMarkerUpdate_rodata_8036E944, C8D94);
        t = WrapFloat(self->time, C8D90, C8DC0);
        self->part[2].SetRGBA(C8E04 * Clamp(t / C8DA4) + C8E00, C8D90, HomingMarkerUpdate_rodata_8036E934);
        if (t < C8DEC) self->part[2].color[3] = C8D94;
        else {
            float phase = t - C8DEC;
            phase *= C8DD0;
            self->part[2].color[3] = C8D94 - Clamp(phase);
        }
        self->part[3].visible = 1;
        self->part[3].sy = C8E08; self->part[3].sx = C8E08;
        t = WrapFloat(self->time, C8D90, C8DC4) / C8DC4;
        self->part[3].angle = C8DE8 * t;
        self->part[3].color[0] = HomingMarkerUpdate_rodata_8036E944[0]; self->part[3].color[1] = HomingMarkerUpdate_rodata_8036E944[1];
        self->part[3].color[2] = HomingMarkerUpdate_rodata_8036E944[2]; self->part[3].color[3] = HomingMarkerUpdate_rodata_8036E944[3];
        t = WrapFloat(self->time, C8D90, C8DC4);
        if (t < C8DC0) self->part[3].color[3] = C8D94 - Clamp(t / C8DC0);
        else self->part[3].color[3] = Clamp((t - C8DC0) / C8DC0);
        self->part[4].visible = 0;
        if (++self->time >= C8E0C) self->time = C8D90;
        break;
    }
    case 4: {
        float t = Clamp(self->time / C8DA4);
        self->part[0].Blend(C8DA8, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94, t);
        self->part[1].Blend(C8DB8, C8D90, HomingMarkerUpdate_rodata_8036E924, C8D94, t);
        self->part[3].ApproachSize(C8DE0, t);
        self->part[3].angle += (C8E10 - self->part[3].angle) * t;
        self->part[3].color[0] = HomingMarkerUpdate_rodata_8036E944[0]; self->part[3].color[1] = HomingMarkerUpdate_rodata_8036E944[1];
        self->part[3].color[2] = HomingMarkerUpdate_rodata_8036E944[2]; self->part[3].color[3] = HomingMarkerUpdate_rodata_8036E944[3];
        self->part[3].color[3] += -self->part[3].color[3] * t;
        t = Clamp(self->time / C8DB4);
        self->part[2].Fade(C8DFC, C8D90, HomingMarkerUpdate_rodata_8036E934, t);
        self->part[4].visible = 0;
        if (++self->time >= C8DA4) { self->state = 1; self->time = C8D90; }
        break;
    }
    }
}

/* ---- HomingMarker.cpp ---- */
/*
 * 0x801734B0..0x80173F5C: homing target markers. Small helpers (cached
 * position update, handle reset and arm), the destructor and constructor of
 * a handle that holds a reference on a shared effect resource (created by
 * its first user and freed with its last), its draw, and the lock-on marker
 * that tracks a kart on screen: update, target set, state queries, stop,
 * start, destructor and constructor.
 * Real C++ for the inlined deletes; mangled names are bridged in
 * tools/extab_user_renames.json.
 */


struct PosCache {
    char pad00[0x4];
    Vec3f pos;
    char pad10[0xC];
    float dirty;
};

struct HandleState {
    int id;
    float t;
    unsigned char active;
};

struct Handle {
    HandleState *state;
    char pad04[0x18];
    float rate;
};

struct EffectObj {
    EffectObj(const char *name);
    ~EffectObj();
    char pad00[0x4];
};

struct EffectSlot {
    EffectSlot();
    ~EffectSlot();
    char pad00[0x94];
};


extern "C" {
extern const SlotDesc Scene_80172844_rodata_8036E8D4[4];
extern const char *Scene_801734B0_data_806CFAC8[2];
void G2DSprite_Init(EffectObj *, EffectSlot *);
void G2DSprite_SelectTexture(EffectObj *, EffectSlot *, int);
void SpriteTex_SetRect(EffectSlot *, const SlotDesc *, int, int);
}

struct SharedEffect {
    EffectObj *objs[2];
    EffectSlot slots[4];

    SharedEffect() {
        int i;

        for (i = 0; i < 2; i++) {
            objs[i] = new EffectObj(Scene_801734B0_data_806CFAC8[i]);
        }
        for (i = 0; i < 4; i++) {
            int obj = Scene_80172844_rodata_8036E8D4[i].obj;

            if (objs[obj]) {
                G2DSprite_Init(objs[obj], &slots[i]);
                G2DSprite_SelectTexture(objs[obj], &slots[i], 0);
                SpriteTex_SetRect(&slots[i], &Scene_80172844_rodata_8036E8D4[i], 0, 0);
            }
        }
    }

    ~SharedEffect() {
        int i;

        for (i = 0; i < 2; i++) {
            if (objs[i]) {
                delete objs[i];
            }
        }
    }
};

extern "C" {
extern SharedEffect *g_homingSharedEffect;
extern int g_homingSharedEffectRefs;
}


inline void SharedRef::SetActive(unsigned char on) {
    if (active != on) {
        active = on;
        if (active == 0 && (id == 2 || id == 3)) {
            id = 4;
            t = 0.0f;
        }
    }
}

inline void SharedRef::SetPos(float x, float y, float z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

inline void SharedRef::Arm() {
    if (id == -1) {
        id = 0;
        t = 0.0f;
        active = 0;
    }
}

inline SharedRef::SharedRef() {
    int i;

    if (g_homingSharedEffect == 0) {
        g_homingSharedEffect = new SharedEffect();
    }
    g_homingSharedEffectRefs++;
    id = -1;
    t = 0.0f;
    active = 0;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    for (i = 0; i < 5; i++) {
        subs[i].on = 0;
    }
}

inline SharedRef::~SharedRef() {
    if (g_homingSharedEffectRefs > 0) {
        g_homingSharedEffectRefs--;
    }
    if (g_homingSharedEffectRefs <= 0 && g_homingSharedEffect) {
        delete g_homingSharedEffect;
        g_homingSharedEffect = 0;
        g_homingSharedEffectRefs = 0;
    }
}



struct Driver {
    char pad000[0x2D0];
    unsigned char sound;
};

struct HomingMarker {
    SharedRef *ref;
    Driver *driver;
    void *kart;
    Vec3f target;
    Vec3f cur;
    float phase;
    unsigned int wobble;
    float blend;

    HomingMarker(Driver *driver);
    ~HomingMarker();
};

extern "C" {
extern const Vec2f Scene_801734B0_rodata_8036E954[];
void HomingTargetRef_Draw(SharedRef *);
void *GetCourseScene3D(void);
float *KartDriver_GetKartRootMtx(void *);
void CObj_ProjectPoint(void *, float *, float *, float *, float *, float, float, float);
float LUT_Sin12Bit(float);
unsigned char SoundMgr_IsActive(int);
void SoundMgr_Stop(int);
void SoundMgr_PlaySE(int);
}

extern "C" {

void PosCache_SetPosition(PosCache *self, Vec3f *pos) {
    if (self->pos.x != pos->x || self->pos.y != pos->y || self->pos.z != pos->z) {
        self->pos.x = pos->x;
        self->pos.y = pos->y;
        self->pos.z = pos->z;
        self->dirty = 0.0f;
    }
}

void MarkerHandle_Reset(Handle *self) {
    if (self->state->id != -1) {
        self->state->id = -1;
    }
}

int MarkerHandle_Arm(Handle *self) {
    HandleState *st = self->state;

    if (st->id == -1) {
        st->id = 0;
        st->t = 0.0f;
        st->active = 0;
    }
    self->rate = 1.0f;
    return 1;
}

}

EffectHandle::~EffectHandle() {
    if (ref) {
        delete ref;
        ref = 0;
    }
}

EffectHandle::EffectHandle() {
    ref = new SharedRef();
    anchor.x = 0.0f;
    anchor.y = 0.0f;
    anchor.z = 0.0f;
    cur.x = 0.0f;
    cur.y = 0.0f;
    cur.z = 0.0f;
    blend = 0.0f;
}

extern "C" {

void EffectHandle_Draw(EffectHandle *self) {
    HomingTargetRef_Draw(self->ref);
}

void HomingMarker_Update(HomingMarker *self) {
    void *scene;
    int state;
    float depth;

    scene = GetCourseScene3D();
    if (scene && self->kart) {
        float *m = KartDriver_GetKartRootMtx(self->kart);

        self->target.x = m[3];
        self->target.y = m[7];
        self->target.z = m[11];
        self->target.x = 5.0f * m[1] + self->target.x;
        self->target.y = 5.0f * m[5] + self->target.y;
        self->target.z = 5.0f * m[9] + self->target.z;
        CObj_ProjectPoint(scene, &self->target.x, &self->target.y, &self->target.z, &depth,
                          self->target.x, self->target.y, self->target.z);
    }
    state = self->ref->id;
    switch (state) {
    case 0:
        self->cur.x = 320.0f;
        self->cur.y = 220.0f;
        self->cur.z = 0.0f;
        break;
    case 1:
        if (self->kart) {
            self->blend += 0.033333335f;
            if (self->blend > 1.0f) {
                self->blend = 1.0f;
                self->ref->SetActive(1);
            }
            self->cur.x += self->blend * (self->target.x - self->cur.x);
            self->cur.y += self->blend * (self->target.y - self->cur.y);
            self->cur.z += self->blend * (self->target.z - self->cur.z);
        } else {
            if (self->blend < 1.0f) {
                self->blend += 0.016666668f;
                if (self->blend > 1.0f) {
                    self->blend = 1.0f;
                }
                self->cur.x += (320.0f - self->cur.x) * self->blend;
                self->cur.y += (220.0f - self->cur.y) * self->blend;
                self->cur.z += -self->cur.z * self->blend;
            } else {
                self->cur.x = 320.0f;
                self->cur.y = 220.0f;
                self->cur.z = 0.0f;
            }
            if ((self->phase += 1.0f) >= 60.0f) {
                self->phase = 0.0f;
                if (++self->wobble >= 3) {
                    self->wobble = 0;
                }
            }
            self->cur.x = Scene_801734B0_rodata_8036E954[self->wobble].x * LUT_Sin12Bit(6.0f * self->phase) + self->cur.x;
            self->cur.y = Scene_801734B0_rodata_8036E954[self->wobble].y * LUT_Sin12Bit(6.0f * self->phase) + self->cur.y;
        }
        break;
    case 2:
    case 3:
        self->cur.x = self->target.x;
        self->cur.y = self->target.y;
        self->cur.z = self->target.z;
        break;
    }
    self->ref->SetPos(self->cur.x, self->cur.y, self->cur.z);
    HomingTargetRef_Update((Marker *)self->ref);
    if (self->driver->sound) {
        if (state == 3) {
            if (!SoundMgr_IsActive(0x6B)) {
                SoundMgr_PlaySE(0x6B);
            }
        } else {
            SoundMgr_Stop(0x6B);
        }
    }
}

void HomingMarker_SetTarget(HomingMarker *self, void *kart) {
    if (self->kart != kart) {
        self->kart = kart;
        self->phase = 0.0f;
        self->blend = 0.0f;
        self->ref->SetActive(0);
    }
}

int HomingMarker_IsLockedOn(HomingMarker *self) {
    return self->ref->id == 3;
}

void HomingMarker_Stop(HomingMarker *self) {
    if (self->ref->id != -1) {
        self->ref->id = -1;
    }
    if (self->driver->sound) {
        SoundMgr_Stop(0x6B);
    }
}

int HomingMarker_Start(HomingMarker *self) {
    if (self->ref->id == -1) {
        self->phase = 0.0f;
        self->blend = 0.0f;
        self->ref->SetActive(0);
        self->ref->Arm();
    }
    return 1;
}

}

HomingMarker::~HomingMarker() {
    delete ref;
    ref = 0;
    SoundMgr_Stop(0x6B);
}

HomingMarker::HomingMarker(Driver *driver) {
    ref = new SharedRef();
    this->driver = driver;
    kart = 0;
    target.x = 0.0f;
    target.y = 0.0f;
    target.z = 0.0f;
    cur.x = 0.0f;
    cur.y = 0.0f;
    cur.z = 0.0f;
    wobble = 0;
    phase = 0.0f;
    blend = 0.0f;
}

