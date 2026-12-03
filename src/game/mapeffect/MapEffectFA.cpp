/* The fairy map effect. Built with -inline deferred, which emits the
 * functions in reverse source order (target: draw, update, destructor,
 * constructor). */
#include "game/EffectFA_private.h"
/* --- owned .rodata 0x8036D960..0x8036DD8C (tools/own_data.py) --- */
extern "C" const char EffectFA_Ctor_rodata_8036D960[1020] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85 };
extern "C" const char lbl_8036DD5C[] = "magic_stick.dat";
extern "C" const char lbl_8036DD6C[] = "magic_pink.dat";
extern "C" const char lbl_8036DD7C[] = "magic_white.dat";
static inline void InitModels() {
    for (int i = 0; i < 3; i++) {
        g_mapEffectFAModels[i] = new clNormal3D(EffectFA_Ctor_data_80491218[i], 0);
        HSD_JObjSetFlagsAll(Archive_GetRootJObj(g_mapEffectFAModels[i]), 0x200);
        JObjTree_SetMObjBuffers(Archive_GetRootJObj(g_mapEffectFAModels[i]), lbl_80495988);
    }
}

MapEffectFA::MapEffectFA() {
    const char *data = EffectFA_Ctor_rodata_8036D960;
    if (g_mapEffectFARefCount == 0) {
        g_mapEffectFASharedModel = new clNormal3D(data + 0x71c, 1);
        clNormal3D_SetScale(g_mapEffectFASharedModel, lbl_806D8C28, 0, lbl_806D8C30, lbl_806D8C28, lbl_806D8C28);
        g_mapEffectFASharedJoint = ResolveJointByName(g_mapEffectFASharedModel, data + 0x72c);
        MObjDefaultClass_Override();
        InitModels();
        MObjDefaultClass_Restore();
    }
    g_mapEffectFARefCount++;
    position.x = lbl_806D8C28;
    position.y = lbl_806D8C28;
    position.z = lbl_806D8C28;
    radius = lbl_806D8C74;
    active = 0;
    released = 0;
    state = 0;
    phase = lbl_806D8C28;
    yaw = lbl_806D8C28;
    int i;
    MapEffectDef *defs = (MapEffectDef *)(data + 0x6a0);
    for (i = 0; i < 6; i++) {
        parts[i].joint = ResolveJointByName(g_mapEffectFAModels[defs[i].model], defs[i].joint);
        parts[i].frame = -1;
        parts[i].time = lbl_806D8C28;
        parts[i].x = lbl_806D8C28;
        parts[i].scale = lbl_806D8C30;
        parts[i].y = lbl_806D8C28;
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


struct EffectKey {
    int type;
    float duration, x, scale, y;
};
extern "C" {
extern MapEffectDef EffectFA_Update_rodata_8036E000[6];
extern Vec3f EffectFA_Update_rodata_8036E048;
extern const float lbl_806D8C34, lbl_806D8C38, lbl_806D8C3C, lbl_806D8C40;
extern const float lbl_806D8C44, lbl_806D8C48, lbl_806D8C4C, lbl_806D8C50;
extern const float lbl_806D8C54, lbl_806D8C58, lbl_806D8C5C, lbl_806D8C60;
extern const float lbl_806D8C64, lbl_806D8C68, lbl_806D8C6C, lbl_806D8C70;
float LUT_Sin12Bit(float);
void *GetCourseScene3D();
void CObj_LoadProjMatrix(void *, Vec3f *);
unsigned char SoundMgr_PlaySE(int);

void MapEffectFA_Update(MapEffectFA *self) {
    if (g_mapEffectFASharedModel == 0) return;
    switch (self->state) {
    case 0:
        if (!self->active) return;
        self->state = 1;
        self->phase = lbl_806D8C28;
        self->timer = lbl_806D8C28;
        self->alpha = lbl_806D8C28;
        break;
    case 1:
        self->timer += lbl_806D8C30;
        self->alpha = LUT_Sin12Bit(lbl_806D8C34 * self->timer);
        self->phase = lbl_806D8C38 * self->alpha;
        if (self->timer >= lbl_806D8C3C) {
            self->state = 3;
            self->phase = lbl_806D8C40;
            self->alpha = lbl_806D8C30;
            self->parts[0].frame = 0;
            self->parts[1].frame = 0;
            self->parts[2].frame = 0;
            self->parts[3].frame = 0;
            self->parts[4].frame = 0;
            self->parts[5].frame = 0;
        }
        break;
    case 2:
        self->phase += lbl_806D8C30;
        if (self->phase > lbl_806D8C44) self->phase = lbl_806D8C48;
        break;
    case 3:
        self->phase += lbl_806D8C30;
        if (self->phase <= lbl_806D8C4C) {
            if (self->active && self->phase >= lbl_806D8C50) {
                self->released = 1;
                self->active = 0;
            }
        } else {
            self->state = 4;
            self->phase = lbl_806D8C54;
        }
        break;
    case 4:
        self->phase += lbl_806D8C30;
        self->alpha = lbl_806D8C30 - LUT_Sin12Bit(lbl_806D8C58 * (self->phase - lbl_806D8C54));
        if (self->phase > lbl_806D8C5C) {
            self->state = 0;
            self->alpha = lbl_806D8C28;
        }
        break;
    }
    void *scene = GetCourseScene3D();
    Vec3f delta = EffectFA_Update_rodata_8036E048;
    if (scene) {
        Vec3f camera;
        CObj_LoadProjMatrix(scene, &camera);
        Vec3_Subtract(&camera, &self->position, &delta);
        self->yaw = atan2(delta.x, delta.z);
    }
    if (self->state == 3 && self->phase > lbl_806D8C3C && !self->soundPlayed) {
        if (delta.x * delta.x + delta.z * delta.z <= lbl_806D8C60) {
            if (SoundMgr_PlaySE(0x35)) self->soundPlayed = 1;
        }
    }
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &self->parts[i];
        if (p->frame >= 0) {
            for (;;) {
                EffectKey *k = (EffectKey *)EffectFA_Update_rodata_8036E000[i].animation + p->frame;
                if (k->type == 2) {
                    p->frame = -1;
                    p->time = lbl_806D8C28;
                    break;
                }
                p->time += lbl_806D8C30;
                if (p->time >= k->duration) {
                    p->frame++;
                    p->time = lbl_806D8C28;
                    continue;
                }
                if (k->type == 1) {
                    float t = p->time / k->duration;
                    EffectKey *next = (EffectKey *)EffectFA_Update_rodata_8036E000[i].animation + (p->frame + 1);
                    p->x = t * (next->x - k->x) + k->x;
                    p->scale = t * (next->scale - k->scale) + k->scale;
                    p->y = t * (next->y - k->y) + k->y;
                } else {
                    p->x = lbl_806D8C28;
                }
                break;
            }
        }
        if (p->frame < 0) {
            if (i == 0) {
                p->x = lbl_806D8C68 * LUT_Sin12Bit(lbl_806D8C6C * self->phase) + lbl_806D8C64;
                p->scale = lbl_806D8C70;
            } else {
                p->x = lbl_806D8C28;
            }
        }
    }
}
}


extern "C" {
extern char lbl_806D8C18[7], lbl_806D8C20[5];
extern char EffectFA_Draw_rodata_8036E054[];
extern const float lbl_806D8C2C;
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
    if (!j) __assert(lbl_806D8C18, 0x25d, lbl_806D8C20);
    unsigned char result = 0;
    if (!(j->flags & 0x800000) && (j->flags & 0x40)) result = 1;
    return result;
}
static inline void SetupMatrix(HSD_JObj *j) {
    if (!j) return;
    if (MatrixIsDirty(j)) HSD_JObjSetupMatrixSub(j);
}
static inline float (*GetMatrix(HSD_JObj *j))[4] {
    if (!j) __assert(lbl_806D8C18, 0x47c, lbl_806D8C20);
    SetupMatrix(j);
    return j->mtx;
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !MatrixIsDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
static inline void SetPosition(HSD_JObj *j, const Vec3f *v) {
    if (!j) __assert(lbl_806D8C18, 0x3a9, lbl_806D8C20);
    j->translate = *v;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleX(HSD_JObj *j, float f) {
    if (!j) __assert(lbl_806D8C18, 0x325, lbl_806D8C20);
    ((float *)j)[0x2c/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleY(HSD_JObj *j, float f) {
    if (!j) __assert(lbl_806D8C18, 0x333, lbl_806D8C20);
    ((float *)j)[0x30/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetScaleZ(HSD_JObj *j, float f) {
    if (!j) __assert(lbl_806D8C18, 0x341, lbl_806D8C20);
    ((float *)j)[0x34/4] = f;
    if (!(j->flags & 0x2000000)) Dirty(j);
}
static inline void SetRotationZ(HSD_JObj *j, float f) {
    if (!j) __assert(lbl_806D8C18, 0x2cc, lbl_806D8C20);
    if (j->flags & 0x20000) __assert(lbl_806D8C18, 0x2cd, EffectFA_Draw_rodata_8036E054);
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
        if (p->joint && !(p->x <= lbl_806D8C28)) {
            float alphaFactor = self->alpha;
            float partAlpha = lbl_806D8C2C * p->x;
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
