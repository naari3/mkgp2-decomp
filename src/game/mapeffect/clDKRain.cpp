/* clDKRain (0x8016ACD4..0x8016B0A0): the rain on the DK course. Inside its
 * zones the camera gets the RainScreen streaks and the rain sound; on the
 * long round DK_jungle_rain.dat scrolls down and fades with them. */
#include "game/mapeffect/WeatherSystem.h"
#include "game/types/clCamera.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/RainScreen.h"
#include "game/types/reg_args.h"
#include "../src/game/mapeffect/mapfx16a_private.h"
#include "game/types/clDKRain.h"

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
/* the call as this unit was compiled: two words, not the definition's float */
extern void Object_SetColorAlphaOnly(void *, int);
#else /* the definition's order (src/game/clNormal3D.cpp) */
struct clNormal3D;
extern void Object_SetColorAlphaOnly(struct clNormal3D *obj, float a, void *model);
#endif
/* clNormal3D.cpp's object helpers as this unit calls them (no header declares them) */
extern int Object_RenderJObjTree(struct clNormal3D *self, int mode);
extern void Object_DtorWithGXSync(void *, int);
#include "game/CObjLineBuffer.h"
#include "game/MemoryManager_Alloc.h"

}

static inline DObj16A *NextDObj(DObj16A *d) { return d ? d->next : 0; }
clDKRain::clDKRain() {
    DebugPrintf(" CreateMapEffect : clDKRain\n");
    screen = new RainScreen;
    screen->visible = 1;
    zone = new ZoneVolume(kDKRainZones, 6);
    inZone = 1;
    jungleRain = 0;
    alpha = 0.0f;
    if (g_longRoundFlag == 1) {
        jungleRain = new clNormal3D("DK_jungle_rain.dat", 1);
        for (DObj16A *d = HSD_JObjGetDObj(Object_GetRootJObj(jungleRain)); d; d = NextDObj(d)) {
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
    delete screen;
    delete zone;
    if (jungleRain) delete jungleRain;
    DebugPrintf(" DeleteMapEffect : clDKRain\n");
}

void clDKRain::Update() {
    clCamera *cam;
    float *view;
    Vec p;

    cam = GetCourseScene3D();
    if (cam) {
        cam->GetEyePosition(&p);
        view = cam->GetViewMatrix_Cached()[0];
        p.x = 30.0f * view[2] + p.x;
        p.y = 30.0f * view[6] + p.y;
        p.z = 30.0f * view[10] + p.z;
        inZone = zone->Contains(&p);
        if (inZone) {
            if (!SoundMgr_IsActive(0x3A)) {
                SoundMgr_PlaySE(0x3A);
            }
            SoundMgr_SetVolume(0x3A, 0x46);
        } else {
            if (!SoundMgr_IsActive(0x3A)) {
                SoundMgr_PlaySE(0x3A);
            }
            SoundMgr_SetVolume(0x3A, 0x64);
            screen->Update(CObj_GetFrustum(cam), (float (*)[4])view);
        }
    }
    if (jungleRain) {
        if (inZone) {
            alpha = 1.0f;
        } else {
            alpha = 0.0f;
        }
        JObjTree_TranslateTObjs(Object_GetRootJObj((clNormal3D *)jungleRain), 0.0f, -0.1f);
    }
}

void clDKRain::Draw() {
    if (jungleRain && alpha > 0.0f) {
#ifdef __MWERKS__
        Object_SetColorAlphaOnly(jungleRain, 0); /* f1 still holds the alpha just compared */
#else
        Object_SetColorAlphaOnly(jungleRain, alpha, 0);
#endif
        Object_RenderJObjTree(jungleRain, 7);
    }
    if (!inZone) {
        screen->Draw();
    }
}
