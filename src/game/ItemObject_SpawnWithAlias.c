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

