#include "game/types/reg_args.h"
#include "../src/game/mapeffect/mapfx16a_private.h"
#include "game/types/clDKRain.h"

#pragma readonly_strings on

/* This TU owns its rodata pool (0x8036CF68..0x8036D540): the ctor reaches it
 * through the section anchor, which puts the pool lis ahead of the vtable
 * stores. */
extern "C" {
#include "game/speed_curves.h"
extern const ZoneSrc kDKRainZones[6] = {
    {{{-4945.345f, 292.07117f, -2679.008f}, {-4644.5933f, 292.07117f, -3423.3953f}, {-2331.0068f, 292.07117f, -2488.6455f}, {-2631.7588f, 292.07117f, -1744.2585f}}, 4, 0.0f, 0.0f},
    {{{-5272.824f, 292.07117f, -1868.464f}, {-4934.612f, 292.07117f, -2705.5693f}, {-2785.778f, 292.07117f, -1837.3843f}, {-3123.9912f, 292.07117f, -1000.2788f}}, 4, 0.0f, 0.0f},
    {{{-2198.0f, 0.0f, -1200.0f}, {-1913.0f, 0.0f, -1084.0f}, {-2028.0f, 0.0f, -800.0f}, {-2313.0f, 0.0f, -915.0f}}, 0, 0.0f, 0.0f},
    {{{-727.0f, 0.0f, -1266.0f}, {-362.0f, 0.0f, -1119.0f}, {-570.0f, 0.0f, -605.0f}, {-935.0f, 0.0f, -752.0f}}, 0, 0.0f, 0.0f},
    {{{-795.0f, 0.0f, -644.0f}, {453.6f, 0.0f, -139.2f}, {243.6f, 0.0f, 379.8f}, {-1005.0f, 0.0f, -125.0f}}, 1, -5.0f, 0.0f},
    {{{453.6f, 0.0f, -139.2f}, {767.0f, 0.0f, -13.0f}, {557.0f, 0.0f, 506.0f}, {243.6f, 0.0f, 379.8f}}, 0, 0.0f, 0.0f},
};
}

extern "C" {
#ifdef __MWERKS__
extern void Object_SetColorAlphaOnly(void *, int);
#else /* the definition's order (src/game/Object_Color.c) */
extern void Object_SetColorAlphaOnly(void *, float a, int);
#endif
extern void Object_RenderJObjTree(void *, int);
extern void RainScreen_Draw(RainScreen *);
extern unsigned char SoundMgr_IsActive(int);
extern unsigned char SoundMgr_PlaySE(int);
extern void SoundMgr_SetVolume(int, int);
extern void *CObj_GetLineBufferPtr(void *);
extern void RainScreen_Update(RainScreen *, void *, float *);
extern void JObjTree_TranslateTObjs(void *, float, float);
extern void SoundMgr_Stop(int);
extern void Object_DtorWithGXSync(void *, int);
extern void MemoryManager_TimedFree(void *);

}

static inline DObj16A *NextDObj(DObj16A *d) { return d ? d->next : 0; }
clDKRain::clDKRain() {
    DebugPrintf(" CreateMapEffect : clDKRain\n");
    model = new RainScreen;
    model->visible = 1;
    zone = new ZoneVolume(kDKRainZones, 6);
    hit = 1;
    archive = 0;
    alpha = 0.0f;
    if (g_longRoundFlag == 1) {
        archive = new clNormal3D("DK_jungle_rain.dat", 1);
        for (DObj16A *d = HSD_JObjGetDObj(Archive_GetRootJObj(archive)); d; d = NextDObj(d)) {
            void *m = d ? d->material : 0;
            if (m) {
                TObj16A *t = HSD_MObjGetTObj(m);
                if (t) { t->s = 2; t->t = 1; }
            }
        }
    }
}

clDKRain::~clDKRain() {
    SoundMgr_Stop(0x3A);
    delete model;
    delete zone;
    if (archive) delete archive;
    DebugPrintf(" DeleteMapEffect : clDKRain\n");
}

void clDKRain::Update() {
    void *cam;
    float *view;
    Vec3f p;

    cam = GetCourseScene3D();
    if (cam) {
        CObj_GetEyePosition(cam, &p);
        view = CObj_GetViewMatrix_Cached(cam);
        p.x = 30.0f * view[2] + p.x;
        p.y = 30.0f * view[6] + p.y;
        p.z = 30.0f * view[10] + p.z;
        hit = zone->Contains(&p);
        if (hit) {
            if (!SoundMgr_IsActive(0x3A)) {
                SoundMgr_PlaySE(0x3A);
            }
            SoundMgr_SetVolume(0x3A, 0x46);
        } else {
            if (!SoundMgr_IsActive(0x3A)) {
                SoundMgr_PlaySE(0x3A);
            }
            SoundMgr_SetVolume(0x3A, 0x64);
            RainScreen_Update(model, CObj_GetLineBufferPtr(cam), view);
        }
    }
    if (archive) {
        if (hit) {
            alpha = 1.0f;
        } else {
            alpha = 0.0f;
        }
        JObjTree_TranslateTObjs(Archive_GetRootJObj((clNormal3D *)archive), 0.0f, -0.1f);
    }
}

void clDKRain::Draw() {
    if (archive && alpha > 0.0f) {
#ifdef __MWERKS__
        Object_SetColorAlphaOnly(archive, 0); /* f1 still holds the alpha just compared */
#else
        Object_SetColorAlphaOnly(archive, alpha, 0);
#endif
        Object_RenderJObjTree(archive, 7);
    }
    if (!hit) {
        RainScreen_Draw(model);
    }
}
