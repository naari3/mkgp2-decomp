/* HomingMarker (0x8017218C..0x80173FA4): the lock-on marker a homing item
 * shows over its target. EffectHandle and HomingReticle draw its layers,
 * HomingMarker follows and locks the target. */
#include "game/RaceSound.h"
#include "game/Scene3D.h"
#include "game/types/clCamera.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/Vec.h"
#include "game/types/SlotDesc.h"
#include "game/types/HomingReticleLayer.h"
#include "game/types/HomingReticle.h"
#include "game/types/Vec2f.h"
#include "game/types/EffectHandle.h"
#include "game/types/KartDriver.h"

extern "C" {
extern const char *g_homingMarkerTextures[2];
}
/* The homing marker .rodata 0x8036E8B0..0x8036E978 (texture names, slot
   table, colors, wobble offsets; the zero initializer of the screen position
   follows from EffectHandle::Update). */
extern "C" const char *g_homingMarkerTextures[2] = { "homing_target.tpl", "target_line.tpl" };
extern "C" const SlotDesc kMarkerSlots[4] = {
    {{1.0f, 1.0f, 78.0f, 78.0f}, 0},
    {{80.0f, 1.0f, 113.0f, 113.0f}, 0},
    {{194.0f, 1.0f, 52.0f, 52.0f}, 0},
    {{0.0f, 0.0f, 128.0f, 128.0f}, 1},
};
extern const float kColorCyan[4] = {0.0f, 1.0f, 1.0f, 1.0f};
extern const float kColorWhite[4] = {1.0f, 1.0f, 1.0f, 1.0f};
extern const float kColorRed[4] = {1.0f, 0.0f, 0.0f, 1.0f};
extern "C" const Vec2f kWobbleAmplitude[3] = {
    {5.0f, 3.0f},
    {3.0f, 5.0f},
    {4.0f, 4.0f},
};

#include "game/types/TPLHolder.h"

extern "C" {
extern const SlotDesc kMarkerSlots[4];
}

struct SharedEffect {
    TPLHolder *objs[2];
    G2DSprite slots[4];

    SharedEffect() {
        int i;

        for (i = 0; i < 2; i++) {
            objs[i] = new TPLHolder(g_homingMarkerTextures[i]);
        }
        for (i = 0; i < 4; i++) {
            int obj = kMarkerSlots[i].obj;

            if (objs[obj]) {
                objs[obj]->InitSprite(&slots[i]);
                objs[obj]->SelectTexture(&slots[i], 0);
                slots[i].SetRect((G2DRect *)&kMarkerSlots[i].rect, 0, 0);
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
    void DrawLayerAt(HomingReticleLayer *sub, int marker, G2DSprite *slot, float x, float y, int drawMode, int blend);
    void DrawLayer(HomingReticleLayer *sub, int marker, int slotIndex, float x, float y, int drawMode, int blend);
};

/*
 * 0x801721B0..0x80172844: homing target marker draw: each active layer of
 * the marker is pushed to its shared sprite slot (position, scale, rotation,
 * color) and drawn.
 */

extern "C" {
SharedEffect *g_homingSharedEffect;
int g_homingSharedEffectRefs;
#include "game/G2DLoad.h"
}

/* Generated behind the functions that call it, being templates. */
template <class T>
T WrapRange(T v, T lo, T hi) {
    T range = hi - lo;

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

template <class T>
T ClampRange(T v, T lo, T hi) {
    if (v > hi) {
        return hi;
    }
    if (v < lo) {
        return lo;
    }
    return v;
}


extern "C" {
#include "game/clGame.h"
}
extern const float kColorCyan[4], kColorWhite[4], kColorRed[4];

#include "game/types/HomingMarker.h"

extern "C" {
extern const Vec2f kWobbleAmplitude[];
#include "game/KartItem.h"
#include "game/MtxTranslationInline.h"
}

/* ---- HomingReticle::Draw ---- */

/*
 * 0x80172844..0x80172948: homing target handle update: projects the world
 * anchor to the screen and eases the marker toward it.
 */
inline void HomingReticle::SetPos(float x, float y, float z) {
    pos.x = x;
    pos.y = y;
    pos.z = z;
}

inline HomingReticle::HomingReticle() {
    int i;

    if (g_homingSharedEffect == 0) {
        g_homingSharedEffect = new SharedEffect();
    }
    g_homingSharedEffectRefs++;
    id = PHASE_OFF;
    t = 0.0f;
    active = 0;
    SetPos(0.0f, 0.0f, 0.0f);
    for (i = 0; i < 5; i++) {
        subs[i].on = 0;
    }
}

inline HomingReticle::~HomingReticle() {
    if (g_homingSharedEffectRefs > 0) {
        g_homingSharedEffectRefs--;
    }
    if (g_homingSharedEffectRefs <= 0 && g_homingSharedEffect) {
        delete g_homingSharedEffect;
        g_homingSharedEffect = 0;
        g_homingSharedEffectRefs = 0;
    }
}

HomingMarker::HomingMarker(KartDriver *driver) {
    reticle = new HomingReticle();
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

HomingMarker::~HomingMarker() {
    delete reticle;
    reticle = 0;
    SoundMgr_Stop(0x6B);
}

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
inline void HomingReticle::SetActive(unsigned char on) {
    if (active != on) {
        active = on;
        if (active == 0 && (id == PHASE_LOCKING || id == PHASE_LOCKED)) {
            id = PHASE_RELEASE;
            t = 0.0f;
        }
    }
}

inline void HomingReticle::Arm() {
    if (id == PHASE_OFF) {
        id = PHASE_APPEAR;
        t = 0.0f;
        active = 0;
    }
}

/* Shows the reticle (from its appear phase) unless it is already up. Returns
 * 1. */
int HomingMarker::Start() {
    if (this->reticle->id == HomingReticle::PHASE_OFF) {
        this->phase = 0.0f;
        this->blend = 0.0f;
        this->reticle->SetActive(0);
        this->reticle->Arm();
    }
    return 1;
}

/* Hides the reticle and, for the local player, stops the lock-on sound
 * (0x6B). */
void HomingMarker::Stop() {
    if (this->reticle->id != HomingReticle::PHASE_OFF) {
        this->reticle->id = HomingReticle::PHASE_OFF;
    }
    if (this->driver->localPlayer) {
        SoundMgr_Stop(0x6B);
    }
}

unsigned char HomingMarker::IsLockedOn() {
    return this->reticle->id == HomingReticle::PHASE_LOCKED;
}

/* Moves the reticle to another kart; the blend toward it starts again. */
void HomingMarker::SetTarget(KartDriver *kart) {
    if (this->kart != kart) {
        this->kart = kart;
        this->phase = 0.0f;
        this->blend = 0.0f;
        this->reticle->SetActive(0);
    }
}

/* Projects a point 5 units above the target kart to the screen, then
 * moves the reticle: centred (320, 220) while it appears; while searching
 * it eases onto the target over 30 frames (then activates the reticle) or,
 * without a target, eases back to the centre over 60 frames and wobbles
 * there in one of three patterns, a new one each second; locking and
 * locked follow the target. For a local player sound 0x6B loops while
 * locked. */
void HomingMarker::Update() {
    clCamera *scene;
    int state;
    float depth;

    scene = GetCourseScene3D();
    if (scene && this->kart) {
        float(*m)[4] = this->kart->GetKartRootMtx();

        Mtx_GetTranslation(&this->target, m);
        this->target.x = 5.0f * m[0][1] + this->target.x;
        this->target.y = 5.0f * m[1][1] + this->target.y;
        this->target.z = 5.0f * m[2][1] + this->target.z;
        scene->ProjectPoint(&this->target.x, &this->target.y, &this->target.z, &depth, this->target.x,
                            this->target.y, this->target.z);
    }
    state = this->reticle->id;
    switch (state) {
    case HomingReticle::PHASE_APPEAR:
        this->cur.x = 320.0f;
        this->cur.y = 220.0f;
        this->cur.z = 0.0f;
        break;
    case HomingReticle::PHASE_SEARCH:
        if (this->kart) {
            this->blend += 0.033333335f;
            if (this->blend > 1.0f) {
                this->blend = 1.0f;
                this->reticle->SetActive(1);
            }
            this->cur.x += this->blend * (this->target.x - this->cur.x);
            this->cur.y += this->blend * (this->target.y - this->cur.y);
            this->cur.z += this->blend * (this->target.z - this->cur.z);
        } else {
            if (this->blend < 1.0f) {
                this->blend += 0.016666668f;
                if (this->blend > 1.0f) {
                    this->blend = 1.0f;
                }
                this->cur.x += (320.0f - this->cur.x) * this->blend;
                this->cur.y += (220.0f - this->cur.y) * this->blend;
                this->cur.z += -this->cur.z * this->blend;
            } else {
                this->cur.x = 320.0f;
                this->cur.y = 220.0f;
                this->cur.z = 0.0f;
            }
            if ((this->phase += 1.0f) >= 60.0f) {
                this->phase = 0.0f;
                if (++this->wobble >= 3) {
                    this->wobble = 0;
                }
            }
            this->cur.x = kWobbleAmplitude[this->wobble].x * LUT_Sin12Bit(6.0f * this->phase) + this->cur.x;
            this->cur.y = kWobbleAmplitude[this->wobble].y * LUT_Sin12Bit(6.0f * this->phase) + this->cur.y;
        }
        break;
    case HomingReticle::PHASE_LOCKING:
    case HomingReticle::PHASE_LOCKED:
        this->cur = this->target;
        break;
    }
    this->reticle->SetPos(this->cur.x, this->cur.y, this->cur.z);
    this->reticle->Update();
    if (this->driver->localPlayer) {
        if (state == HomingReticle::PHASE_LOCKED) {
            if (!SoundMgr_IsActive(0x6B)) {
                SoundMgr_PlaySE(0x6B);
            }
        } else {
            SoundMgr_Stop(0x6B);
        }
    }
}

void HomingMarker::Draw() {
    reticle->Draw();
}

EffectHandle::EffectHandle() {
    reticle = new HomingReticle();
    anchor.x = 0.0f;
    anchor.y = 0.0f;
    anchor.z = 0.0f;
    cur.x = 0.0f;
    cur.y = 0.0f;
    cur.z = 0.0f;
    blend = 0.0f;
}

EffectHandle::~EffectHandle() {
    if (reticle) {
        delete reticle;
        reticle = 0;
    }
}

/* Shows the reticle (from its appear phase) unless it is already up, fully
 * blended in. Returns 1. */
int EffectHandle::Arm() {
    HomingReticle *st = reticle;

    if (st->id == HomingReticle::PHASE_OFF) {
        st->id = HomingReticle::PHASE_APPEAR;
        st->t = 0.0f;
        st->active = 0;
    }
    blend = 1.0f;
    return 1;
}

void EffectHandle::Reset() {
    if (reticle->id != HomingReticle::PHASE_OFF) {
        reticle->id = HomingReticle::PHASE_OFF;
    }
}

/* Move the effect's anchor; the blend toward it starts again. */
void EffectHandle::SetPosition(Vec *pos) {
    if (anchor.x != pos->x || anchor.y != pos->y || anchor.z != pos->z) {
        anchor = *pos;
        blend = 0.0f;
    }
}

/* Homing-target marker animation. */
static inline float Interpolate(const float &from, const float &to, float t) {
    return t * (to - from) + from;
}

static inline float Approach(float from, float to, float t) {
    float delta = to - from;
    return delta * t + from;
}

inline void HomingReticleLayer::ApproachSize(float size, float t) {
    sx = Approach(sx, size, t);
    sy = Approach(sy, size, t);
}

inline void HomingReticleLayer::SetScalar(const float &scale, float rotation, float red, float green, float blue,
                              float alpha) {
    on = 1;
    sy = scale;
    sx = scale;
    rot = rotation;
    color[0] = red;
    color[1] = green;
    color[2] = blue;
    color[3] = alpha;
}

inline void HomingReticleLayer::Set(float scale, float rotation, const float *rgb, float alpha) {
    SetScalar(scale, rotation, rgb[0], rgb[1], rgb[2], alpha);
}

inline void HomingReticleLayer::SetRGBA(float scale, float rotation, const float *rgba) {
    on = 1;
    sy = scale;
    sx = scale;
    rot = rotation;
    color[0] = rgba[0];
    color[1] = rgba[1];
    color[2] = rgba[2];
    color[3] = rgba[3];
}

/* Moves the size and colour toward scale and rgb by t while the alpha fades
 * out by t. */
inline void HomingReticleLayer::Fade(float scale, float rotation, const float *rgb, float t) {
    ApproachSize(scale, t);
    rot = rotation;
    color[0] = Interpolate(color[0], rgb[0], t);
    color[1] = Interpolate(color[1], rgb[1], t);
    color[2] = Interpolate(color[2], rgb[2], t);
    color[3] += -color[3] * t;
}

inline void HomingReticleLayer::SetInterpolated(float scale, float rotation, const float *a, const float *b, float t,
                                    float alpha) {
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

/* Moves the size and colour toward scale, rgb and alpha by t. */
inline void HomingReticleLayer::Blend(float scale, float rotation, const float *rgb, float alpha, float t) {
    ApproachSize(scale, t);
    rot = rotation;
    color[0] = Interpolate(color[0], rgb[0], t);
    color[1] = Interpolate(color[1], rgb[1], t);
    color[2] = Interpolate(color[2], rgb[2], t);
    color[3] = Approach(color[3], alpha, t);
}

static inline float Clamp(float v) {
    return ClampRange<float>(v, 0.0f, 1.0f);
}

/* A triangle wave of period 10: 0 up to 1 at 5 and back down. */
static inline float Pulse(float v) {
    v = WrapRange<float>(v, 0.0f, 10.0f);
    if (v >= 5.0f) {
        v = 1.0f - (v - 5.0f) / 5.0f;
    } else {
        v = v / 5.0f;
    }
    return v;
}

/* One frame of the reticle (phases in HomingReticle::Phase): sets each
 * layer's size, rotation and colour (cyan while searching, turning red
 * while it locks on) and steps the phase when its time is up: APPEAR 15
 * frames, SEARCH 30, LOCKING 30, LOCKED loops every 60. */
void HomingReticle::Update() {
    if (id == PHASE_OFF) {
        return;
    }
    switch (id) {
    case PHASE_APPEAR: {
        if (this->t < 10.0f) {
            float t = Clamp(this->t / 10.0f);
            subs[0].Set(32.0f * t, 0.0f, kColorCyan, t);
            subs[1].Set(-74.0f * t + 116.0f, 0.0f, kColorCyan, 1.0f);
            subs[2].Set(-74.0f * t + 116.0f, 0.0f, kColorWhite, 1.0f);
        } else {
            float t = Clamp((this->t - 10.0f) / 5.0f);
            subs[0].Set(32.0f, 0.0f, kColorCyan, 1.0f - t);
            subs[1].Set(42.0f, 0.0f, kColorCyan, 1.0f);
            subs[2].Set(22.0f * t + 42.0f, 0.0f, kColorWhite, 1.0f - t);
        }
        subs[3].on = 0;
        subs[4].on = 0;
        if (++this->t >= 15.0f) {
            this->t = 0.0f;
            id = PHASE_SEARCH;
        }
        break;
    }
    case PHASE_SEARCH: {
        float t = Pulse(this->t);
        subs[0].Set(32.0f, 0.0f, kColorCyan, t);
        subs[1].Set(42.0f, 0.0f, kColorCyan, 1.0f);
        subs[2].on = 0;
        subs[3].on = 0;
        subs[4].on = 0;
        if (++this->t >= 30.0f) {
            if (active) {
                id = PHASE_LOCKING;
            }
            this->t = 0.0f;
        }
        break;
    }
    case PHASE_LOCKING: {
        if (this->t < 15.0f) {
            float t = WrapRange<float>(this->t, 0.0f, 10.0f);
            if (t >= 5.0f) {
                t = 1.0f - (t - 5.0f) / 5.0f;
            } else {
                t = t / 5.0f;
            }
            subs[0].Set(32.0f, 0.0f, kColorCyan, t);
            subs[1].Set(42.0f, 0.0f, kColorCyan, t);
            subs[2].on = 0;
        } else {
            float t = Clamp((this->t - 15.0f) / 10.0f);
            subs[0].SetInterpolated(54.0f * t + 32.0f, 0.0f, kColorCyan, kColorWhite, t, 1.0f);
            {
                float alpha = Clamp(2.0f * (t - 0.5f));
                subs[1].SetInterpolated(78.0f * t + 42.0f, 0.0f, kColorCyan, kColorRed, t, alpha);
            }
            subs[2].on = 0;
        }
        if (this->t >= 13.0f) {
            float t = Clamp((this->t - 13.0f) / 17.0f);
            subs[3].SetRGBA(-244.0f * t + 300.0f, 0.7853982f * (1.0f - t), kColorRed);
            subs[3].color[3] = Clamp((this->t - 13.0f) / 7.0f);
        }
        if (this->t >= 2.0f) {
            float t = 1.0f - Clamp((this->t - 2.0f) / 20.0f);
            if (t > 0.0f) {
                subs[4].Set(800.0f * t, 0.7853982f * t, kColorRed, t);
            } else {
                subs[4].on = 0;
            }
        }
        if (++this->t >= 30.0f) {
            id = PHASE_LOCKED;
            this->t = 0.0f;
        }
        break;
    }
    case PHASE_LOCKED: {
        float t = WrapRange<float>(this->t, 0.0f, 10.0f);
        if (t < 5.0f) {
            t = Clamp(t / 5.0f);
            subs[0].SetInterpolated(86.0f, 0.0f, kColorWhite, kColorRed, t, 1.0f);
        } else {
            t = Clamp((t - 5.0f) / 5.0f);
            subs[0].SetInterpolated(86.0f, 0.0f, kColorRed, kColorWhite, t, 1.0f);
        }
        subs[1].Set(120.0f, 0.0f, kColorRed, 1.0f);
        t = WrapRange<float>(this->t, 0.0f, 15.0f);
        subs[2].SetRGBA(-30.0f * Clamp(t / 10.0f) + 150.0f, 0.0f, kColorWhite);
        if (t < 7.0f) {
            subs[2].color[3] = 1.0f;
        } else {
            float phase = t - 7.0f;
            phase *= 0.5f;
            subs[2].color[3] = 1.0f - Clamp(phase);
        }
        subs[3].on = 1;
        subs[3].sy = 56.0f;
        subs[3].sx = 56.0f;
        t = WrapRange<float>(this->t, 0.0f, 30.0f) / 30.0f;
        subs[3].rot = 0.7853982f * t;
        subs[3].color[0] = kColorRed[0];
        subs[3].color[1] = kColorRed[1];
        subs[3].color[2] = kColorRed[2];
        subs[3].color[3] = kColorRed[3];
        t = WrapRange<float>(this->t, 0.0f, 30.0f);
        if (t < 15.0f) {
            subs[3].color[3] = 1.0f - Clamp(t / 15.0f);
        } else {
            subs[3].color[3] = Clamp((t - 15.0f) / 15.0f);
        }
        subs[4].on = 0;
        if (++this->t >= 60.0f) {
            this->t = 0.0f;
        }
        break;
    }
    case PHASE_RELEASE: {
        float t = Clamp(this->t / 10.0f);
        subs[0].Blend(32.0f, 0.0f, kColorCyan, 1.0f, t);
        subs[1].Blend(42.0f, 0.0f, kColorCyan, 1.0f, t);
        subs[3].ApproachSize(300.0f, t);
        subs[3].rot += (0.87266463f - subs[3].rot) * t;
        subs[3].color[0] = kColorRed[0];
        subs[3].color[1] = kColorRed[1];
        subs[3].color[2] = kColorRed[2];
        subs[3].color[3] = kColorRed[3];
        subs[3].color[3] += -subs[3].color[3] * t;
        t = Clamp(this->t / 5.0f);
        subs[2].Fade(120.0f, 0.0f, kColorWhite, t);
        subs[4].on = 0;
        if (++this->t >= 10.0f) {
            id = PHASE_SEARCH;
            this->t = 0.0f;
        }
        break;
    }
    }
}

void EffectHandle::Update() {
    clCamera *scene;
    Vec screen = { 0.0f, 0.0f, 0.0f };
    float depth;

    scene = GetCourseScene3D();
    if (scene) {
        scene->ProjectPoint(&screen.x, &screen.y, &screen.z, &depth, anchor.x, anchor.y, anchor.z);
    }
    blend += 0.033333335f;
    if (blend > 1.0f) {
        blend = 1.0f;
    }
    cur.x += blend * (screen.x - cur.x);
    cur.y += blend * (screen.y - cur.y);
    cur.z += blend * (screen.z - cur.z);
    reticle->SetPos(cur.x, cur.y, cur.z);
    reticle->Update();
}

inline void SharedEffect::DrawLayerAt(HomingReticleLayer *sub, int marker, G2DSprite *slot, float x, float y,
                               int drawMode, int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int obj = kMarkerSlots[marker].obj;

        if (objs[obj]) {
            slot->SetPos(x, y, 1.0f);
            slot->SetScale(sub->sx / kMarkerSlots[marker].rect.width, sub->sy / kMarkerSlots[marker].rect.height);
            slot->SetAngle(rot);
            slot->SetRGBA((int)ClampRange<float>(255.0f * sub->color[0], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[1], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[2], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[3], 0.0f, 255.0f));
            slot->drawMode = drawMode;
            slot->SetBlend(4, blend);
            objs[obj]->DrawAtZ(slot, -1.0f);
        }
    }
}

inline void SharedEffect::DrawLayer(HomingReticleLayer *sub, int marker, int slotIndex, float x, float y,
                             int drawMode, int blend) {
    if (sub->on) {
        float rot = sub->rot;
        int obj = kMarkerSlots[marker].obj;

        if (objs[obj]) {
            G2DSprite *slot = &slots[slotIndex];

            slot->SetPos(x, y, 1.0f);
            slot->SetScale(sub->sx / kMarkerSlots[marker].rect.width, sub->sy / kMarkerSlots[marker].rect.height);
            slot->SetAngle(rot);
            slot->SetRGBA((int)ClampRange<float>(255.0f * sub->color[0], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[1], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[2], 0.0f, 255.0f),
                          (int)ClampRange<float>(255.0f * sub->color[3], 0.0f, 255.0f));
            slots[slotIndex].drawMode = drawMode;
            slot->SetBlend(4, blend);
            objs[obj]->DrawAtZ(slot, -1.0f);
        }
    }
}

/* Draws the five layers at the marker's screen position, unless it is off
 * or behind the camera: layer 0 from slot 0, layers 1 and 2
 * from slot 1, 3 from slot 2 and 4 from slot 3. */
void HomingReticle::Draw() {
    SharedEffect *fx;
    float x;
    float y;

    if (id == PHASE_OFF) {
        return;
    }
    if (pos.z > 0.0f) {
        return;
    }
    fx = g_homingSharedEffect;
    if (fx == 0) {
        return;
    }
    G2D_Begin(0);
    y = pos.y;
    x = pos.x;
    fx->DrawLayerAt(&subs[0], 0, &fx->slots[0], x, y, 2, 5);
    fx->DrawLayer(&subs[1], 1, 1, x, y, 2, 5);
    fx->DrawLayer(&subs[2], 1, 1, x, y, 0, 1);
    fx->DrawLayer(&subs[3], 2, 2, x, y, 2, 1);
    fx->DrawLayer(&subs[4], 3, 3, x, y, 0, 1);
    G2D_End();
}

/* EffectHandle::Draw, the first function of the unit (0x8017218C). */
void EffectHandle::Draw() {
    reticle->Draw();
}
