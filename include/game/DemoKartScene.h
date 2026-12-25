#ifndef GAME_DEMOKARTSCENE_H
#define GAME_DEMOKARTSCENE_H

#include "game/SceneFog.h"
#include "game/Scene3D.h"

#include "game/miyazakishare/DListUtil.h"
#include "game/types/size_t.h"

/*
 * Kart demo scenes (0x8020F44C..0x80210A50): a course scene, a kart driver
 * with its tornado effect and some extra models, run for a fixed time with
 * a fade in / fade out.
 *
 *   DemoRoot = clJobRunner
 *     DemoBase (vtable __vt__11clCGameDemo, inline)
 */

extern "C++" {
void *operator new(size_t size);
void operator delete(void *p) throw();
}

typedef float Mtx[3][4];

#include "game/types/Vec.h"

#include "game/types/HSD_JObj.h"



/* The course camera: clACamera (DEMO_SCENE_INLINE_DTOR: this unit emits
 * the weak copy of its destructor). */
#ifndef DEMO_SCENE_INLINE_DTOR
#define CLACAMERA_EXTERN_DTOR
#endif
#include "game/types/clACamera.h"

#include "game/types/clNormal3D.h"

#include "game/types/KartDriver.h"
#include "game/types/TornadoEffect.h"

#include "game/clGame.h"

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

#include "game/types/clDrawManager.h"
#include "game/singleton/DrawManager.h"

#include "game/types/InputPlayer.h"

extern "C" {
extern class clShadow *g_raceCamera;
void __assert(char *file, int line, char *expr);
struct InputManager;
struct InputManager *GetInputManager(void);
#include "game/InputMgr.h"
void PSMTXIdentity(Mtx m);
void PSMTXScale(Mtx m, float x, float y, float z);
void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
void PSVECCrossProduct(const Vec *a, const Vec *b, Vec *axb);
void Vec3_Subtract(const Vec *a, const Vec *b, Vec *out);
float Vec3_Magnitude(const Vec *v);
void Vec3_Normalize(const Vec *v, Vec *out);
double asin(double x);
#include "sysdolphin/baselib/jobj.h"
void HSD_StateInvalidate(int state);
void SetResourceLoadingFlag(unsigned char on);
clDrawManager *DrawManager_GetOrCreate(void);
void DMAChannelManager_Init(void);
void SoundChannels_ClearAll(void);
#include "game/ItemObjectManager.h"
void CourseObjectManager_Init(void);
int clNormal3D_SetAnimLoop(struct clNormal3D *self, float frame, struct clNormal3D *source, float speed, float loopFrame, float endFrame);
int clNormal3D_Exec(struct clNormal3D *self);
int Object_RenderJObjTree(struct clNormal3D *self, int mode);
void Object_DriveAnimMatrix(clNormal3D *n);
void Object_DtorWithGXSync(void *n, int del);
HSD_JObj *ResolveJointByName(clNormal3D *n, const char *name);
struct clRom;
int SceneDrawList_RegisterArchive(struct clRom *archive, int layer);
void SceneDrawList_Reset(void);
void TransparentDraw_RemoveByOwner(int handle);
void TransparentDraw_SortAndDispatch(void);
#include "game/BootDispatcher.h"
void clDrawMan_Buckets_Reset(clDrawManager *dm);
void clDrawMan_EndFrame_NoOp(clDrawManager *dm);
void clDrawMan_Buckets_Dispatch(clDrawManager *dm);
void KartDriver_RenderTimed(KartDriver *driver, int mode, int context);
int RenderObj_ItemStateMachine_Timed(KartDriver *driver, int a, float b, float c);
void TornadoEffect_Tick(TornadoEffect *t, int disp);
void VisualEffectHolder_Dtor(TornadoEffect *t, int del);
void DrawEffect_TickAndCull(void);
#ifdef __MWERKS__
void VfxSlotMgr_Update(Vec eye, Vec target);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void VfxSlotMgr_Update(Vec *, Vec *);
static inline void VfxSlotMgr_Update_ByValue(Vec eye, Vec target) { VfxSlotMgr_Update(&eye, &target); }
#define VfxSlotMgr_Update VfxSlotMgr_Update_ByValue
#endif
void VfxSlotMgr_Shutdown(void);
void ClRomTable_PurgeAll(void);
void clRom_PurgeAll(void);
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
 * progress, the draw manager, the DMA and sound channels, and empty item
 * and course object managers. */
static inline void DemoScene_InitManagers(void)
{
    SetResourceLoadingFlag(0);
    DrawManager_GetOrCreate();
    DMAChannelManager_Init();
    SoundChannels_ClearAll();
    ItemObjectManager_Init();
    CourseObjectManager_Init();
}

/* What a demo scene's destructor gives back at the end: the item
 * objects, VFX slots, ROM tables, draw list and draw manager, then any
 * ROM resources still held. */
static inline void DemoScene_ReleaseManagers(void)
{
    ItemObjectManager_Reset();
    VfxSlotMgr_Shutdown();
    ClRomTable_PurgeAll();
    SceneDrawList_Reset();
    delete g_drawManager;
    g_drawManager = 0;
    SetResourceLoadingFlag(0);
    clRom_PurgeAll();
}

/* The start of a demo scene's frame: draw buckets cleared, the
 * transparent list sorted and drawn, the camera's debug lines flushed and
 * the course fog set. The camera goes by address: the scenes read the
 * member after the two calls. */
static inline void DemoScene_BeginDraw(clACamera **scene)
{
    clDrawMan_Buckets_Reset(DrawManager_Get());
    TransparentDraw_SortAndDispatch();
    (*scene)->DebugFlush();
    SceneFog_Apply();
}

/* The end of a demo scene's constructor: no race camera, the Lakitu
 * start not played, the camera made the course scene, the course model
 * put on draw layer 4 (its handle in *drawHandle) and resource loading on.
 * The members go by address: the constructors read them after the calls. */
static inline void DemoScene_FinishSetup(clACamera **scene, clNormal3D **normal, int *drawHandle)
{
    g_raceCamera = 0;
    g_lakituStartAnimDone = 0;
    SetCourseScene3D(*scene);
    *drawHandle = SceneDrawList_RegisterArchive((*normal)->archive, 4);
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

#endif
