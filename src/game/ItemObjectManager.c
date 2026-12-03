/* ---- ItemObjectManager_Controls.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item pool rendering, frame updates and explicit resource cleanup. */
C_REGION_END
#pragma cplusplus on
#include "game/ItemObjectPool.h"
#include "game/os_time.h"
#include "game/types/clNormal3D.h"

extern "C" {
unsigned long OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
void AnimStatePool_FreeAll(void);
extern const float lbl_806D5A94;
}
#define SCOPEDTIMER_DIVISOR lbl_806D5A94
#include "game/types/ScopedTimer.h"
static inline void DestroySlots(ItemObject *first)
{
    ItemObject *slot = first;
    int i;

    for (i = 0; i < 256; ++i, ++slot) {
        ItemPool_Release(slot);
    }
}

extern "C" {
void ItemObjectManager_RenderImpl(ItemObjectManager *manager);
void ItemObjectManager_TickActiveItems(ItemObjectManager *manager);
void ItemObjectManager_Render(void)
{
    ScopedTimer timer(0x1D);
    ItemObjectManager_RenderImpl(&g_itemObjectManager);
}
void ItemObjectManager_Reset(void)
{
    DestroySlots(g_itemObjectManager.slots);
    if (g_itemObjectManager.shadowObj != 0) {
        delete g_itemObjectManager.shadowObj;
    }
    g_itemObjectManager.shadowObj = 0;
    AnimStatePool_FreeAll();
}
void ItemObjectManager_Update(void)
{
    ScopedTimer timer(0x1C);
    ItemObjectManager_TickActiveItems(&g_itemObjectManager);
}
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

/* ---- ItemObjectManager_Init.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item-object slot pool initialization, 0x800D81E0 (168 bytes).
 * clNormal3D allocation cleanup is emitted by the C++ new expression.
 */
#include "game/types/size_t.h"
C_REGION_END
#pragma cplusplus on
#include "game/ItemModelTables.h"
#include "game/types/clNormal3D.h"
#include "game/types/ItemObjectManager.h"

void *operator new(size_t);
void operator delete(void *);
extern "C" {
void *memset(void *, int, size_t);
void AnimStatePool_ZeroInit(void);
void ItemHitRegistry_Reset(void);
ItemObjectManager g_itemObjectManager;

/* Each slot is reset independently before the shared model is created. */
static inline void ResetSlots(ItemObject *slot) {
    int i = 0;
    do {
        memset(slot, 0, sizeof(*slot));
        ++i;
        ++slot;
    } while (i < 256);
}

void ItemObjectManager_Init(void) {
    ResetSlots(g_itemObjectManager.slots);
    g_itemObjectManager.shadowObj = new clNormal3D(g_effectModelTable[0x89].archive, 1);
    AnimStatePool_ZeroInit();
    g_itemObjectManager.frame = 0;
    ItemHitRegistry_Reset();
}
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus reset

/* ---- ItemObjectManager_RenderImpl.c ---- */
/* Item object manager: draw every active item slot and its ground shadow. */
#include "game/types/ItemObjectManager.h"
#include "game/ItemGroundProbe.h"

extern void DbgScene_CopyMatrix3x4Transpose(float (*dst)[4], float (*src)[4]);
#ifdef __MWERKS__
extern float Item_ProbeForwardGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeForwardGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeForwardGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeForwardGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeForwardGroundPitch Item_ProbeForwardGroundPitch_ByValue
#endif
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern void Matrix4_Identity(float (*m)[4]);
extern void Matrix4_PreMultiplyRotX(float a, float (*dst)[4], float (*src)[4]);
extern void Matrix4_PreMultiplyRotZ(float a, float (*dst)[4], float (*src)[4]);
extern void Mtx44_Scale_Uniform(float s, float (*dst)[4], float (*src)[4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float (*dst)[4], float (*src)[4], Vec v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float (*dst)[4], float (*src)[4], Vec *);
static inline void Mtx44_Translate_ByValue(float (*dst)[4], float (*src)[4], Vec v) { Mtx44_Translate(dst, src, &v); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void Object_BindMatrixSource(struct clNormal3D *obj, float (*m)[4], int flag);
extern void Object_DriveAnimMatrix(struct clNormal3D *obj);
extern void Object_RenderJObjTree(struct clNormal3D *obj, int mask);
extern void Object_SetColorRGBA(struct clNormal3D *obj, int mode, float r, float g, float b, float a);
extern void SpriteSlot_RegisterDraw(SpriteSlot *slot);
extern unsigned char Cull_SphereInFrustum(Vec *pos, float radius);

extern const float lbl_806D5AB0; /* -pi/2 */

static inline signed char ItemGround_RenderType(Vec pos, float *height)
{
    return ItemGround_QueryType(&pos, height, 0);
}

/* Ground pitch along the slot's forward and lateral axes. */
static inline float ProbeForward(ItemObject *slot)
{
    return Item_ProbeForwardGroundPitch(slot->center, 0.0f, 5.0f, 0.0f);
}

static inline float ProbeLateral(ItemObject *slot)
{
    return Item_ProbeLateralGroundPitch(slot->center, 0.0f, 5.0f, 0.0f);
}

/* Draw the shared shadow object under a slot, tilted to the ground. */
static inline void DrawShadow(ItemObjectManager *mgr, ItemObject *slot, float scale, float alpha, float fwd, float lat)
{
    float m[4][4];
    float mtx[3][4];

    slot->center.y += 1.0f;
    Object_BindMatrixSource(mgr->shadowObj, mtx, 0);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(lbl_806D5AB0, m, m);
    Mtx44_Scale_Uniform(scale, m, m);
    Matrix4_PreMultiplyRotZ(lat, m, m);
    Matrix4_PreMultiplyRotX(fwd, m, m);
    Mtx44_Translate(m, m, slot->center);
    DbgScene_CopyMatrix3x4Transpose(mtx, m);
    Object_DriveAnimMatrix(mgr->shadowObj);
    Object_SetColorRGBA(mgr->shadowObj, 0, 0.0f, 0.0f, 0.0f, alpha * (0.5f * slot->sprite.alpha));
    Object_RenderJObjTree(mgr->shadowObj, 7);
}

void ItemObjectManager_RenderImpl(ItemObjectManager *mgr)
{
    ItemObject *slot = mgr->slots;
    int i;
    float fwd;
    float lat;
    float scale;
    float alpha;
    float y;

    for (i = 0; i < 256; i++, slot++) {
        if (!slot->inUse) {
            continue;
        }
        if (slot->sprite.flags & 1) {
            slot->visible = 1;
        } else {
            slot->visible = Cull_SphereInFrustum(&slot->center, slot->radius);
        }
        if (slot->visible) {
            if (slot->draw) {
                if (slot->drawArg) {
                    slot->draw(slot->drawArg);
                } else {
                    slot->draw(&slot->sprite);
                }
            } else {
                SpriteSlot_RegisterDraw(&slot->sprite);
            }
        }
        if (mgr->shadowObj != 0 && slot->visible && slot->sprite.animated && slot->sprite.castShadow) {
            y = slot->center.y;
            if (ItemGround_RenderType(slot->center, &slot->center.y)) {
                scale = 0.5f * slot->radius * ((200.0f - (y - slot->center.y)) / 200.0f);
                if (0.0f < scale) {
                    alpha = 1.0f - 0.005f * (y - slot->center.y);
                    if (0.0f < alpha) {
                        fwd = ProbeForward(slot);
                        lat = ProbeLateral(slot);
                        DrawShadow(mgr, slot, scale, alpha, fwd, lat);
                    }
                }
            }
        }
    }
}

/* ---- ItemObjectManager_TickActiveItems.c ---- */
/* ItemObjectManager_TickActiveItems (0x800D85B8): per-frame update of the
 * 256 item objects: run each live item's tick callbacks and sprite anim,
 * refresh its world position (optionally from a named joint) and collision
 * radius, then test every live pair once for item/item or item/kart hits. */

#include "game/ItemModelTables.h"
#include "game/types/ItemObjectManager.h"

extern void ItemHitRegistry_PruneStale(void);
extern void ItemObject_CheckKartCollision(ItemObject *kart, ItemObject *other);
extern void ItemObject_CheckPairCollision(ItemObject *a, ItemObject *b);
extern int JointByName_GetWorldPosition(Vec *out, void *sprite, const char *joint);
extern void SpriteSlot_TickAnim(SpriteSlot *sprite);
extern void Vec3_Copy(Vec *dst, const Vec *src);

#pragma use_lmw_stmw on
void ItemObjectManager_TickActiveItems(ItemObjectManager *m)
{
    ItemObject *a;
    ItemObject *b;
    int i;
    int j;

    for (i = 0; i < 256; i++) {
        a = &m->slots[i];
        if (a->inUse) {
            if (a->tick) {
                a->tick(a);
            }
            if (!(a->sprite.flags & 4)) {
                SpriteSlot_TickAnim(&a->sprite);
            }
            if (a->postTick) {
                a->postTick(a);
            }
        }
    }

    for (i = 0; i < 256; i++) {
        a = &m->slots[i];
        if (a->inUse) {
            const ItemModelRow *desc = &g_itemDescriptorTable[a->sprite.cls];
            if (desc->hasJoint) {
                if (JointByName_GetWorldPosition(&a->center, &a->sprite, desc->joint) == 0) {
                    Vec3_Copy(&a->center, &a->position);
                }
            } else {
                Vec3_Copy(&a->center, &a->position);
            }
            a->radius = a->scale * g_itemDescriptorTable[a->sprite.cls].radius;
            if (a->radius < 0.0f) {
                a->radius = 1.0f;
            }
        }
    }

    for (i = 0; i < 255; i++) {
        a = &m->slots[i];
        if (!a->inUse || !a->hitPriority || !a->hitState) {
            continue;
        }
        for (j = i + 1; j < 256; j++) {
            b = &m->slots[j];
            if (!b->inUse || !b->hitPriority || !b->hitState) {
                continue;
            }
            if (a->parent == b || b->parent == a) {
                continue;
            }
            if (a->parent != 0 && a->parent == b->parent) {
                continue;
            }
            if (a->hitPriority == 5 && b->hitPriority == 5) {
                continue;
            }
            if (a->kind == 0x69 && b->kind == 0x69) {
                continue;
            }
            if (a->kind == 0x46 && b->kind == 0x46) {
                continue;
            }
            if (a->hitPriority == 5) {
                ItemObject_CheckKartCollision(a, b);
            } else if (b->hitPriority == 5) {
                ItemObject_CheckKartCollision(b, a);
            } else {
                ItemObject_CheckPairCollision(a, b);
            }
        }
    }

    m->frame++;
    ItemHitRegistry_PruneStale();
}

