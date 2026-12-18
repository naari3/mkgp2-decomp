/* The fairy map effect. Built with -inline deferred, which emits the
 * functions in reverse source order (target: draw, update, destructor,
 * constructor). */
#include "game/EffectFA_private.h"

/* The model and joint the effects share, and how many effects use them. */
extern "C" {
clNormal3D *g_mapEffectFASharedModel;
HSD_JObj *g_mapEffectFASharedJoint;
int g_mapEffectFARefCount;
}
/* --- owned .rodata 0x8036D960..0x8036DD8C (tools/own_data.py) --- */
extern "C" const char EffectFA_Ctor_rodata_8036D960[1020] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85 };
extern "C" const char lbl_8036DD5C[] = "magic_stick.dat";
extern "C" const char lbl_8036DD6C[] = "magic_pink.dat";
extern "C" const char lbl_8036DD7C[] = "magic_white.dat";
extern "C" const char *g_magicEffectFiles[3] = { lbl_8036DD5C, lbl_8036DD6C, lbl_8036DD7C };
extern "C" clNormal3D *g_mapEffectFAModels[3] = { 0, 0, 0 };
/* Animation keys of the magic effects: type 0 waits, 1 tweens to (x, scale, y)
 * over duration frames, 2 ends. */
struct EffectKey {
    int type;
    float duration, x, scale, y;
};
extern "C" {
const EffectKey g_magicStickKeys[3] = {
    { 1, 46.0f, 1.0f, 0.5f, 0.0f },
    { 1, 14.0f, 1.0f, 0.5f, 0.0f },
    { 2, 0.0f, 1.0f, 1.5f, 0.0f }
};
const EffectKey g_magicPinkInazumaKeys[5] = {
    { 0, 50.0f, 0.0f, 0.0f, 0.0f },
    { 1, 4.0f, 1.0f, 0.3f, 0.0f },
    { 1, 10.0f, 1.0f, 1.5f, 0.18430677f },
    { 1, 3.0f, 1.0f, 2.8f, 0.6447246f },
    { 2, 0.0f, 0.0f, 3.0f, 0.7853982f }
};
const EffectKey g_magicPinkObiKeys[5] = {
    { 0, 46.0f, 0.0f, 0.0f, 0.0f },
    { 1, 4.0f, 1.0f, 0.3f, 0.0f },
    { 1, 13.0f, 1.0f, 1.5f, 0.0f },
    { 1, 3.0f, 1.0f, 0.3f, 0.0f },
    { 2, 0.0f, 0.0f, 3.0f, 0.0f }
};
const EffectKey g_magicGreenKeys[4] = {
    { 0, 49.0f, 0.0f, 0.0f, 0.0f },
    { 1, 11.0f, 1.0f, 0.2f, 0.0f },
    { 1, 3.0f, 1.0f, 2.8f, 0.0f },
    { 2, 0.0f, 0.0f, 3.0f, 0.0f }
};
const EffectKey g_magicWhiteKeys[4] = {
    { 0, 47.0f, 0.0f, 0.0f, 0.0f },
    { 1, 11.0f, 1.0f, 0.2f, 0.0f },
    { 1, 3.0f, 1.0f, 2.8f, 0.0f },
    { 2, 0.0f, 1.0f, 1.5f, 0.0f }
};
const EffectKey g_magicWhiteFadeKeys[4] = {
    { 0, 50.0f, 0.0f, 0.0f, 0.0f },
    { 1, 11.0f, 1.0f, 0.2f, 0.0f },
    { 1, 3.0f, 1.0f, 2.8f, 0.0f },
    { 2, 0.0f, 1.0f, 1.5f, 0.0f }
};
const MapEffectDef g_magicEffectDefs[6] = {
    { 0, "ef_magic_magic_stick_joint", (void *)g_magicStickKeys },
    { 1, "ef_magic_pink_inazuma_joint", (void *)g_magicPinkInazumaKeys },
    { 1, "ef_magic_pink_obi_joint", (void *)g_magicPinkObiKeys },
    { 2, "ef_magic_green_joint", (void *)g_magicGreenKeys },
    { 2, "ef_magic_white_joint", (void *)g_magicWhiteKeys },
    { 2, "ef_magic_white_joint", (void *)g_magicWhiteFadeKeys }
};
const Vec3f g_magicEffectOrigin = {0.0f, 0.0f, 0.0f};
/* An HSD_JObj assert string and the Kamek model/joint names. */
const char EffectFA_Draw_rodata_8036E054[84] = {
    33, 40, 106, 111, 98, 106, 45, 62, 102, 108, 97, 103,
    115, 32, 38, 32, 74, 79, 66, 74, 95, 85, 83, 69,
    95, 81, 85, 65, 84, 69, 82, 78, 73, 79, 78, 41,
    0, 0, 0, 0, 75, 80, 67, 95, 107, 97, 109, 101,
    99, 107, 46, 100, 97, 116, 0, 0, 75, 80, 67, 95,
    99, 104, 97, 114, 97, 95, 115, 116, 105, 99, 107, 95,
    110, 117, 108, 108, 95, 106, 111, 105, 110, 116, 0, 0
};
}
static inline void InitModels() {
    for (int i = 0; i < 3; i++) {
        g_mapEffectFAModels[i] = new clNormal3D(g_magicEffectFiles[i], 0);
        HSD_JObjSetFlagsAll(Archive_GetRootJObj(g_mapEffectFAModels[i]), 0x200);
        JObjTree_SetMObjBuffers(Archive_GetRootJObj(g_mapEffectFAModels[i]), lbl_80495988);
    }
}

MapEffectFA::MapEffectFA() {
    const char *data = EffectFA_Ctor_rodata_8036D960;
    if (g_mapEffectFARefCount == 0) {
        g_mapEffectFASharedModel = new clNormal3D(data + 0x71c, 1);
        clNormal3D_SetScale(g_mapEffectFASharedModel, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        g_mapEffectFASharedJoint = ResolveJointByName(g_mapEffectFASharedModel, data + 0x72c);
        MObjDefaultClass_Override();
        InitModels();
        MObjDefaultClass_Restore();
    }
    g_mapEffectFARefCount++;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    radius = 1.5f;
    active = 0;
    released = 0;
    state = 0;
    phase = 0.0f;
    yaw = 0.0f;
    int i;
    MapEffectDef *defs = (MapEffectDef *)(data + 0x6a0);
    for (i = 0; i < 6; i++) {
        parts[i].joint = ResolveJointByName(g_mapEffectFAModels[defs[i].model], defs[i].joint);
        parts[i].frame = -1;
        parts[i].time = 0.0f;
        parts[i].x = 0.0f;
        parts[i].scale = 1.0f;
        parts[i].y = 0.0f;
    }
    soundPlayed = 0;
}

extern "C" {
void Object_DtorWithGXSync(void *p, int flag);
void MemoryManager_TimedFree(void *p);
}

static inline void Release(void) {
    int i;
    if (g_mapEffectFASharedModel != 0) {
        delete g_mapEffectFASharedModel;
        g_mapEffectFASharedModel = 0;
    }
    for (i = 0; i < 3; i++) {
        if (g_mapEffectFAModels[i] != 0) {
            delete g_mapEffectFAModels[i];
            g_mapEffectFAModels[i] = 0;
        }
    }
}

MapEffectFA::~MapEffectFA() {
    if (g_mapEffectFARefCount > 0 && --g_mapEffectFARefCount == 0) {
        Release();
    }
}

extern "C" {
extern const MapEffectDef g_magicEffectDefs[6];
extern const Vec3f g_magicEffectOrigin;
float LUT_Sin12Bit(float);
void *GetCourseScene3D();
void CObj_GetEyePosition(void *, Vec3f *);
unsigned char SoundMgr_PlaySE(int);

void MapEffectFA_Update(MapEffectFA *self) {
    if (g_mapEffectFASharedModel == 0) return;
    switch (self->state) {
    case 0:
        if (!self->active) return;
        self->state = 1;
        self->phase = 0.0f;
        self->timer = 0.0f;
        self->alpha = 0.0f;
        break;
    case 1:
        self->timer += 1.0f;
        self->alpha = LUT_Sin12Bit(3.0f * self->timer);
        self->phase = 80.0f * self->alpha;
        if (self->timer >= 30.0f) {
            self->state = 3;
            self->phase = 161.0f;
            self->alpha = 1.0f;
            self->parts[0].frame = 0;
            self->parts[1].frame = 0;
            self->parts[2].frame = 0;
            self->parts[3].frame = 0;
            self->parts[4].frame = 0;
            self->parts[5].frame = 0;
        }
        break;
    case 2:
        self->phase += 1.0f;
        if (self->phase > 160.0f) self->phase = 81.0f;
        break;
    case 3:
        self->phase += 1.0f;
        if (self->phase <= 240.0f) {
            if (self->active && self->phase >= 210.0f) {
                self->released = 1;
                self->active = 0;
            }
        } else {
            self->state = 4;
            self->phase = 241.0f;
        }
        break;
    case 4:
        self->phase += 1.0f;
        self->alpha = 1.0f - LUT_Sin12Bit(1.8367347f * (self->phase - 241.0f));
        if (self->phase > 290.0f) {
            self->state = 0;
            self->alpha = 0.0f;
        }
        break;
    }
    void *scene = GetCourseScene3D();
    Vec3f delta = g_magicEffectOrigin;
    if (scene) {
        Vec3f camera;
        CObj_GetEyePosition(scene, &camera);
        Vec3_Subtract(&camera, &self->position, &delta);
        self->yaw = atan2(delta.x, delta.z);
    }
    if (self->state == 3 && self->phase > 30.0f && !self->soundPlayed) {
        if (delta.x * delta.x + delta.z * delta.z <= 1280000.0f) {
            if (SoundMgr_PlaySE(0x35)) self->soundPlayed = 1;
        }
    }
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &self->parts[i];
        if (p->frame >= 0) {
            for (;;) {
                EffectKey *k = (EffectKey *)g_magicEffectDefs[i].animation + p->frame;
                if (k->type == 2) {
                    p->frame = -1;
                    p->time = 0.0f;
                    break;
                }
                p->time += 1.0f;
                if (p->time >= k->duration) {
                    p->frame++;
                    p->time = 0.0f;
                    continue;
                }
                if (k->type == 1) {
                    float t = p->time / k->duration;
                    EffectKey *next = (EffectKey *)g_magicEffectDefs[i].animation + (p->frame + 1);
                    p->x = t * (next->x - k->x) + k->x;
                    p->scale = t * (next->scale - k->scale) + k->scale;
                    p->y = t * (next->y - k->y) + k->y;
                } else {
                    p->x = 0.0f;
                }
                break;
            }
        }
        if (p->frame < 0) {
            if (i == 0) {
                p->x = 0.1f * LUT_Sin12Bit(45.0f * self->phase) + 0.9f;
                p->scale = 0.5f;
            } else {
                p->x = 0.0f;
            }
        }
    }
}
}

extern "C" {
extern const char EffectFA_Draw_rodata_8036E054[];
void Object_SetJObjPositionVec(clNormal3D *, Vec3f *);
void Object_SetJObjRotationY(clNormal3D *, float);
void Object_SetJObjScaleXYZ(clNormal3D *, float, float, float);
void Object_SetColorAlphaOnly(clNormal3D *, float, int);
void Object_SetField8_AndDirty(clNormal3D *, float);
void clNormal3D_Exec(clNormal3D *);
void Object_RenderJObjTree(clNormal3D *, int);
void HSD_JObjSetupMatrixSub(HSD_JObj *);
void JObjTree_SetAdjustColorAlpha(HSD_JObj *, int);
}
static inline unsigned char MatrixIsDirty(HSD_JObj *j) {
    if (!j) __assert("jobj.h", 0x25d, "jobj");
    unsigned char result = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result = 1;
    return result;
}
static inline void SetupMatrix(HSD_JObj *j) {
    if (!j) return;
    if (MatrixIsDirty(j)) HSD_JObjSetupMatrixSub(j);
}
static inline float (*GetMatrix(HSD_JObj *j))[4] {
    if (!j) __assert("jobj.h", 0x47c, "jobj");
    SetupMatrix(j);
    return j->mtx;
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !MatrixIsDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetPosition(HSD_JObj *j, const Vec3f *v) {
    if (!j) __assert("jobj.h", 0x3a9, "jobj");
    j->translate = *v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleX(HSD_JObj *j, float f) {
    if (!j) __assert("jobj.h", 0x325, "jobj");
    ((float *)j)[0x2c/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleY(HSD_JObj *j, float f) {
    if (!j) __assert("jobj.h", 0x333, "jobj");
    ((float *)j)[0x30/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleZ(HSD_JObj *j, float f) {
    if (!j) __assert("jobj.h", 0x341, "jobj");
    ((float *)j)[0x34/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetRotationZ(HSD_JObj *j, float f) {
    if (!j) __assert("jobj.h", 0x2cc, "jobj");
    if (j->flags & 0x20000) __assert("jobj.h", 0x2cd, (char *)EffectFA_Draw_rodata_8036E054);
    j->rotate.z = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
extern "C" void MapEffectFA_Draw(MapEffectFA *self) {
    if (self->state == 0) return;
    Object_SetJObjPositionVec(g_mapEffectFASharedModel, &self->position);
    Object_SetJObjRotationY(g_mapEffectFASharedModel, self->yaw);
    Object_SetJObjScaleXYZ(g_mapEffectFASharedModel, self->radius, self->radius, self->radius);
    Object_SetColorAlphaOnly(g_mapEffectFASharedModel, self->alpha, 0);
    Object_SetField8_AndDirty(g_mapEffectFASharedModel, self->phase);
    clNormal3D_Exec(g_mapEffectFASharedModel);
    Object_RenderJObjTree(g_mapEffectFASharedModel, 7);
    float (*matrix)[4] = GetMatrix(g_mapEffectFASharedJoint);
    Vec3f position;
    position.x = matrix[0][3];
    position.y = matrix[1][3];
    position.z = matrix[2][3];
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &self->parts[i];
        if (p->joint && !(p->x <= 0.0f)) {
            float alphaFactor = self->alpha;
            float partAlpha = 255.0f * p->x;
            int alpha = partAlpha * alphaFactor;
            float scale = self->radius * p->scale;
            SetPosition(p->joint, &position);
            SetScaleX(p->joint, scale);
            SetScaleY(p->joint, scale);
            SetScaleZ(p->joint, scale);
            SetRotationZ(p->joint, p->y);
            JObjTree_SetAdjustColorAlpha(p->joint, alpha);
            HSD_JObjDispAll(p->joint, 0, 7, 0);
        }
    }
}
