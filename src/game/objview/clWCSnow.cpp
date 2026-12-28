/* clWCSnow (0x80197130..0x80197F24): the falling snow particles, drawn
 * while the camera is inside one of two zones of the Wario cup's course
 * (sSnowZones) and moved with the camera. Deferred function order. */
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/Scene3D.h"
#include "game/objview/part_render_private.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/ZoneVolume.h"
#include "game/types/clWCSnow.h"
extern "C" {
#include "game/types/mtx_fns.h"
#include "game/clNormal3D.h"
#include "game/MemoryManager_Alloc.h"
}
static const ZoneSrc sSnowZones[2] = {
    {{{154.16258f, 0.0f, -3856.4094f}, {2851.6177f, 0.0f, -3856.4097f}, {2851.6174f, 0.0f, -2856.4097f}, {154.16261f, 0.0f, -2856.4094f}}, 0, 0.0f, 0.0f},
    {{{2431.5332f, 0.0f, -3633.7336f}, {3803.7332f, 0.0f, -4088.4663f}, {4258.466f, 0.0f, -2716.2664f}, {2886.2659f, 0.0f, -2261.5337f}}, 0, 0.0f, 0.0f},
};
clWCSnow::clWCSnow() {
    int i;
    DebugPrintf(" CreateMapEffect : clWCSnow\n");
    model = 0;
    table = 0;
    particles = 0;
    delay = 0;
    reset = 1;
    enabled = 0;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    randomX = 0;
    randomY = 0;
    randomParam = 0;
    randomDelay = 0;
    model = new clNormal3D("ef_snow.dat", 1);
    model->SetFlags(0x40000000, 0);
    table = new ZoneVolume(sSnowZones, 2);
    particles = (SnowParticle *)AllocArray(50 * sizeof(SnowParticle));
    for (i = 0; i < 50; i++) {
        particles[i].active = 0;
    }
}
clWCSnow::~clWCSnow() {
    delete model;
    delete table;
    MemoryManager_Free(particles);
    DebugPrintf(" DeleteMapEffect : clWCSnow\n");
}
static inline SnowParticle *FindFree(clWCSnow *o) {
    int i;
    for (i = 0; i < 50; i++) {
        if (o->particles[i].active == 0) {
            return &o->particles[i];
        }
    }
    return 0;
}
static inline float RandomX(clWCSnow *o, float lo, float hi) {
    if (o->randomX >= 64) {
        o->randomX = 0;
    }
    return (hi - lo) * g_randTable64[o->randomX++] + lo;
}
static inline float RandomY(clWCSnow *o, float lo, float hi) {
    if (o->randomY >= 48) {
        o->randomY = 0;
    }
    return (hi - lo) * g_randTable48[o->randomY++] + lo;
}
static inline float RandomDelay(clWCSnow *o, float lo, float hi) {
    if (o->randomDelay >= 64) {
        o->randomDelay = 0;
    }
    return (hi - lo) * g_randTable64[o->randomDelay++] + lo;
}
static inline float RandomParam(clWCSnow *o, float lo, float hi) {
    if (o->randomParam >= 48) {
        o->randomParam = 0;
    }
    return (hi - lo) * g_randTable48[o->randomParam++] + lo;
}

/* fakematch (byte offset): the flakes are walked by a byte offset kept
 * beside the index.
 * natural: `p = &particles[i]` in a loop of Update itself, which is one
 * instruction off (docs/thread_tips.md, "An array walked by an offset that is
 * copied from the index"). */
static inline void UpdateParticles(clWCSnow *o, float motion) {
    {
        int j;
        SnowParticle *q;
        int offset;
        for (j = 0, offset = 0; j < 50; offset += sizeof(SnowParticle), j++) {
            q = (SnowParticle *)((char *)o->particles + offset);
            if (q->active) {
                float speed;
                q->angle += q->angularSpeed;
                if (motion > 0.0f) {
                    q->depth += motion;
                }
                speed = q->speed;
                q->x = q->amplitude * LUT_Sin12Bit(q->angle) + q->x;
                if (q->x < 0.0f) {
                    q->x += 1.0f;
                }
                if (q->x > 1.0f) {
                    q->x -= 1.0f;
                }
                q->y += speed;
                if (q->depth < -65.0f) {
                    if (o->enabled) {
                        q->depth = -3.0f;
                        q->alpha = 0.0f;
                    } else {
                        q->active = 0;
                    }
                } else if (q->depth > -3.0f) {
                    if (o->enabled) {
                        q->depth = -65.0f;
                        q->alpha = 0.0f;
                    } else {
                        q->active = 0;
                    }
                } else if (q->depth < -60.0f || q->depth > -5.0f) {
                    q->alpha = 0.0f;
                } else if (q->depth < -55.0f) {
                    q->alpha = 1.0f - -0.2f * (q->depth - -55.0f);
                } else if (q->depth > -10.0f) {
                    q->alpha = 1.0f - -0.2f * (-10.0f - q->depth);
                } else {
                    q->alpha = 1.0f;
                }
                if (q->y > 1.0f) {
                    q->active = 0;
                }
            }
        }
    }
}

void clWCSnow::Update() {
    int i;
    SnowParticle *p;
    unsigned char wasEnabled;
    clCamera *scene;
    float motion = 0.0f;
    wasEnabled = enabled;
    scene = GetCourseScene3D();
    if (scene == 0) {
        return;
    }
    if (reset) {
        scene->GetEyePosition(&position);
        reset = 0;
    } else {
        Vec oldPosition;
        Vec eye;
        Vec delta;
        Vec direction;
        enabled = table->Contains(&position);
        oldPosition.x = position.x;
        oldPosition.y = position.y;
        oldPosition.z = position.z;
        scene->GetEyePosition(&position);
        scene->GetInterest(&eye);
        PSVECSubtract(&position, &oldPosition, &delta);
        PSVECSubtract(&eye, &position, &direction);
        if (delta.x != 0.0f || delta.y != 0.0f || delta.z != 0.0f) {
            PSVECNormalize(&direction, &direction);
            motion = PSVECDotProduct(&delta, &direction);
            if (motion > 0.0f) {
                if (enabled) {
                    motion *= 0.05f;
                } else {
                    motion *= 0.3f;
                }
            }
        }
    }
    if (enabled) {
        if (!wasEnabled) {
            randomX = 0;
            randomY = 0;
            randomParam = 0;
            randomDelay = 0;
            for (i = 0; i < 25; i++) {
                p = FindFree(this);
                if (p == 0) {
                    break;
                }
                p->active = 1;
                p->x = RandomX(this, 0.0f, 1.0f);
                p->y = RandomY(this, 0.0f, 1.0f);
                p->depth = RandomParam(this, -65.0f, -60.0f);
                p->alpha = 0.0f;
                p->speed = RandomParam(this, 0.003f, 0.008f);
                p->amplitude = RandomParam(this, 0.001f, 0.003f);
                p->angle = RandomParam(this, 0.0f, 360.0f);
                p->angularSpeed = RandomParam(this, 4.0f, 8.0f);
            }
            delay = 0;
        } else if (delay != 0) {
            delay--;
        } else {
            p = FindFree(this);
            if (p != 0) {
                p->active = 1;
                p->x = RandomX(this, 0.0f, 1.0f);
                p->y = 0.0f;
                p->depth = RandomParam(this, -60.0f, -10.0f);
                p->alpha = 0.0f;
                p->speed = RandomParam(this, 0.003f, 0.008f);
                p->amplitude = RandomParam(this, 0.001f, 0.003f);
                p->angle = RandomParam(this, 0.0f, 360.0f);
                p->angularSpeed = RandomParam(this, 4.0f, 8.0f);
                delay = (int)RandomDelay(this, 3.0f, 7.0f);
            }
        }
    }
    UpdateParticles(this, motion);
}
void clWCSnow::Draw() {
    SnowParticle *p;
    clCamera *scene;
    int i;
    float(*view)[4];
    float width;
    float height;
    scene = GetCourseScene3D();
    if (scene != 0) {
        view = scene->GetProjMatrix_Cached();
        float angle;
        float aspect;
        Vec pos;
        scene->GetPerspective(&angle, &aspect);
        height = tan(0.5f * (0.01745329238474369f * angle));
        width = height * aspect;
        GXChannel ch(model->GetRootJObj(), HSD_JObjGetDObj(model->GetRootJObj()), 0x40000000, 1);
        Mtx m;
        for (i = 0; i < 50; i++) {
            p = &particles[i];
            if (p->active != 0 && 0.0f != p->alpha) {
                float y = -p->depth * height;
                float x = p->depth * width;
                pos.x = p->x * (-x - x) + x;
                pos.y = p->y * (-y - y) + y;
                pos.z = p->depth;
                PSMTXMultVec(view, &pos, &pos);
                PSMTXScale(m, 0.1f, 0.1f, 0.1f);
                PSMTXConcat(m, view, m);
                float z, py, px;
                px = pos.x;
                py = pos.y;
                z = pos.z;
                m[0][3] = px;
                m[1][3] = py;
                m[2][3] = z;
                model->SetColorAlphaOnly(p->alpha, 0);
                ch.PushTransform(m);
            }
        }
    }
}
