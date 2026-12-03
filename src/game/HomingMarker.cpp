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

#include "game/types/Vec3f.h"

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

#include "game/types/SlotDesc.h"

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

#include "game/types/RefSub.h"

struct SharedRef {
    int id;
    float t;
    unsigned char active;
    Vec3f pos;
    RefSub subs[5];

    void SetActive(unsigned char on) {
        if (active != on) {
            active = on;
            if (active == 0 && (id == 2 || id == 3)) {
                id = 4;
                t = 0.0f;
            }
        }
    }

    void SetPos(float x, float y, float z) {
        pos.x = x;
        pos.y = y;
        pos.z = z;
    }

    void Arm() {
        if (id == -1) {
            id = 0;
            t = 0.0f;
            active = 0;
        }
    }

    SharedRef() {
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

    ~SharedRef() {
        if (g_homingSharedEffectRefs > 0) {
            g_homingSharedEffectRefs--;
        }
        if (g_homingSharedEffectRefs <= 0 && g_homingSharedEffect) {
            delete g_homingSharedEffect;
            g_homingSharedEffect = 0;
            g_homingSharedEffectRefs = 0;
        }
    }
};

struct EffectHandle {
    SharedRef *ref;
    float f[7];

    EffectHandle();
    ~EffectHandle();
};

#include "game/types/Vec2f.h"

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
void HomingTargetRef_Update(SharedRef *);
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
    f[0] = 0.0f;
    f[1] = 0.0f;
    f[2] = 0.0f;
    f[3] = 0.0f;
    f[4] = 0.0f;
    f[5] = 0.0f;
    f[6] = 0.0f;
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

