/* MapEffectFA (0x8016F158..0x8016FC14): Kamek (KPC_kameck.dat, shared by
 * all of them) appearing by the Bowser cup's track and casting a spell
 * (magic_stick, magic_pink, magic_white). clKPTrap gives one to each of its
 * walls. Built with -inline deferred, which emits the functions in reverse
 * source order (target: draw, update, destructor, constructor). */
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/SoundIds.h"
#include "game/types/clCamera.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
#include "game/types/math_fns.h"
#include "game/speed_curves.h"
#include "game/clNormal3D.h"
#include "game/types/operator_new.h"
#include "game/clGame.h"
#include "game/RaceSound.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/JObjInline.h"
#include "game/mapobject/mapobject.h"
#include "game/types/MapEffectFA.h"
#include "game/types/MapEffectDef.h"

/* MapEffectFA.cpp's data (the Kamek model shared by all of them, the spell
 * models and their files) and what the unit includes. */

extern "C" {
extern int g_mapEffectFARefCount;
extern clNormal3D *g_mapEffectFASharedModel;
extern HSD_JObj *g_mapEffectFASharedJoint;
extern clNormal3D *g_mapEffectFAModels[3];
extern const char *g_magicEffectFiles[3];
}

/* The model and joint the effects share, and how many effects use them. */
extern "C" {
clNormal3D *g_mapEffectFASharedModel;
HSD_JObj *g_mapEffectFASharedJoint;
int g_mapEffectFARefCount;
}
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
    float duration, opacity, scale, spin; /* spin: the turn about z */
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
    { EFFKEY_END, 0.0f, 0.0f, 3.0f, MTXDegToRad(45.0f) }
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
static void InitModels() {
    for (int i = 0; i < 3; i++) {
        g_mapEffectFAModels[i] = new clNormal3D(g_magicEffectFiles[i], 0);
        HSD_JObjSetFlagsAll(g_mapEffectFAModels[i]->GetRootJObj(), JOBJ_BILLBOARD);
        JObjTree_SetMObjBuffers(g_mapEffectFAModels[i]->GetRootJObj(), g_mobjBufferMode1);
    }
}

MapEffectFA::MapEffectFA() {
    if (g_mapEffectFARefCount == 0) {
        g_mapEffectFASharedModel = new clNormal3D("KPC_kameck.dat", 1);
        g_mapEffectFASharedModel->SetAnimLoop();
        g_mapEffectFASharedJoint = g_mapEffectFASharedModel->ResolveJointByName("KPC_chara_stick_null_joint");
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
    const MapEffectDef *defs = g_magicEffectDefs;
    for (int i = 0; i < 6; i++) {
        parts[i].joint = g_mapEffectFAModels[defs[i].model]->ResolveJointByName(defs[i].joint);
        parts[i].frame = -1;
        parts[i].time = 0.0f;
        parts[i].opacity = 0.0f;
        parts[i].scale = 1.0f;
        parts[i].spin = 0.0f;
    }
    soundPlayed = 0;
}

/* Frees the shared model and the three effect models. */
static void Release(void) {
    if (g_mapEffectFASharedModel != 0) {
        delete g_mapEffectFASharedModel;
        g_mapEffectFASharedModel = 0;
    }
    for (int i = 0; i < 3; i++) {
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

/* Kamek fades in over 30 frames once active, casts (phase 161 to 240,
 * setting released at 210) and fades out over 50 frames, always turned
 * toward the camera. Sound 0x35 plays once during the cast when the
 * camera is within about 1130 units. The six spell parts play their key
 * lists; after its list the first part bobs with the phase. */
void MapEffectFA::Update() {
    if (g_mapEffectFASharedModel == 0) {
        return;
    }
    switch (state) {
    case STATE_IDLE:
        if (!active) {
            return;
        }
        state = STATE_APPEAR;
        phase = 0.0f;
        timer = 0.0f;
        alpha = 0.0f;
        break;
    case STATE_APPEAR:
        timer += 1.0f;
        alpha = LUT_Sin12Bit(3.0f * timer);
        phase = 80.0f * alpha;
        if (timer >= 30.0f) {
            state = STATE_CAST;
            phase = 161.0f;
            alpha = 1.0f;
            for (int i = 0; i < 6; i++) {
                parts[i].frame = 0;
            }
        }
        break;
    case STATE_LOOP:
        phase += 1.0f;
        if (phase > 160.0f) {
            phase = 81.0f;
        }
        break;
    case STATE_CAST:
        phase += 1.0f;
        if (phase <= 240.0f) {
            if (active && phase >= 210.0f) {
                released = 1;
                active = 0;
            }
        } else {
            state = STATE_FADE_OUT;
            phase = 241.0f;
        }
        break;
    case STATE_FADE_OUT:
        phase += 1.0f;
        alpha = 1.0f - LUT_Sin12Bit(90.0f / 49.0f * (phase - 241.0f));
        if (phase > 290.0f) {
            state = STATE_IDLE;
            alpha = 0.0f;
        }
        break;
    }
    clCamera *scene = GetCourseScene3D();
    Vec delta = { 0.0f, 0.0f, 0.0f };
    if (scene) {
        Vec camera;
        scene->GetEyePosition(&camera);
        PSVECSubtract(&camera, &position, &delta);
        yaw = atan2f(delta.x, delta.z);
    }
    if (state == STATE_CAST && phase > 30.0f && !soundPlayed) {
        if (delta.x * delta.x + delta.z * delta.z <= 1280000.0f) {
            if (SoundMgr_PlaySE(SE_FA_CAST)) {
                soundPlayed = 1;
            }
        }
    }
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &parts[i];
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
                    p->opacity = t * (next->opacity - k->opacity) + k->opacity;
                    p->scale = t * (next->scale - k->scale) + k->scale;
                    p->spin = t * (next->spin - k->spin) + k->spin;
                } else {
                    p->opacity = 0.0f;
                }
                break;
            }
        }
        if (p->frame < 0) {
            if (i == 0) {
                p->opacity = 0.1f * LUT_Sin12Bit(45.0f * phase) + 0.9f;
                p->scale = 0.5f;
            } else {
                p->opacity = 0.0f;
            }
        }
    }
}

}

/* Draws Kamek's effect at its place, turn, size and alpha, then each of
 * the six spell parts with some opacity at the effect joint, scaled and
 * turned by its key values. */
void MapEffectFA::Draw() {
    if (state == STATE_IDLE) {
        return;
    }
    g_mapEffectFASharedModel->SetJObjPositionVec(&this->position);
    g_mapEffectFASharedModel->SetJObjRotationY(yaw);
    g_mapEffectFASharedModel->SetJObjScaleXYZ(radius, radius, radius);
    g_mapEffectFASharedModel->SetColorAlphaOnly(this->alpha);
    g_mapEffectFASharedModel->SetAnimFrame(phase);
    g_mapEffectFASharedModel->Exec();
    g_mapEffectFASharedModel->RenderJObjTree(7);
    float(*matrix)[4] = HSD_JObjGetMtxPtr(g_mapEffectFASharedJoint);
    Vec position;
    Mtx_GetTranslation(&position, matrix);
    for (int i = 0; i < 6; i++) {
        MapEffectPart *p = &parts[i];
        if (p->joint && !(p->opacity <= 0.0f)) {
            float alphaFactor = this->alpha;
            float partAlpha = 255.0f * p->opacity;
            unsigned char alpha = partAlpha * alphaFactor;
            float scale = radius * p->scale;
            HSD_JObjSetTranslate(p->joint, &position);
            HSD_JObjSetScaleX(p->joint, scale);
            HSD_JObjSetScaleY(p->joint, scale);
            HSD_JObjSetScaleZ(p->joint, scale);
            HSD_JObjSetRotationZ(p->joint, p->spin);
            JObjTree_SetAdjustColorAlpha(p->joint, alpha);
            HSD_JObjDispAll(p->joint, 0, 7, 0);
        }
    }
}
