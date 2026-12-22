/* The DrawEffect pool: spawning, freeing and the per-frame tick. */
#include "game/types/ScopedTimer.h"
#include "game/types/clNormal3DNodeManager.h"
#include "game/types/Matrix.h"

#pragma push
#pragma use_lmw_stmw on
extern "C" {
#include "game/DrawEffectPool.h"

/* The update callback of each DrawEffect type, read by the spawn functions. */
void CelebPop17_SpawnAll();
void CharaPop12_SpawnAll();
void DrawEffect_Cb_KartFlatBurst_Spawner();
void DrawEffect_Cb_KartHaloPlate_Init();
void DrawEffect_Cb_KartRotatingSparkle_Tick();
void DrawEffect_Cb_KartSparkleSpray_Spawner();
void DrawEffect_Cb_KartTwoPlaneRing_Tick();
void DrawEffect_Splatter_Update();
void KartFootEffect_Spawn();
void KartFx_MasterTick();
void VfxBannerSequence_Tick();
void VfxSpritePopup_TickType0();
void VfxSpritePopup_TickType1();
void *g_drawEffectTypeCallbacks[18] = {
    0,
    (void *)KartFx_MasterTick,
    (void *)KartFootEffect_Spawn,
    (void *)KartFootEffect_Spawn,
    (void *)KartFootEffect_Spawn,
    (void *)DrawEffect_Splatter_Update,
    (void *)DrawEffect_Cb_KartTwoPlaneRing_Tick,
    (void *)DrawEffect_Cb_KartFlatBurst_Spawner,
    (void *)DrawEffect_Cb_KartHaloPlate_Init,
    (void *)DrawEffect_Cb_KartRotatingSparkle_Tick,
    (void *)DrawEffect_Cb_KartSparkleSpray_Spawner,
    (void *)DrawEffect_Cb_KartSparkleSpray_Spawner,
    (void *)CharaPop12_SpawnAll,
    (void *)CelebPop17_SpawnAll,
    (void *)VfxBannerSequence_Tick,
    (void *)VfxSpritePopup_TickType1,
    (void *)VfxSpritePopup_TickType0,
    0
};
void VfxSlot_Release(VfxSlot *slot);
void VfxSlot_TickAnim(VfxSlot *slot, int visible);
void Mtx_TransposeToMtx44(float dst[4][4], const void *src);
void Mtx44_GetTranslation_ColMajor(Vec *out, float m[4][4]);
void Mtx44_GetYawPitchOfPosZ(float m[4][4], float *pitch, float *yaw);
void Vec3_Copy(Vec *dst, const Vec *src);
signed char Cull_SphereVisibleEx(Vec *sphere, float *viewPos, float radius);

/* Callback of an effect that only holds a model for its owner. */
void DrawEffect_NoopUpdate(void)
{
}

void DrawEffect_SetFlagsByte(DrawEffect *self, unsigned char variant)
{
    if (self != 0) {
        self->variant = variant;
    }
}

void DrawEffect_Free(DrawEffect *self)
{
    if (self != 0) {
        VfxSlot_Release(&self->slot);
        self->active = 0;
    }
}

DrawEffect *DrawEffect_SpawnWithMatrix(unsigned char type, const void *mtx)
{
    float m[4][4];
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    if (e != 0) {
        Mtx_TransposeToMtx44(m, mtx);
        Mtx44_GetTranslation_ColMajor(&e->pos, m);
        Mtx44_GetYawPitchOfPosZ(m, &e->rot.x, &e->rot.y);
    }
    return e;
}

DrawEffect *DrawEffect_SpawnWithDescriptor(unsigned char type, const Vec *pos)
{
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    if (e != 0) {
        Vec3_Copy(&e->pos, pos);
    }
    return e;
}

DrawEffect *DrawEffect_SpawnByType(unsigned char type)
{
    DrawEffect *e = DrawEffect_SpawnInline(g_drawEffectTypeCallbacks[type]);
    if (e != 0) {
        e->type = type;
    }
    return e;
}

DrawEffect *DrawEffect_SpawnDirect(void *callback)
{
    return DrawEffect_SpawnInline(callback);
}

/* Frustum-cull each live entry, advance its VfxSlot animation and run its
 * draw hook. */
static inline void TickDrawEffectPool(void)
{
    float view[3];
    int i;

    for (i = 0; i < 0x200; i++) {
        if (g_drawEffectSlots[i].active) {
            if (g_drawEffectSlots[i].slot.active & 1) {
                g_drawEffectSlots[i].inView = 1;
            } else {
                g_drawEffectSlots[i].inView = Cull_SphereVisibleEx(&g_drawEffectSlots[i].cullCenter, view, g_drawEffectSlots[i].cullRadius);
                if (g_drawEffectSlots[i].inView && view[2] < (-1000.0f)) {
                    g_drawEffectSlots[i].inView = 0;
                }
            }
            VfxSlot_TickAnim(&g_drawEffectSlots[i].slot, g_drawEffectSlots[i].inView);
            if (g_drawEffectSlots[i].inView && g_drawEffectSlots[i].slot.draw != 0) {
                if (g_drawEffectSlots[i].slot.drawArg != 0) {
                    g_drawEffectSlots[i].slot.draw((VfxSlot *)g_drawEffectSlots[i].slot.drawArg);
                } else {
                    g_drawEffectSlots[i].slot.draw(&g_drawEffectSlots[i].slot);
                }
            }
        }
    }
}

/* Timed into profiler slot 26. */
void DrawEffect_TickAndCull(void)
{
    ScopedTimer timer(26);
    TickDrawEffectPool();
}
}
#pragma pop

/* Pool shutdown: release every slot, then the model manager. */
extern "C" { void TireSprite_Release();
void TireSprite_Load(void);
extern clNormal3DNodeManager *g_normal3DWrapMgr; }
extern "C" void VfxSlotMgr_Shutdown() {
    for(int i=0;i<512;++i) {
        DrawEffect *slot=&g_drawEffectSlots[i];
        VfxSlot_Release(&slot->slot);
        slot->active=0;
    }
    delete g_normal3DWrapMgr;
    g_normal3DWrapMgr=0;
    TireSprite_Release();
}

/* The effect camera and the per-frame slot update. MgrVec is the C++ vector
 * the original copies by value; MgrSlot is the view of a pool entry this part
 * of the file was written against. */
struct MgrVec {
    float x,y,z;
    MgrVec() {}
    MgrVec& operator=(const MgrVec& other) {
        *(int*)&x=*(const int*)&other.x;
        *(int*)&y=*(const int*)&other.y;
        *(int*)&z=*(const int*)&other.z;
        return *this;
    }
    MgrVec(const MgrVec& other) { *(int*)&x=*(const int*)&other.x; *(int*)&y=*(const int*)&other.y; *(int*)&z=*(const int*)&other.z; }
};
struct EulerAngles { float x,y,z; };
struct Camera { Matrix view,inverse; MgrVec position,target; };
struct MgrSlot {
    signed char active; char pad1[3]; void (*tick)(MgrSlot*);
    char pad8[0x84]; MgrVec position; char pad98[0x18]; float scale;
    char padB4[4]; MgrVec renderPosition; float renderScale; char padC8[0x104];
};
extern "C" {
void Vec3_Subtract_DestFirst(MgrVec*,const MgrVec*,const MgrVec*);
void Vec3_ToYawPitch(const MgrVec*,float*,float*);
#ifdef __MWERKS__
void Mtx44_FromEulerXYZTrans(Matrix*,MgrVec,EulerAngles);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_FromEulerXYZTrans(Matrix*,MgrVec*,EulerAngles*);
static inline void Mtx44_FromEulerXYZTrans_ByValue(Matrix*m,MgrVec v,EulerAngles e) { Mtx44_FromEulerXYZTrans(m,&v,&e); }
#define Mtx44_FromEulerXYZTrans Mtx44_FromEulerXYZTrans_ByValue
#endif
void Mtx44_Inverse_GaussJordan(Matrix*,const Matrix*);
extern Camera g_drawEffectCamera;
}
static inline void BuildCamera(MgrVec origin,const MgrVec& target) {
    EulerAngles rotation;
    MgrVec direction;
    Vec3_Subtract_DestFirst(&direction,&target,&origin);
    Vec3_ToYawPitch(&direction,&rotation.x,&rotation.y);
    rotation.z=0.0f;
    Mtx44_FromEulerXYZTrans(&g_drawEffectCamera.view,origin,rotation);
    Mtx44_Inverse_GaussJordan(&g_drawEffectCamera.inverse,&g_drawEffectCamera.view);
    Vec3_Copy((Vec *)&g_drawEffectCamera.position,(const Vec *)&origin);
    Vec3_Copy((Vec *)&g_drawEffectCamera.target,(const Vec *)&target);
}
/* Retain both input vectors while the camera matrices are rebuilt. */
struct CameraInputs {
    MgrVec target;
    MgrVec position;
    CameraInputs(const MgrVec* positionIn,const MgrVec* targetIn) {
        position=*positionIn;
        target=*targetIn;
    }
};
static inline void SetCamera(const MgrVec* position,const MgrVec* target) {
    CameraInputs inputs(position,target);
    BuildCamera(inputs.position,inputs.target);
}
static inline void UpdateSlots(MgrSlot *slot) {
    int i=0;
    do {
        if(slot->active) {
            if(slot->tick) slot->tick(slot);
            Vec3_Copy((Vec *)&slot->renderPosition,(const Vec *)&slot->position);
            slot->renderScale=20.0f*slot->scale;
            if(slot->renderScale<0.0f) slot->renderScale=1.0f;
        }
        ++i;
        ++slot;
    } while(i<512);
}
extern "C" void VfxSlotMgr_Update(const MgrVec *position,const MgrVec *target) {
    ScopedTimer timer(25);
    SetCamera(position,target);
    UpdateSlots((MgrSlot *)g_drawEffectSlots);
}

/* Pool start-up: every slot free, a new model manager. */
extern "C" void CourseObjectManager_Init(void) {
    int i;

    for (i = 0; i < 0x200; i++) {
        g_drawEffectSlots[i].active = 0;
    }
    g_normal3DWrapMgr = new clNormal3DNodeManager;
    TireSprite_Load();
}
