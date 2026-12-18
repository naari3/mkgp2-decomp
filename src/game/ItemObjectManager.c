/* Item objects: collision, spawning with an alias, and the object manager
 * (0x800D78FC..0x800D8840): one TU, the pieces share one float pool.
 * clNormal3D is the C++ class; it is declared before the C part so the C
 * headers see the same tag. */
#pragma cplusplus on
#include "game/types/clNormal3D.h"
#pragma cplusplus reset
#pragma push
#pragma use_lmw_stmw on
/* ---- ItemObject_CheckKartCollision.c ---- */
/* ItemObject_CheckKartCollision (0x800D78FC): item sphere vs kart cone hull.
 * The kart is a vertical cone of height 60*scale whose radius blends from
 * 10*scale*k at the base to 40*scale*k at the top. On contact, collision priorities
 * 1..3 are knocked upward and remember the kart; kind 4 stops the kart. */
#include "game/types/ItemObject.h"

extern void Vec3_Copy(Vec *dst, const Vec *src);
extern void GetSpawnPosition(Vec *out, float x, float y, float z);

extern const float lbl_806D5A80; /* 60.0 */
extern const float lbl_806D5A8C; /* 0.0 */
extern const float lbl_806D5A90; /* 1.0 */
extern float Vec3_HorizontalDistance(const Vec *a, const Vec *b);

void ItemObject_CheckKartCollision(ItemObject *kart, ItemObject *item)
{
    Vec kartPos;
    Vec itemPos;
    float kartY;
    float height;
    float baseR;
    float topR;
    float itemR;
    float y;
    float scale;
    float radiusScale;
    float itemY;
    float top;
    float dist;

    if (kart == 0 || item == 0) {
        return;
    }

    Vec3_Copy(&kartPos, &kart->position);
    scale = kart->scale;
    radiusScale = kart->kartCollision.radiusScale;
    height = lbl_806D5A80 * scale;
    baseR = (10.0f * scale) * radiusScale;
    topR = (40.0f * scale) * radiusScale;
    Vec3_Copy(&itemPos, &item->center);

    kartY = kartPos.y;
    itemR = item->radius;
    itemY = itemPos.y;
    top = kartY + height;
    if (top < itemY - itemR) {
        return;
    }
    if (itemY + itemR < kartY) {
        return;
    }
    if (top < itemY) {
        y = top;
    } else if (itemY < kartY) {
        y = kartY;
    } else {
        y = itemY;
    }

    dist = Vec3_HorizontalDistance(&kartPos, &itemPos);
    if (lbl_806D5A8C < dist - ((topR - baseR) / height * (y - kartY) + baseR) - itemR) {
        return;
    }

    if (item->hitPriority == 1 || item->hitPriority == 2 || item->hitPriority == 3) {
        item->hitState = 2;
        item->hitSource = 2;
        GetSpawnPosition(&item->hitImpulse, lbl_806D5A8C, lbl_806D5A90, lbl_806D5A8C);
        item->hitBy = kart;
    } else if (item->hitPriority == 4) {
        kart->hitState = 2;
        kart->hitSource = 1;
        GetSpawnPosition(&kart->hitImpulse, lbl_806D5A8C, lbl_806D5A8C, lbl_806D5A8C);
    }
}

/* ---- ItemObject_CheckPairCollision.c ---- */
/* ItemObject_CheckPairCollision (0x800D7ACC): sphere test between two item
 * objects; on overlap the lower-priority one (or both on a tie) is pushed out
 * along the centre line and flagged as hit. */
#include "game/types/ItemObject.h"

extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern void Vec3_Scale(float scale, Vec *dst, const Vec *src);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);

extern float Vec3_DistanceSqrt(const Vec *a, const Vec *b);

void ItemObject_CheckPairCollision(ItemObject *a, ItemObject *b)
{
    ItemObject *obj[2];
    Vec d;
    Vec pos[2];
    float rad[2];
    int hit[2];
    int i;

    if (a == 0 || b == 0) {
        return;
    }
    obj[0] = a;
    obj[1] = b;
    if (a->hitPriority == 1 && b->hitPriority == 1) {
        return;
    }

    for (i = 0; i < 2; i++) {
        Vec3_Copy(&pos[i], &obj[i]->center);
        rad[i] = obj[i]->radius;
    }

    if (Vec3_DistanceSqrt(&pos[0], &pos[1]) - rad[0] - rad[1] < 0.0f) {
        if (obj[0]->hitPriority < obj[1]->hitPriority) {
            hit[0] = 1;
            hit[1] = 0;
        } else if (obj[0]->hitPriority == obj[1]->hitPriority) {
            hit[0] = 1;
            hit[1] = 1;
        } else {
            hit[0] = 0;
            hit[1] = 1;
        }

        for (i = 0; i < 2; i++) {
            if (hit[i] != 0) {
                obj[i]->hitState = 2;
                obj[i]->hitSource = 1;
                Vec3_Subtract_DestFirst(&d, &pos[i], &pos[1 - i]);
                Vec3_Scale(rad[1 - i] * (1.0f / Vec3_Magnitude_Wrapper(&d)), &d, &d);
                Vec3_Add_DestFirst(&obj[i]->hitImpulse, &d, &obj[1 - i]->velocity);
            }
        }
    }
}

/* ---- ItemObject_RaycastWallStub.c ---- */
extern unsigned char Terrain_RaycastWall(float *from, float *to, float *outPos, float *outNormal);

unsigned char ItemObject_RaycastWallStub(float *from, float *to, float *outPos, float *outNormal)
{
    return Terrain_RaycastWall(from, to, outPos, outNormal);
}

/* ---- ItemObject_GetGroundTypeAt.c ---- */
#include "game/ItemGroundProbe.h"

signed char ItemObject_GetGroundTypeAt(Vec *position, float *height, int hit)
{
    return ItemGround_QueryType(position, height, hit);
}

/* ---- ItemObject_SpawnWithAlias.c ---- */
/* ItemObject_SpawnWithAlias (0x800D7D08): allocates an item object for an
 * item id, resolving alias ids to their source item first. Id 0x10E (or
 * 0x45 spawned with arg 0x10E) is forced to the plain 0x45 item. */

#include "game/ItemObjectPool.h"
#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"

extern ItemAliasEntry g_itemAliasTable[155];
extern ItemClassRow g_itemClassTable[];

static inline ItemObject *ItemObject_Create(void (*tick)(ItemObject *))
{
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

static inline int ItemAlias_FindSource(int id, signed char *found)
{
    int i;

    for (i = 0; i < 155; i++) {
        if (id == g_itemAliasTable[i].flags) {
            if (found) {
                *found = 1;
            }
            return g_itemAliasTable[i].source;
        }
    }
    if (found) {
        *found = 0;
    }
    return id;
}

static inline ItemObject *ItemObject_CreateSpecial(int id, int arg)
{
    ItemObject *obj = 0;

    if (id == 0x10E || (id == 0x45 && arg == 0x10E)) {
        obj = ItemObject_Create(g_itemClassTable[0x45].tick);
        obj->kind = 0x45;
        obj->common.aliased = 1;
    }
    return obj;
}

static inline ItemObject *ItemObject_CreateAliased(int id, int arg)
{
    ItemObject *obj;
    signed char found;

    found = 0;
    id = ItemAlias_FindSource(id, &found);
    obj = ItemObject_Create(g_itemClassTable[id].tick);
    if (obj) {
        obj->released = 0;
        obj->kind = id;
        if (arg != 0 && arg != 0xFF) {
            obj->common.aliased = 1;
        } else {
            obj->common.aliased = found;
        }
        obj->common.aliasKind = arg;
    }
    return obj;
}

ItemObject *ItemObject_SpawnWithAlias(int id, int arg)
{
    ItemObject *obj = ItemObject_CreateSpecial(id, arg);
    if (obj) {
        return obj;
    }
    return ItemObject_CreateAliased(id, arg);
}

/* ---- SpriteSlot_Container_Free.c ---- */
#include "game/ItemObjectPool.h"

void SpriteSlot_Container_Free(ItemObject *item)
{
    if (item != 0) {
        ItemPool_Release(item);
    }
}

/* ---- ItemObject_AllocFromPool.c ---- */
#include "game/ItemObjectPool.h"

ItemObject *ItemObject_AllocFromPool(void (*tick)(ItemObject *))
{
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}
#pragma pop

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

/* ---- ItemObjectManager_Init.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Item-object slot pool initialization, 0x800D81E0 (168 bytes).
 * clNormal3D allocation cleanup is emitted by the C++ new expression.
 */
#include "game/types/size_t.h"
C_REGION_END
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


int ItemObject_bss_806D14D0;
