/* Item objects: collision, spawning with an alias, and the object manager
 * (0x800D78FC..0x800D8840): one TU, the pieces share one float pool.
 * clNormal3D is the C++ class; it is declared before the C part so the C
 * headers see the same tag. */
#include "game/types/clNormal3D.h"
#include "game/AnimState.h"
#include "game/JointByName.h"
#include "game/clNormal3D.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/os_time.h"
#include "game/types/ScopedTimer.h"
#include "game/types/size_t.h"
#include "game/ItemModelTables.h"
#include "game/types/ItemObjectManager.h"
#include "game/types/operator_new.h"
#include "game/types/ItemObject.h"
#include "game/Terrain.h"
#include "game/ItemGroundProbe.h"
#include "game/ItemObjectPool.h"
#include "game/types/ItemAliasEntry.h"
#include "game/types/ItemClassRow.h"
#include "game/ItemClassTable.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/Cull_SphereInFrustum.h"

/* Looking an item id up in the alias table (g_itemAliasTable, 155 rows).
 * In its own header so that only its users carry the inline. */

extern ItemAliasEntry g_itemAliasTable[];

/* The source item of alias `id`, with *found (when given) set to whether
 * `id` is an alias; `id` itself when it is not. */
static inline int ItemAlias_FindSource(int id, signed char *found)
{
    int i;

    for (i = 0; i < 155; i++) {
        if (id == g_itemAliasTable[i].alias) {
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

extern "C" {
/* Item pool rendering, frame updates and explicit resource cleanup. */
} /* extern "C" */

/* Item-object slot pool initialization, 0x800D81E0 (168 bytes).
 * clNormal3D allocation cleanup is emitted by the C++ new expression.
 */

extern "C" {
ItemObjectManager g_itemObjectManager;

int g_itemPoolCursor;
} /* extern "C" */

/* ---- reset, update and render ---- */

/* ItemObjectManager::TickActiveItems (0x800D85B8): per-frame update of the
 * 256 item objects: run each live item's tick callbacks and sprite anim,
 * refresh its world position (optionally from a named joint) and collision
 * radius, then test every live pair once for item/item or item/kart hits. */
void ItemObjectManager::TickActiveItems() {
    ItemObject *a;
    ItemObject *b;
    int i;
    int j;

    for (i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        a = &this->slots[i];
        if (a->inUse) {
            if (a->tick) {
                a->tick(a);
            }
            if (!(a->sprite.flags & 4)) {
                a->sprite.TickAnim();
            }
            if (a->postTick) {
                a->postTick(a);
            }
        }
    }

    for (i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        a = &this->slots[i];
        if (a->inUse) {
            const ItemModelRow *desc = &g_itemDescriptorTable[a->sprite.modelIndex];
            if (desc->hasJoint) {
                if (JointByName_GetWorldPosition(&a->center, &a->sprite, desc->joint) == 0) {
                    Vec3_Copy(&a->center, &a->position);
                }
            } else {
                Vec3_Copy(&a->center, &a->position);
            }
            a->radius = a->scale * g_itemDescriptorTable[a->sprite.modelIndex].radius;
            if (a->radius < 0.0f) {
                a->radius = 1.0f;
            }
        }
    }

    for (i = 0; i < 255; i++) {
        a = &this->slots[i];
        if (!a->inUse || !a->hitPriority || !a->hitState) {
            continue;
        }
        for (j = i + 1; j < ITEM_OBJECT_SLOTS; j++) {
            b = &this->slots[j];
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
            if (a->kind == ITEM_KANNSYAKU_DAMA && b->kind == ITEM_KANNSYAKU_DAMA) {
                continue;
            }
            if (a->kind == ITEM_GABYOU && b->kind == ITEM_GABYOU) {
                continue;
            }
            if (a->hitPriority == 5) {
                a->CheckKartCollision(b);
            } else if (b->hitPriority == 5) {
                b->CheckKartCollision(a);
            } else {
                a->CheckPairCollision(b);
            }
        }
    }

    this->frame++;
    ItemHitRegistry_PruneStale();
}
/* Defined below. */
extern "C" signed char ItemObject_GetGroundTypeAt(Vec position, float *height, Vec *normal);

/* Item object manager: draw every active item slot and its ground shadow. */
static signed char ItemGround_RenderType(Vec pos, float *height) {
    return ItemObject_GetGroundTypeAt(pos, height, 0);
}

/* Ground pitch along the slot's forward and lateral axes. */
inline float ItemObject::ProbeForward() {
    return Item_ProbeForwardGroundPitch(center, 0.0f, 5.0f, 0.0f);
}

inline float ItemObject::ProbeLateral() {
    return Item_ProbeLateralGroundPitch(center, 0.0f, 5.0f, 0.0f);
}

/* Draw the shared shadow object under a slot, tilted to the ground. */
inline void ItemObjectManager::DrawShadow(ItemObject *slot, float scale, float alpha, float fwd,
                              float lat) {
    float m[4][4];
    float mtx[3][4];

    slot->center.y += 1.0f;
    shadowObj->BindMatrixSource(mtx, 0);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(-1.570796f, m, m);
    Mtx44_Scale_Uniform(scale, m, m);
    Matrix4_PreMultiplyRotZ(lat, m, m);
    Matrix4_PreMultiplyRotX(fwd, m, m);
    Mtx44_Translate(m, m, slot->center);
    Mtx_TransposeFromMtx44(mtx, m);
    shadowObj->DriveAnimMatrix();
    shadowObj->SetColorRGBA(0, 0.0f, 0.0f, 0.0f, alpha * (0.5f * slot->sprite.alpha));
    shadowObj->RenderJObjTree(7);
}

/* Draws each item in use that is on screen (or always drawn), with its own
 * draw callback if it has one, and its ground shadow, smaller and fainter
 * the higher it is (none past 200). */
void ItemObjectManager::RenderImpl() {
    ItemObject *slot = this->slots;
    int i;
    float fwd;
    float lat;
    float scale;
    float alpha;
    float y;

    for (i = 0; i < ITEM_OBJECT_SLOTS; i++, slot++) {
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
                slot->sprite.RegisterDraw();
            }
        }
        if (this->shadowObj != 0 && slot->visible && slot->sprite.animated && slot->sprite.castShadow) {
            y = slot->center.y;
            if (ItemGround_RenderType(slot->center, &slot->center.y)) {
                scale = 0.5f * slot->radius * ((200.0f - (y - slot->center.y)) / 200.0f);
                if (0.0f < scale) {
                    alpha = 1.0f - 0.005f * (y - slot->center.y);
                    if (0.0f < alpha) {
                        fwd = slot->ProbeForward();
                        lat = slot->ProbeLateral();
                        DrawShadow(slot, scale, alpha, fwd, lat);
                    }
                }
            }
        }
    }
}

/* Each slot is reset independently before the shared model is created. */
static void ResetSlots(ItemObject *slot) {
    int i = 0;
    do {
        memset(slot, 0, sizeof(*slot));
        ++i;
        ++slot;
    } while (i < 256);
}

extern "C" void ItemObjectManager_Init() {
    ResetSlots(g_itemObjectManager.slots);
    g_itemObjectManager.shadowObj = new clNormal3D(g_effectModelTable[FXMODEL_TIP_AURA_W].archive, 1);
    AnimStatePool_ZeroInit();
    g_itemObjectManager.frame = 0;
    ItemHitRegistry_Reset();
}

extern "C" void ItemObjectManager_Update() {
    ScopedTimer timer(METRIC_ITEM_EXEC);
    g_itemObjectManager.TickActiveItems();
}

inline void ItemObject::DestroySlots() {
    ItemObject *slot = this;
    int i;

    for (i = 0; i < ITEM_OBJECT_SLOTS; ++i, ++slot) {
        ItemPool_Release(slot);
    }
}

extern "C" void ItemObjectManager_Reset() {
    g_itemObjectManager.slots->DestroySlots();
    if (g_itemObjectManager.shadowObj != 0) {
        delete g_itemObjectManager.shadowObj;
    }
    g_itemObjectManager.shadowObj = 0;
    AnimStatePool_FreeAll();
}

extern "C" void ItemObjectManager_Render()
{
    ScopedTimer timer(METRIC_ITEM_DRAW);
    g_itemObjectManager.RenderImpl();
}

extern "C" ItemObject *ItemObject_AllocFromPool(void (*tick)(ItemObject *)) {
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

extern "C" void ItemObject_FreeToPool(ItemObject *item) {
    if (item != 0) {
        ItemPool_Release(item);
    }
}

static ItemObject *ItemObject_Create(void (*tick)(ItemObject *)) {
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

static ItemObject *ItemObject_CreateSpecial(int id, int aliasKind) {
    ItemObject *obj = 0;

    if (id == 0x10E || (id == ITEM_HONOO_NO_MOTO_HIT && aliasKind == 0x10E)) {
        obj = ItemObject_Create(g_itemClassTable[ITEM_HONOO_NO_MOTO_HIT].tick);
        obj->kind = ITEM_HONOO_NO_MOTO_HIT;
        obj->common.aliased = 1;
    }
    return obj;
}

/* Creates an item of id (an alias id becomes its source item, the item
 * marked as aliased), keeping aliasKind. */
static ItemObject *ItemObject_CreateAliased(int id, int aliasKind) {
    ItemObject *obj;
    signed char found;

    found = 0;
    id = ItemAlias_FindSource(id, &found);
    obj = ItemObject_Create(g_itemClassTable[id].tick);
    if (obj) {
        obj->released = 0;
        obj->kind = id;
        if (aliasKind != 0 && aliasKind != 0xFF) {
            obj->common.aliased = 1;
        } else {
            obj->common.aliased = found;
        }
        obj->common.aliasKind = aliasKind;
    }
    return obj;
}

/* ItemObject_SpawnWithAlias: allocates an item object for an item id,
 * resolving alias ids to their source item first. Id 0x10E (or
 * ITEM_HONOO_NO_MOTO_HIT spawned with arg 0x10E) is forced to a plain
 * ITEM_HONOO_NO_MOTO_HIT item. */
extern "C" ItemObject *ItemObject_SpawnWithAlias(int id, int aliasKind) {
    ItemObject *obj = ItemObject_CreateSpecial(id, aliasKind);
    if (obj) {
        return obj;
    }
    return ItemObject_CreateAliased(id, aliasKind);
}

extern "C" signed char ItemObject_GetGroundTypeAt(Vec position, float *height, Vec *normal) {
    return ItemGround_QueryType(&position, height, normal);
}

extern "C" unsigned char ItemObject_RaycastWall(Vec from, Vec to, Vec *outPos, Vec *outNormal) {
    return Terrain_RaycastWall(&from, &to, outPos, outNormal);
}

/* 0x800D7ACC->CheckPairCollision(): sphere test between two item
 * objects; on overlap the lower-priority one (or both on a tie) is pushed out
 * along the centre line and flagged as hit. */
void ItemObject::CheckPairCollision(ItemObject *b) {
    ItemObject *obj[2];
    Vec d;
    Vec pos[2];
    float rad[2];
    int hit[2];
    int i;

    if (this == 0 || b == 0) {
        return;
    }
    obj[0] = this;
    obj[1] = b;
    if (this->hitPriority == 1 && b->hitPriority == 1) {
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
                obj[i]->hitState = ITEMHIT_HIT;
                obj[i]->hitSource = ITEMHIT_SRC_ITEM;
                Vec3_Subtract_DestFirst(&d, &pos[i], &pos[1 - i]);
                Vec3_Scale(rad[1 - i] * (1.0f / Vec3_Magnitude(&d)), &d, &d);
                Vec3_Add_DestFirst(&obj[i]->hitImpulse, &d, &obj[1 - i]->velocity);
            }
        }
    }
}

/* 0x800D78FC->CheckKartCollision(): item sphere vs kart cone hull.
 * The kart is a vertical cone of height 60*scale whose radius blends from
 * 10*scale*k at the base to 40*scale*k at the top. On contact, collision priorities
 * (hitPriority) 1..3 are knocked upward and remember the kart; 4 stops the kart. */
void ItemObject::CheckKartCollision(ItemObject *item) {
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

    if (this == 0 || item == 0) {
        return;
    }

    Vec3_Copy(&kartPos, &this->position);
    scale = this->scale;
    radiusScale = this->kartCollision.radiusScale;
    height = 60.0f * scale;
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
    if (0.0f < dist - ((topR - baseR) / height * (y - kartY) + baseR) - itemR) {
        return;
    }

    if (item->hitPriority == 1 || item->hitPriority == 2 || item->hitPriority == 3) {
        item->hitState = ITEMHIT_HIT;
        item->hitSource = ITEMHIT_SRC_KART;
        Vec3_Set(&item->hitImpulse, 0.0f, 1.0f, 0.0f);
        item->hitBy = this;
    } else if (item->hitPriority == 4) {
        this->hitState = ITEMHIT_HIT;
        this->hitSource = ITEMHIT_SRC_ITEM;
        Vec3_Set(&this->hitImpulse, 0.0f, 0.0f, 0.0f);
    }
}
