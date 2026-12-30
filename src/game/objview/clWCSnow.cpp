/* clWCSnow (0x80197130..0x80197F24): the falling snow particles, drawn
 * while the camera is inside one of two zones of the Wario cup's course
 * (sSnowZones) and moved with the camera. Deferred function order. */
#include "game/DegToRad.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/clCamera.h"
#include "game/objview/PartRender.h"
#include "game/types/clMapEffectParts.h"
#include "game/types/HSD_RenderMode.h"
#include "game/types/operator_new.h"
#include "game/types/ZoneVolume.h"
#include "game/types/clWCSnow.h"
#include <dolphin/mtx.h>
#include "game/clNormal3D.h"
#include "game/Lerp.h"

/* Flakes in the particles array. */
enum { SNOW_PARTICLES = 50 };
static const ZoneSrc sSnowZones[2] = {
    {{{154.16258f, 0.0f, -3856.4094f}, {2851.6177f, 0.0f, -3856.4097f}, {2851.6174f, 0.0f, -2856.4097f}, {154.16261f, 0.0f, -2856.4094f}}, 0, 0.0f, 0.0f},
    {{{2431.5332f, 0.0f, -3633.7336f}, {3803.7332f, 0.0f, -4088.4663f}, {4258.466f, 0.0f, -2716.2664f}, {2886.2659f, 0.0f, -2261.5337f}}, 0, 0.0f, 0.0f},
};
clWCSnow::clWCSnow() {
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
    model->SetFlags(RENDER_XLU, 0);
    table = new ZoneVolume(sSnowZones, 2);
    particles = new SnowParticle[SNOW_PARTICLES];
    for (int i = 0; i < SNOW_PARTICLES; i++) {
        particles[i].active = 0;
    }
}
clWCSnow::~clWCSnow() {
    delete model;
    delete table;
    delete[] particles;
    DebugPrintf(" DeleteMapEffect : clWCSnow\n");
}

inline SnowParticle *clWCSnow::FindFree() {
    for (int i = 0; i < SNOW_PARTICLES; i++) {
        if (particles[i].active == 0) {
            return &particles[i];
        }
    }
    return 0;
}

inline float clWCSnow::RandomX(float lo, float hi) {
    if (randomX >= 64) {
        randomX = 0;
    }
    return (hi - lo) * g_randTable64[randomX++] + lo;
}

inline float clWCSnow::RandomY(float lo, float hi) {
    if (randomY >= 48) {
        randomY = 0;
    }
    return (hi - lo) * g_randTable48[randomY++] + lo;
}

inline float clWCSnow::RandomDelay(float lo, float hi) {
    if (randomDelay >= 64) {
        randomDelay = 0;
    }
    return (hi - lo) * g_randTable64[randomDelay++] + lo;
}

inline float clWCSnow::RandomParam(float lo, float hi) {
    if (randomParam >= 48) {
        randomParam = 0;
    }
    return (hi - lo) * g_randTable48[randomParam++] + lo;
}

/* A flake lives in screen space: x (0-1, wrapping) sways on a sine, y
 * falls at its speed, and its depth (-65 to -3) moves with the camera's
 * forward motion. It is invisible within 5 of either end of the depth
 * range and fades over the next 5; past an end it wraps to the other end
 * while snowing and dies otherwise. It also dies below the screen. */
inline void clWCSnow::UpdateParticle(SnowParticle *particle, float motion) {
    particle->angle += particle->angularSpeed;
    if (motion > 0.0f) {
        particle->depth += motion;
    }
    float speed = particle->speed;
    particle->x += particle->amplitude * LUT_SinDeg(particle->angle);
    if (particle->x < 0.0f) {
        particle->x += 1.0f;
    }
    if (particle->x > 1.0f) {
        particle->x -= 1.0f;
    }
    particle->y += speed;
    if (particle->depth < -65.0f) {
        if (enabled) {
            particle->depth = -3.0f;
            particle->alpha = 0.0f;
        } else {
            particle->active = 0;
        }
    } else if (particle->depth > -3.0f) {
        if (enabled) {
            particle->depth = -65.0f;
            particle->alpha = 0.0f;
        } else {
            particle->active = 0;
        }
    } else if (particle->depth < -60.0f || particle->depth > -5.0f) {
        particle->alpha = 0.0f;
    } else if (particle->depth < -55.0f) {
        particle->alpha = 1.0f - -0.2f * (particle->depth - -55.0f);
    } else if (particle->depth > -10.0f) {
        particle->alpha = 1.0f - -0.2f * (-10.0f - particle->depth);
    } else {
        particle->alpha = 1.0f;
    }
    if (particle->y > 1.0f) {
        particle->active = 0;
    }
}

/* A new flake is transparent; its fall, swing and turn are random. */
inline void clWCSnow::StartParticle(SnowParticle *p) {
    p->alpha = 0.0f;
    p->speed = RandomParam(0.003f, 0.008f);
    p->amplitude = RandomParam(0.001f, 0.003f);
    p->angle = RandomParam(0.0f, 360.0f);
    p->angularSpeed = RandomParam(4.0f, 8.0f);
}

/* Follows the camera: snow is on while the last frame's eye position is
 * inside a zone. Turning on scatters 25 flakes over the screen; after that
 * one flake starts at the top every 3-7 frames. The camera's forward motion
 * (along its view) is passed to each flake, scaled by 0.05 inside a zone
 * and 0.3 outside. */
void clWCSnow::Update() {
    int i;
    float motion = 0.0f;
    unsigned char wasEnabled = enabled;
    clCamera *scene = GetCourseScene3D();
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
        oldPosition = position;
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
        SnowParticle *p;
        if (!wasEnabled) {
            randomX = 0;
            randomY = 0;
            randomParam = 0;
            randomDelay = 0;
            for (i = 0; i < 25; i++) {
                p = FindFree();
                if (p == 0) {
                    break;
                }
                p->active = 1;
                p->x = RandomX(0.0f, 1.0f);
                p->y = RandomY(0.0f, 1.0f);
                p->depth = RandomParam(-65.0f, -60.0f);
                StartParticle(p);
            }
            delay = 0;
        } else if (delay != 0) {
            delay--;
        } else {
            p = FindFree();
            if (p != 0) {
                p->active = 1;
                p->x = RandomX(0.0f, 1.0f);
                p->y = 0.0f;
                p->depth = RandomParam(-60.0f, -10.0f);
                StartParticle(p);
                delay = (int)RandomDelay(3.0f, 7.0f);
            }
        }
    }
    for (i = 0; i < SNOW_PARTICLES; i++) {
        if (particles[i].active) {
            UpdateParticle(&particles[i], motion);
        }
    }
}

/* Draws each live snowflake: its x and y (0..1 across the screen) and
 * depth give a point in the view frustum, which the inverse view matrix
 * puts in the world; the flake is drawn there at a tenth of the model's
 * size, facing the camera, with its own alpha. */
void clWCSnow::Draw() {
    SnowParticle *p;
    clCamera *scene;
    int i;
    float(*view)[4];
    float width;
    scene = GetCourseScene3D();
    if (scene != 0) {
        view = scene->GetInvViewMatrix();
        float angle;
        float aspect;
        scene->GetPerspective(&angle, &aspect);
        float height = tan(0.5f * (MTXDegToRad(angle)));
        width = height * aspect;
        GXChannel ch(model->GetRootJObj(), HSD_JObjGetDObj(model->GetRootJObj()), RENDER_XLU, 1);
        for (i = 0; i < SNOW_PARTICLES; i++) {
            p = &particles[i];
            if (p->active != 0 && p->alpha != 0.0f) {
                Mtx m;
                Vec pos;
                float y = -p->depth * height;
                float x = p->depth * width;
                pos.x = Lerp(x, -x, p->x);
                pos.y = Lerp(y, -y, p->y);
                pos.z = p->depth;
                PSMTXMultVec(view, &pos, &pos);
                PSMTXScale(m, 0.1f, 0.1f, 0.1f);
                PSMTXConcat(m, view, m);
                float px = pos.x;
                float py = pos.y;
                float z = pos.z;
                m[0][3] = px;
                m[1][3] = py;
                m[2][3] = z;
                model->SetColorAlphaOnly(p->alpha);
                ch.PushTransform(m);
            }
        }
    }
}
