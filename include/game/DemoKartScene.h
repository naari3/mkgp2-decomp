#ifndef GAME_DEMOKARTSCENE_H
#define GAME_DEMOKARTSCENE_H

#include "sound/SoundChannels.h"
#include "sysdolphin/baselib/state.h"
#include "game/clDrawManager.h"
#include "game/clRom.h"
#include "game/ClRomTable_PurgeAll.h"
#include "game/SceneFog.h"
#include "game/Scene3D.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include <dolphin/mtx.h>
#include "game/clNormal3D.h"
#include "game/types/KartDriver.h"
#include "game/types/KartVisual.h"
#include "game/clGame.h"
#include "game/types/teSingleton.h"
#include "game/types/InputPlayer.h"
#include "game/DrawEffectPoolFns.h"
#include "game/InputMgr.h"
#include "sysdolphin/baselib/jobj.h"
#include "game/ItemObjectManager.h"
#include "game/SceneDrawList.h"
#include "game/types/SceneLightSlot.h"
#include "game/TransparentDraw.h"
#include "game/BootDispatcher.h"

/*
 * Kart demo scenes (0x8020F44C..0x80210A50): a course scene, a kart driver
 * with its tornado effect and some extra models, run for a fixed time with
 * a fade in / fade out.
 *
 *   DemoRoot = clJobRunner
 *     DemoBase (vtable __vt__11clCGameDemo, inline)
 */

extern "C++" {
}

/* The course camera: clACamera. */
#include "game/types/clACamera.h"

/* The demo's kart: a KartDriver built at the display buffer in use. */
struct DemoDriver : KartDriver {
    DemoDriver(int character, Mtx matrix) : KartDriver(GetDisplayBufferIndex(), character, matrix, 0, 0, 0) {}
};

struct DemoRoot {
    DemoRoot();
    virtual int Update();
    virtual void Draw();
    virtual ~DemoRoot();
};

struct DemoBase : DemoRoot {
    DemoBase() {}
    virtual ~DemoBase() {}
    virtual void _keyB();
};

class clDrawManager;

extern "C" {
struct InputManager;
struct KartVisual;
}

static inline float DemoClamp(float v, float lo, float hi) {
    if (v < lo) {
        return lo;
    }
    if (v > hi) {
        return hi;
    }
    return v;
}

/* The managers a demo scene starts from: no resource loading in
 * progress, the draw manager, empty scene light slots, the ROM table's
 * paths cleared, and empty item object and effect slot managers. */
static inline void DemoScene_InitManagers(void)
{
    SetResourceLoadingFlag(0);
    DrawManager_GetOrCreate();
    SceneLights_Init();
    ClRomTable_ClearPaths();
    ItemObjectManager_Init();
    VfxSlotMgr_Init();
}

/* What a demo scene's destructor gives back at the end: the item
 * objects, VFX slots, ROM tables, scene lights and draw manager, then any
 * ROM resources still held. */
static inline void DemoScene_ReleaseManagers(void)
{
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneLights_Reset();
    teSingleton<clDrawManager>::DeleteInstance();
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
}

/* A demo scene lets go of the course: no frame hook, its scene lights
 * removed, no player kart and no course scene. */
static inline void DemoScene_Detach(const int &lights)
{
    Frame_SetHook(0, 0);
    if (lights >= 0) {
        SceneLights_RemoveByOwner(lights);
    }
    SetPlayerCarObject(0);
    SetCourseScene3D(0);
}

/* Starts a demo scene: the managers, then the camera run and the model from
 * `file`, both at frame 0. */
static inline void DemoScene_Load(clACamera *&scene, clNormal3D *&normal, const char *const & file)
{
    DemoScene_InitManagers();
    scene = new clACamera(file, -1.0f, 0.0f);
    scene->Start(0.0f, 1.0f);
    normal = new clNormal3D(file, 0);
    normal->SetAnimLoop();
    ProcessSystemTick(0);
}

/* The player's kart of a demo scene, driven by `matrix`, and its model. */
static inline void DemoScene_CreateKart(KartDriver *&driver, KartVisual *&visual, Mtx matrix, unsigned char tires)
{
    driver = new DemoDriver(g_characterId, matrix);
    visual = new KartVisual(0, driver, 0.0f, 0.0f, g_characterId, tires, 0.0f);
}

/* The start of a demo scene's frame: draw buckets cleared, the scene
 * lights nearest the camera made current, the camera's debug lines flushed
 * and the course fog set. The camera goes by address: the scenes read the
 * member after the two calls. */
static inline void DemoScene_BeginDraw(clACamera **scene)
{
    teSingleton<clDrawManager>::GetInstance()->ResetBuckets();
    SceneLights_SelectNearest();
    (*scene)->DebugFlush();
    SceneFog_Apply();
}

/* The end of a demo scene's constructor: no race camera, the Lakitu
 * start not played, the camera made the course scene, the course model's
 * lights in the scene light slots (their owner id in *lightsOwner) and
 * resource loading on.
 * The members go by address: the constructors read them after the calls. */
static inline void DemoScene_FinishSetup(clACamera **scene, clNormal3D **normal, int *lightsOwner)
{
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(*scene);
    *lightsOwner = SceneLights_RegisterArchive((*normal)->archive, SCENELIGHT_LOCAL);
    SetResourceLoadingFlag(1);
}

/* Jump the camera animation to frame `t`, unless the camera or `t` is
 * before the start; the next Tick then shows that frame as is. */
static inline void DemoScene_SeekCamera(clACamera *s, float t)
{
    if (!(s->frame < 0.0f) && !(t < 0.0f)) {
        s->restart = 1;
        s->frame = t;
    }
}

/* The fade of a demo scene: from black over its first 30 frames, back to
 * black over the 30 before frame `end`. */
static inline void DemoScene_DrawFade(clACamera **scene, float t, float end)
{
    unsigned char alpha = 0;
    if (t < 30.0f) {
        alpha = 255.0f - 255.0f * DemoClamp(t / 30.0f, 0.0f, 1.0f);
    }
    if (t > end - 30.0f) {
        alpha = 255.0f - 255.0f * DemoClamp((end - t) / 30.0f, 0.0f, 1.0f);
    }
    if (alpha) {
        DebugDraw_ScreenFill(*scene, 0, 0, 0, alpha, 0, 1.0f);
    }
}

/* The end of a demo scene's drawing: the fade over it, then the camera's
 * part is over and the render state is left unknown. */
static inline void DemoScene_EndDraw(clACamera *&scene, float t, float end)
{
    DemoScene_DrawFade(&scene, t, end);
    scene->Render();
    HSD_StateInvalidate(HSD_STATE_EVERY_GROUP);
}

#endif
