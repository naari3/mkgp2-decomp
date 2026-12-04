/* ---- HomingMarker.cpp ---- */
#include "game/types/Vec3f.h"
#include "game/types/SlotDesc.h"
#include "game/types/RefSub.h"
#include "game/types/SharedRef.h"
#include "game/types/Vec2f.h"
#include "game/types/EffectHandle.h"
#include "game/types/KartDriver.h"

extern "C" {
extern const char *g_homingMarkerTextures[2];
}
/* The homing marker .rodata 0x8036E8B0..0x8036E978 (texture names, slot
   table, colors, wobble offsets; the zero initializer of the screen position
   follows from HomingTarget_Update). */
extern const char lbl_8036E8B0[0x14] = "homing_target.tpl";
extern const char lbl_8036E8C4[0x10] = "target_line.tpl";
extern const SlotDesc Scene_80172844_rodata_8036E8D4[4] = {
    {{1.0f, 1.0f, 78.0f, 78.0f}, 0},
    {{80.0f, 1.0f, 113.0f, 113.0f}, 0},
    {{194.0f, 1.0f, 52.0f, 52.0f}, 0},
    {{0.0f, 0.0f, 128.0f, 128.0f}, 1},
};
extern const float HomingMarkerUpdate_rodata_8036E924[4] = {0.0f, 1.0f, 1.0f, 1.0f};
extern const float HomingMarkerUpdate_rodata_8036E934[4] = {1.0f, 1.0f, 1.0f, 1.0f};
extern const float HomingMarkerUpdate_rodata_8036E944[4] = {1.0f, 0.0f, 0.0f, 1.0f};
extern const Vec2f Scene_801734B0_rodata_8036E954[3] = {
    {5.0f, 3.0f},
    {3.0f, 5.0f},
    {4.0f, 4.0f},
};

struct EffectObj {
    EffectObj(const char *name);
    ~EffectObj();
    char pad00[0x4];
};

struct EffectSlot {
    EffectSlot();
    ~EffectSlot();
    char pad00[0x2C];
    int mode;
    char pad30[0x64];
};


extern "C" {
extern const SlotDesc Scene_80172844_rodata_8036E8D4[4];
extern const char *g_homingMarkerTextures[2];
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
            objs[i] = new EffectObj(g_homingMarkerTextures[i]);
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


/* ---- HomingTargetRef_Draw.cpp ---- */
/*
 * 0x801721B0..0x80172844: homing target marker draw: each active layer of
 * the marker is pushed to its shared sprite slot (position, scale, rotation,
 * color) and drawn.
 */








extern "C" {
extern SharedEffect *g_homingSharedEffect;
void GX_EndDraw(int);
void GX_BeginDraw(void);
float ClampFloat(float, float, float);
void ScrollState_SetXY(EffectSlot *, float, float, float);
void SpriteParams_SetScale(EffectSlot *, float, float);
void Spinner_SetAngle(EffectSlot *, float);
void SpriteParams_SetRGBA(EffectSlot *, int, int, int, int);
void SpriteParams_SetPos(EffectSlot *, int, int);
void G2DSprite_DrawAtZ(EffectObj *, EffectSlot *, float);
}

static inline void DrawLayerAt(SharedEffect *fx, RefSub *sub, int k, EffectSlot *slot, float x, float y, int mode,
                             int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int o = Scene_80172844_rodata_8036E8D4[k].obj;

        if (fx->objs[o]) {
            ScrollState_SetXY(slot, x, y, 1.0f);
            SpriteParams_SetScale(slot, sub->sx / Scene_80172844_rodata_8036E8D4[k].params[2], sub->sy / Scene_80172844_rodata_8036E8D4[k].params[3]);
            Spinner_SetAngle(slot, rot);
            SpriteParams_SetRGBA(slot, (int)ClampFloat(255.0f * sub->color[0], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[1], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[2], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[3], 0.0f, 255.0f));
            slot->mode = mode;
            SpriteParams_SetPos(slot, 4, blend);
            G2DSprite_DrawAtZ(fx->objs[o], slot, -1.0f);
        }
    }
}

static inline void DrawLayer(SharedEffect *fx, RefSub *sub, int k, int si, float x, float y, int mode,
                             int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int o = Scene_80172844_rodata_8036E8D4[k].obj;

        if (fx->objs[o]) {
            EffectSlot *slot = &fx->slots[si];

            ScrollState_SetXY(slot, x, y, 1.0f);
            SpriteParams_SetScale(slot, sub->sx / Scene_80172844_rodata_8036E8D4[k].params[2], sub->sy / Scene_80172844_rodata_8036E8D4[k].params[3]);
            Spinner_SetAngle(slot, rot);
            SpriteParams_SetRGBA(slot, (int)ClampFloat(255.0f * sub->color[0], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[1], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[2], 0.0f, 255.0f),
                        (int)ClampFloat(255.0f * sub->color[3], 0.0f, 255.0f));
            fx->slots[si].mode = mode;
            SpriteParams_SetPos(slot, 4, blend);
            G2DSprite_DrawAtZ(fx->objs[o], slot, -1.0f);
        }
    }
}

extern "C" {

void HomingTargetRef_Draw(SharedRef *self) {
    SharedEffect *fx;
    float x;
    float y;

    if (self->id == -1) {
        return;
    }
    if (self->pos.z > 0.0f) {
        return;
    }
    fx = g_homingSharedEffect;
    if (fx == 0) {
        return;
    }
    GX_EndDraw(0);
    y = self->pos.y;
    x = self->pos.x;
    DrawLayerAt(fx, &self->subs[0], 0, &fx->slots[0], x, y, 2, 5);
    DrawLayer(fx, &self->subs[1], 1, 1, x, y, 2, 5);
    DrawLayer(fx, &self->subs[2], 1, 1, x, y, 0, 1);
    DrawLayer(fx, &self->subs[3], 2, 2, x, y, 2, 1);
    DrawLayer(fx, &self->subs[4], 3, 3, x, y, 0, 1);
    GX_BeginDraw();
}

}

/* ---- HomingTarget_Update.cpp ---- */
/*
 * 0x80172844..0x80172948: homing target handle update: projects the world
 * anchor to the screen and eases the marker toward it. The TU owns the homing
 * marker .rodata 0x8036E8B0..0x8036E978 (texture names, slot table, colors,
 * wobble offsets and the zero initializer of the screen position).
 */






inline void SharedRef::SetPos(float x, float y, float z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}


extern "C" {
void *GetCourseScene3D(void);
void CObj_ProjectPoint(void *, float *, float *, float *, float *, float, float, float);
void HomingTargetRef_Update(SharedRef *);

void HomingTarget_Update(EffectHandle *self) {
    void *scene;
    Vec3f screen = {0.0f, 0.0f, 0.0f};
    float depth;

    scene = GetCourseScene3D();
    if (scene) {
        CObj_ProjectPoint(scene, &screen.x, &screen.y, &screen.z, &depth, self->anchor.x, self->anchor.y,
                          self->anchor.z);
    }
    self->blend += 0.033333335f;
    if (self->blend > 1.0f) {
        self->blend = 1.0f;
    }
    self->cur.x += self->blend * (screen.x - self->cur.x);
    self->cur.y += self->blend * (screen.y - self->cur.y);
    self->cur.z += self->blend * (screen.z - self->cur.z);
    self->ref->SetPos(self->cur.x, self->cur.y, self->cur.z);
    HomingTargetRef_Update(self->ref);
}

}


/* ---- HomingMarkerUpdate.cpp ---- */
/* Homing-target marker animation. Constants and colors are owned by adjacent TUs. */
static inline float Interpolate(const float &from, const float &to, float t) {
    return t * (to - from) + from;
}

static inline float Approach(float from, float to, float t) {
    float delta = to - from;
    return delta * t + from;
}

inline void RefSub::ApproachSize(float size, float t) {
    sx = Approach(sx, size, t);
    sy = Approach(sy, size, t);
}
inline void RefSub::SetScalar(const float &scale, float rotation, float red, float green, float blue, float alpha) {
    on = 1; sy = scale; sx = scale; rot = rotation;
    color[0] = red; color[1] = green; color[2] = blue; color[3] = alpha;
}
inline void RefSub::Set(float scale, float rotation, const float *rgb, float alpha) {
    SetScalar(scale, rotation, rgb[0], rgb[1], rgb[2], alpha);
}
inline void RefSub::SetRGBA(float scale, float rotation, const float *rgba) {
    on = 1; sy = scale; sx = scale; rot = rotation;
    color[0] = rgba[0]; color[1] = rgba[1]; color[2] = rgba[2]; color[3] = rgba[3];
}
inline void RefSub::Fade(float scale, float rotation, const float *rgb, float t) {
    ApproachSize(scale, t);
    rot = rotation;
    color[0] = Interpolate(color[0], rgb[0], t);
    color[1] = Interpolate(color[1], rgb[1], t);
    color[2] = Interpolate(color[2], rgb[2], t);
    color[3] += -color[3] * t;
}
inline void RefSub::SetInterpolated(float scale, float rotation, const float *a, const float *b, float t, float alpha) {
    float blue = Interpolate(a[2], b[2], t);
    float green = Interpolate(a[1], b[1], t);
    on = 1;
    sx = sy = scale;
    rot = rotation;
    color[0] = Interpolate(a[0], b[0], t);
    color[1] = green;
    color[2] = blue;
    color[3] = alpha;
}
inline void RefSub::Blend(float scale, float rotation, const float *rgb, float alpha, float t) {
    ApproachSize(scale, t);
    rot = rotation;
    color[0] = Interpolate(color[0], rgb[0], t);
    color[1] = Interpolate(color[1], rgb[1], t);
    color[2] = Interpolate(color[2], rgb[2], t);
    color[3] = Approach(color[3], alpha, t);
}
extern "C" {
float ClampFloat(float, float, float);
float WrapFloat(float, float, float);
}
extern const float HomingMarkerUpdate_rodata_8036E924[4], HomingMarkerUpdate_rodata_8036E934[4], HomingMarkerUpdate_rodata_8036E944[4];

static inline float Clamp(float v) { return ClampFloat(v, 0.0f, 1.0f); }
static inline void PulsePhase(float sample, float &out) {
    if (sample >= 5.0f) out = 1.0f - (sample - 5.0f) / 5.0f;
    else out = sample / 5.0f;
}
static inline float Pulse(float v) {
    v = WrapFloat(v, 0.0f, 10.0f);
    PulsePhase(v, v);
    return v;
}
extern "C" void HomingTargetRef_Update(SharedRef *self) {
    if (self->id == -1) return;
    switch (self->id) {
    case 0: {
        if (self->t < 10.0f) {
            float t = Clamp(self->t / 10.0f);
            self->subs[0].Set(32.0f * t, 0.0f, HomingMarkerUpdate_rodata_8036E924, t);
            self->subs[1].Set(-74.0f * t + 116.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f);
            self->subs[2].Set(-74.0f * t + 116.0f, 0.0f, HomingMarkerUpdate_rodata_8036E934, 1.0f);
        } else {
            float t = Clamp((self->t - 10.0f) / 5.0f);
            self->subs[0].Set(32.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f - t);
            self->subs[1].Set(42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f);
            self->subs[2].Set(22.0f * t + 42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E934, 1.0f - t);
        }
        self->subs[3].on = 0; self->subs[4].on = 0;
        if (++self->t >= 15.0f) { self->t = 0.0f; self->id = 1; }
        break;
    }
    case 1: {
        float t = Pulse(self->t);
        self->subs[0].Set(32.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, t);
        self->subs[1].Set(42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f);
        self->subs[2].on = 0; self->subs[3].on = 0; self->subs[4].on = 0;
        if (++self->t >= 30.0f) { if (self->active) self->id = 2; self->t = 0.0f; }
        break;
    }
    case 2: {
        if (self->t < 15.0f) {
            float sample = WrapFloat(self->t, 0.0f, 10.0f);
            float t;
            PulsePhase(sample, t);
            self->subs[0].Set(32.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, t);
            self->subs[1].Set(42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, t);
            self->subs[2].on = 0;
        } else {
            float t = Clamp((self->t - 15.0f) / 10.0f);
            self->subs[0].SetInterpolated(54.0f * t + 32.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, HomingMarkerUpdate_rodata_8036E934, t, 1.0f);
            {
                float alpha = Clamp(2.0f * (t - 0.5f));
                self->subs[1].SetInterpolated(78.0f * t + 42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, HomingMarkerUpdate_rodata_8036E944, t, alpha);
            }
            self->subs[2].on = 0;
        }
        if (self->t >= 13.0f) {
            float t = Clamp((self->t - 13.0f) / 17.0f);
            self->subs[3].SetRGBA(-244.0f * t + 300.0f, 0.785398185f * (1.0f - t), HomingMarkerUpdate_rodata_8036E944);
            self->subs[3].color[3] = Clamp((self->t - 13.0f) / 7.0f);
        }
        if (self->t >= 2.0f) {
            float t = 1.0f - Clamp((self->t - 2.0f) / 20.0f);
            if (t > 0.0f) self->subs[4].Set(800.0f * t, 0.785398185f * t, HomingMarkerUpdate_rodata_8036E944, t);
            else self->subs[4].on = 0;
        }
        if (++self->t >= 30.0f) { self->id = 3; self->t = 0.0f; }
        break;
    }
    case 3: {
        float t = WrapFloat(self->t, 0.0f, 10.0f);
        if (t < 5.0f) {
            t = Clamp(t / 5.0f);
            self->subs[0].SetInterpolated(86.0f, 0.0f, HomingMarkerUpdate_rodata_8036E934, HomingMarkerUpdate_rodata_8036E944, t, 1.0f);
        } else {
            t = Clamp((t - 5.0f) / 5.0f);
            self->subs[0].SetInterpolated(86.0f, 0.0f, HomingMarkerUpdate_rodata_8036E944, HomingMarkerUpdate_rodata_8036E934, t, 1.0f);
        }
        self->subs[1].Set(120.0f, 0.0f, HomingMarkerUpdate_rodata_8036E944, 1.0f);
        t = WrapFloat(self->t, 0.0f, 15.0f);
        self->subs[2].SetRGBA(-30.0f * Clamp(t / 10.0f) + 150.0f, 0.0f, HomingMarkerUpdate_rodata_8036E934);
        if (t < 7.0f) self->subs[2].color[3] = 1.0f;
        else {
            float phase = t - 7.0f;
            phase *= 0.5f;
            self->subs[2].color[3] = 1.0f - Clamp(phase);
        }
        self->subs[3].on = 1;
        self->subs[3].sy = 56.0f; self->subs[3].sx = 56.0f;
        t = WrapFloat(self->t, 0.0f, 30.0f) / 30.0f;
        self->subs[3].rot = 0.785398185f * t;
        self->subs[3].color[0] = HomingMarkerUpdate_rodata_8036E944[0]; self->subs[3].color[1] = HomingMarkerUpdate_rodata_8036E944[1];
        self->subs[3].color[2] = HomingMarkerUpdate_rodata_8036E944[2]; self->subs[3].color[3] = HomingMarkerUpdate_rodata_8036E944[3];
        t = WrapFloat(self->t, 0.0f, 30.0f);
        if (t < 15.0f) self->subs[3].color[3] = 1.0f - Clamp(t / 15.0f);
        else self->subs[3].color[3] = Clamp((t - 15.0f) / 15.0f);
        self->subs[4].on = 0;
        if (++self->t >= 60.0f) self->t = 0.0f;
        break;
    }
    case 4: {
        float t = Clamp(self->t / 10.0f);
        self->subs[0].Blend(32.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f, t);
        self->subs[1].Blend(42.0f, 0.0f, HomingMarkerUpdate_rodata_8036E924, 1.0f, t);
        self->subs[3].ApproachSize(300.0f, t);
        self->subs[3].rot += (0.87266463f - self->subs[3].rot) * t;
        self->subs[3].color[0] = HomingMarkerUpdate_rodata_8036E944[0]; self->subs[3].color[1] = HomingMarkerUpdate_rodata_8036E944[1];
        self->subs[3].color[2] = HomingMarkerUpdate_rodata_8036E944[2]; self->subs[3].color[3] = HomingMarkerUpdate_rodata_8036E944[3];
        self->subs[3].color[3] += -self->subs[3].color[3] * t;
        t = Clamp(self->t / 5.0f);
        self->subs[2].Fade(120.0f, 0.0f, HomingMarkerUpdate_rodata_8036E934, t);
        self->subs[4].on = 0;
        if (++self->t >= 10.0f) { self->id = 1; self->t = 0.0f; }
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




struct HomingMarker {
    SharedRef *ref;
    KartDriver *driver;
    void *kart;
    Vec3f target;
    Vec3f cur;
    float phase;
    unsigned int wobble;
    float blend;

    HomingMarker(KartDriver *driver);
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
    HomingTargetRef_Update(self->ref);
    if (self->driver->localPlayer) {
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
    if (self->driver->localPlayer) {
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

HomingMarker::HomingMarker(KartDriver *driver) {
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

/* ---- FloatClampWrap.cpp ---- */
/*
 * 0x80173F5C..0x80173FA4: float clamp and wrap helpers.
 */

extern "C" {

float ClampFloat(float v, float lo, float hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}

float WrapFloat(float v, float lo, float hi) {
    float range = hi - lo;

    for (;;) {
        if (v > hi) {
            v -= range;
        } else if (v < lo) {
            v += range;
        } else {
            return v;
        }
    }
}

}
