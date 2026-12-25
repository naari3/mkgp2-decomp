/* The fairy map effect. Built with -inline deferred, which emits the
 * functions in reverse source order (target: draw, update, destructor,
 * constructor). */
#include "game/miyazakishare/DListUtil.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
#include "game/EffectFA_private.h"

/* The model and joint the effects share, and how many effects use them. */
extern "C" {
clNormal3D *g_mapEffectFASharedModel;
HSD_JObj *g_mapEffectFASharedJoint;
int g_mapEffectFARefCount;
}
/* --- owned .rodata 0x8036D960..0x8036DD8C (tools/own_data.py) --- */
extern "C" const char EffectFA_Ctor_rodata_8036D960[1020] = { 63, -128, 0, 0, 63, 51, 51, 51, 63, 102, 102, 102, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -123, 85, 86, 68, 122, 0, 0, 66, -123, 85, 86, 68, -6, 0, 0, 66, -123, 85, 86, 69, 59, -128, 0, 66, -123, 85, 86, 69, 122, 0, 0, 66, -123, 85, 86, 69, -100, 64, 0, 66, -123, 85, 86, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85, 0, 0, 0, 0, 0, 0, 0, 0, 67, -6, 0, 0, 66, -90, -86, -85, 68, 122, 0, 0, 66, -90, -86, -85, 68, -6, 0, 0, 66, -90, -86, -85, 69, 59, -128, 0, 66, -90, -86, -85, 69, 122, 0, 0, 66, -90, -86, -85, 69, -100, 64, 0, 66, -90, -86, -85 };
extern "C" const char *g_magicEffectFiles[3] = { "magic_stick.dat", "magic_pink.dat", "magic_white.dat" };
extern "C" clNormal3D *g_mapEffectFAModels[3] = { 0, 0, 0 };
/* Animation keys of the magic effects: type 0 waits, 1 tweens to (x, scale, y)
 * over duration frames, 2 ends. */
/* EffectKey::type: hidden for the key's duration, moving towards the next
 * key, or the end of the animation. */
enum EffectKeyType {
    EFFKEY_HIDE = 0,
    EFFKEY_LERP = 1,
    EFFKEY_END = 2
};
struct EffectKey {
    int type; /* EffectKeyType */
    float duration, x, scale, y;
};
extern "C" {
const EffectKey g_magicStickKeys[3] = {
    { EFFKEY_LERP, 46.0f, 1.0f, 0.5f, 0.0f },
    { EFFKEY_LERP, 14.0f, 1.0f, 0.5f, 0.0f },
    { EFFKEY_END, 0.0f, 1.0f, 1.5f, 0.0f }
};
const EffectKey g_magicPinkInazumaKeys[5] = {
    { EFFKEY_HIDE, 50.0f, 0.0f, 0.0f, 0.0f },
    { EFFKEY_LERP, 4.0f, 1.0f, 0.3f, 0.0f },
    { EFFKEY_LERP, 10.0f, 1.0f, 1.5f, 0.18430677f },
    { EFFKEY_LERP, 3.0f, 1.0f, 2.8f, 0.6447246f },
    { EFFKEY_END, 0.0f, 0.0f, 3.0f, 0.7853982f }
};
const EffectKey g_magicPinkObiKeys[5] = {
    { EFFKEY_HIDE, 46.0f, 0.0f, 0.0f, 0.0f },
    { EFFKEY_LERP, 4.0f, 1.0f, 0.3f, 0.0f },
    { EFFKEY_LERP, 13.0f, 1.0f, 1.5f, 0.0f },
    { EFFKEY_LERP, 3.0f, 1.0f, 0.3f, 0.0f },
    { EFFKEY_END, 0.0f, 0.0f, 3.0f, 0.0f }
};
const EffectKey g_magicGreenKeys[4] = {
    { EFFKEY_HIDE, 49.0f, 0.0f, 0.0f, 0.0f },
    { EFFKEY_LERP, 11.0f, 1.0f, 0.2f, 0.0f },
    { EFFKEY_LERP, 3.0f, 1.0f, 2.8f, 0.0f },
    { EFFKEY_END, 0.0f, 0.0f, 3.0f, 0.0f }
};
const EffectKey g_magicWhiteKeys[4] = {
    { EFFKEY_HIDE, 47.0f, 0.0f, 0.0f, 0.0f },
    { EFFKEY_LERP, 11.0f, 1.0f, 0.2f, 0.0f },
    { EFFKEY_LERP, 3.0f, 1.0f, 2.8f, 0.0f },
    { EFFKEY_END, 0.0f, 1.0f, 1.5f, 0.0f }
};
const EffectKey g_magicWhiteFadeKeys[4] = {
    { EFFKEY_HIDE, 50.0f, 0.0f, 0.0f, 0.0f },
    { EFFKEY_LERP, 11.0f, 1.0f, 0.2f, 0.0f },
    { EFFKEY_LERP, 3.0f, 1.0f, 2.8f, 0.0f },
    { EFFKEY_END, 0.0f, 1.0f, 1.5f, 0.0f }
};
const MapEffectDef g_magicEffectDefs[6] = {
    { 0, "ef_magic_magic_stick_joint", (void *)g_magicStickKeys },
    { 1, "ef_magic_pink_inazuma_joint", (void *)g_magicPinkInazumaKeys },
    { 1, "ef_magic_pink_obi_joint", (void *)g_magicPinkObiKeys },
    { 2, "ef_magic_green_joint", (void *)g_magicGreenKeys },
    { 2, "ef_magic_white_joint", (void *)g_magicWhiteKeys },
    { 2, "ef_magic_white_joint", (void *)g_magicWhiteFadeKeys }
};
}
static inline void InitModels() {
    for (int i = 0; i < 3; i++) {
        g_mapEffectFAModels[i] = new clNormal3D(g_magicEffectFiles[i], 0);
        HSD_JObjSetFlagsAll(Archive_GetRootJObj(g_mapEffectFAModels[i]), JOBJ_BILLBOARD);
        JObjTree_SetMObjBuffers(Archive_GetRootJObj(g_mapEffectFAModels[i]), g_mobjBufferMode1);
    }
}

MapEffectFA::MapEffectFA() {
    if (g_mapEffectFARefCount == 0) {
        g_mapEffectFASharedModel = new clNormal3D("KPC_kameck.dat", 1);
        clNormal3D_SetAnimLoop(g_mapEffectFASharedModel, 0.0f, 0, 1.0f, 0.0f, 0.0f);
        g_mapEffectFASharedJoint = ResolveJointByName(g_mapEffectFASharedModel, "KPC_chara_stick_null_joint");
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
    state = STATE_IDLE;
    phase = 0.0f;
    yaw = 0.0f;
    int i;
    const MapEffectDef *defs = g_magicEffectDefs;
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
#include "game/clNormal3D.h"
#include "game/MemoryManager_Alloc.h"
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
#include "game/clGame.h"
/* byte result, as this file reads it (see mapeffect/WeatherSystem.h) */
unsigned char SoundMgr_PlaySE(int);

void MapEffectFA::Update() {
    if (g_mapEffectFASharedModel == 0) return;
    switch (this->state) {
    case STATE_IDLE:
        if (!this->active) return;
        this->state = STATE_APPEAR;
        this->phase = 0.0f;
        this->timer = 0.0f;
        this->alpha = 0.0f;
        break;
    case STATE_APPEAR:
        this->timer += 1.0f;
        this->alpha = LUT_Sin12Bit(3.0f * this->timer);
        this->phase = 80.0f * this->alpha;
        if (this->timer >= 30.0f) {
            this->state = STATE_CAST;
            this->phase = 161.0f;
            this->alpha = 1.0f;
            for (int i = 0; i < 6; i++) {
                this->parts[i].frame = 0;
            }
        }
        break;
    case STATE_LOOP:
        this->phase += 1.0f;
        if (this->phase > 160.0f) this->phase = 81.0f;
        break;
    case STATE_CAST:
        this->phase += 1.0f;
        if (this->phase <= 240.0f) {
            if (this->active && this->phase >= 210.0f) {
                this->released = 1;
                this->active = 0;
            }
        } else {
            this->state = STATE_FADE_OUT;
            this->phase = 241.0f;
        }
        break;
    case STATE_FADE_OUT:
        this->phase += 1.0f;
        this->alpha = 1.0f - LUT_Sin12Bit(1.8367347f * (this->phase - 241.0f));
        if (this->phase > 290.0f) {
            this->state = STATE_IDLE;
            this->alpha = 0.0f;
        }
        break;
    }
    clCamera *scene = GetCourseScene3D();
    Vec3f delta = {0.0f, 0.0f, 0.0f};
    if (scene) {
        Vec3f camera;
        CObj_GetEyePosition(scene, &camera);
        Vec3_Subtract(&camera, &this->position, &delta);
        this->yaw = atan2(delta.x, delta.z);
    }
    if (this->state == STATE_CAST && this->phase > 30.0f && !this->soundPlayed) {
        if (delta.x * delta.x + delta.z * delta.z <= 1280000.0f) {
            if (SoundMgr_PlaySE(0x35)) this->soundPlayed = 1;
        }
    }
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &this->parts[i];
        if (p->frame >= 0) {
            for (;;) {
                EffectKey *k = (EffectKey *)g_magicEffectDefs[i].animation + p->frame;
                if (k->type == EFFKEY_END) {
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
                if (k->type == EFFKEY_LERP) {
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
                p->x = 0.1f * LUT_Sin12Bit(45.0f * this->phase) + 0.9f;
                p->scale = 0.5f;
            } else {
                p->x = 0.0f;
            }
        }
    }
}
}

extern "C" {
#include "sysdolphin/baselib/jobj.h"
}
#include "game/JObjInline.h"

static inline void SetupMatrix(HSD_JObj *j) {
    if (!j) return;
    if (HSD_JObjMtxIsDirty(j)) HSD_JObjSetupMatrixSub(j);
}
static inline void Dirty(HSD_JObj *j) {
    if (j && !HSD_JObjMtxIsDirty(j)) HSD_JObjSetMtxDirtySub(j);
}
void MapEffectFA::Draw() {
    if (this->state == STATE_IDLE) return;
    Object_SetJObjPositionVec(g_mapEffectFASharedModel, &this->position);
    Object_SetJObjRotationY(g_mapEffectFASharedModel, this->yaw);
    Object_SetJObjScaleXYZ(g_mapEffectFASharedModel, this->radius, this->radius, this->radius);
    Object_SetColorAlphaOnly(g_mapEffectFASharedModel, this->alpha, 0);
    g_mapEffectFASharedModel->SetAnimFrame(this->phase);
    clNormal3D_Exec(g_mapEffectFASharedModel);
    Object_RenderJObjTree(g_mapEffectFASharedModel, 7);
    float (*matrix)[4] = HSD_JObjGetMtxPtr(g_mapEffectFASharedJoint);
    Vec3f position;
    Mtx_GetTranslation(&position, matrix);
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &this->parts[i];
        if (p->joint && !(p->x <= 0.0f)) {
            float alphaFactor = this->alpha;
            float partAlpha = 255.0f * p->x;
            int alpha = partAlpha * alphaFactor;
            float scale = this->radius * p->scale;
            HSD_JObjSetTranslate(p->joint, &position);
            HSD_JObjSetScaleX(p->joint, scale);
            HSD_JObjSetScaleY(p->joint, scale);
            HSD_JObjSetScaleZ(p->joint, scale);
            HSD_JObjSetRotationZ(p->joint, p->y);
            JObjTree_SetAdjustColorAlpha(p->joint, alpha);
            HSD_JObjDispAll(p->joint, 0, 7, 0);
        }
    }
}
