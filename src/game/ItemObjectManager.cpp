/* Item objects: collision, spawning with an alias, and the object manager: one
 * TU, the pieces share one float pool. clNormal3D is the C++ class; it is
 * declared before the C part so the C headers see the same tag. */
#include "game/DegToRad.h"
#include "game/clNormal3D.h"
#include "game/AnimState.h"
#include "game/JointByName.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ScopedTimer.h"
#include "game/ItemModelTables.h"
#include "game/types/ItemObjectManager.h"
#include "game/types/operator_new.h"
#include "game/types/ItemObject.h"
#include "game/Terrain.h"
#include "game/Terrain_FlagsToTypeId.h"
#include "game/ItemObjectPool.h"
#include "game/types/ItemClassRow.h"
#include "game/ItemClassTable.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/Cull_SphereInFrustum.h"
#include "game/ItemObjectManager.h"

/* Looking an item id up in the alias table (g_itemAliasTable, 155 rows).
 * In its own header so that only its users carry the inline. */

/* The source item of alias `id`, with *found (when given) set to whether
 * `id` is an alias; `id` itself when it is not. */
static inline int ItemAlias_FindSource(int id, signed char *found)
{
    for (int i = 0; i < 155; i++) {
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

ItemObjectManager g_itemObjectManager;

int g_itemPoolCursor;

/* The centre and radius of the item for the collision test. */
inline void ItemObjectManager::PlaceCenter(ItemObject *self) {
    if (self->inUse) {
        const ItemModelRow *desc = &g_itemDescriptorTable[self->sprite.modelIndex];
        if (desc->hasJoint) {
            if (JointByName_GetWorldPosition(&self->center, &self->sprite, desc->joint) == 0) {
                Vec3_Copy(&self->center, &self->position);
            }
        } else {
            Vec3_Copy(&self->center, &self->position);
        }
        self->radius = self->scale * g_itemDescriptorTable[self->sprite.modelIndex].radius;
        if (self->radius < 0.0f) {
            self->radius = 1.0f;
        }
    }
}

/* One item's frame: its tick, the model's animation and the follow-up. */
inline void ItemObjectManager::TickItem(ItemObject *self) {
    if (self->inUse) {
        if (self->tick) {
            self->tick(self);
        }
        if (!(self->sprite.flags & SPRITE_OWN_ANIM)) {
            self->sprite.TickAnim();
        }
        if (self->postTick) {
            self->postTick(self);
        }
    }
}

/* Per-frame update of the 256 item objects: run each live item's tick
 * callbacks and sprite anim, refresh its world position (optionally from a
 * named joint) and collision radius, then test every live pair once for
 * item/item or item/kart hits. */
void ItemObjectManager::TickActiveItems() {

    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        ItemObject *item = &slots[i];
        TickItem(item);
    }

    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        ItemObject *item = &slots[i];
        PlaceCenter(item);
    }

    for (int i = 0; i < 255; i++) {
        ItemObject *item = &slots[i];
        if (!item->inUse || !item->hitPriority || !item->hitState) {
            continue;
        }
        for (int j = i + 1; j < ITEM_OBJECT_SLOTS; j++) {
            ItemObject *other = &slots[j];
            if (!other->inUse || !other->hitPriority || !other->hitState) {
                continue;
            }
            if (item->parent == other || other->parent == item) {
                continue;
            }
            if (item->parent != 0 && item->parent == other->parent) {
                continue;
            }
            if (item->hitPriority == ITEMPRI_KART && other->hitPriority == ITEMPRI_KART) {
                continue;
            }
            if (item->kind == ITEM_KANNSYAKU_DAMA && other->kind == ITEM_KANNSYAKU_DAMA) {
                continue;
            }
            if (item->kind == ITEM_GABYOU && other->kind == ITEM_GABYOU) {
                continue;
            }
            if (item->hitPriority == ITEMPRI_KART) {
                item->CheckKartCollision(other);
            } else if (other->hitPriority == ITEMPRI_KART) {
                other->CheckKartCollision(item);
            } else {
                item->CheckPairCollision(other);
            }
        }
    }

    frame++;
    ItemHitRegistry_PruneStale();
}

/* The ground type and height under pos, for the shadow. */
static signed char ItemGround_RenderType(Vec pos, float *height) {
    return ItemObject_GetGroundTypeAt(pos, height);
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
    shadowObj->BindMatrixSource(mtx);
    Matrix4_Identity(m);
    Matrix4_PreMultiplyRotX(DEG_TO_RAD(-90.0f), m, m);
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
    float scale;
    float alpha;

    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        ItemObject *slot = &slots[i];
        if (!slot->inUse) {
            continue;
        }
        if (slot->sprite.flags & SPRITE_ALWAYS_VISIBLE) {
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
        if (shadowObj != 0 && slot->visible && slot->sprite.animated && slot->sprite.castShadow) {
            float y = slot->center.y;
            if (ItemGround_RenderType(slot->center, &slot->center.y)) {
                scale = 0.5f * slot->radius * ((200.0f - (y - slot->center.y)) / 200.0f);
                if (0.0f < scale) {
                    alpha = 1.0f - 0.005f * (y - slot->center.y);
                    if (0.0f < alpha) {
                        float fwd = slot->ProbeForward();
                        float lat = slot->ProbeLateral();
                        DrawShadow(slot, scale, alpha, fwd, lat);
                    }
                }
            }
        }
    }
}

/* Each slot is reset on its own before the shared model is made. */
static void ResetSlots(ItemObject *slot) {
    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++, slot++) {
        memset(slot, 0, sizeof(*slot));
    }
}

void ItemObjectManager_Init() {
    ResetSlots(g_itemObjectManager.slots);
    g_itemObjectManager.shadowObj = new clNormal3D(g_effectModelTable[FXMODEL_TIP_AURA_W].archive, 1);
    AnimStatePool_ZeroInit();
    g_itemObjectManager.frame = 0;
    ItemHitRegistry_Reset();
}

void ItemObjectManager_Update() {
    ScopedTimer timer(METRIC_ITEM_EXEC);
    g_itemObjectManager.TickActiveItems();
}

/* Frees every item. */
inline void ItemObjectManager::ReleaseAll() {
    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        ItemPool_Release(&slots[i]);
    }
}

void ItemObjectManager_Reset() {
    g_itemObjectManager.ReleaseAll();
    if (g_itemObjectManager.shadowObj != 0) {
        delete g_itemObjectManager.shadowObj;
    }
    g_itemObjectManager.shadowObj = 0;
    AnimStatePool_FreeAll();
}

void ItemObjectManager_Render()
{
    ScopedTimer timer(METRIC_ITEM_DRAW);
    g_itemObjectManager.RenderImpl();
}

ItemObject *ItemObject_AllocFromPool(void (*tick)(ItemObject *)) {
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

void ItemObject::FreeToPool() {
    if (this != 0) {
        ItemPool_Release(this);
    }
}

static ItemObject *ItemObject_Create(void (*tick)(ItemObject *)) {
    return ItemPool_SetTick(ItemPool_Alloc(), tick);
}

/* The fire starter's hit as an alias is made as the plain hit object with
 * common.aliased set; every other id gives 0. */
static ItemObject *ItemObject_CreateSpecial(int id, int aliasKind) {
    ItemObject *obj = 0;

    if (id == ITEM_HONOO_NO_MOTO_HIT_ALIAS ||
        (id == ITEM_HONOO_NO_MOTO_HIT && aliasKind == ITEM_HONOO_NO_MOTO_HIT_ALIAS)) {
        obj = ItemObject_Create(g_itemClassTable[ITEM_HONOO_NO_MOTO_HIT].tick);
        obj->kind = ITEM_HONOO_NO_MOTO_HIT;
        obj->common.aliased = 1;
    }
    return obj;
}

/* Creates an item of id (an alias id becomes its source item, the item
 * marked as aliased), keeping aliasKind. */
static ItemObject *ItemObject_CreateAliased(int id, int aliasKind) {
    signed char found = 0;
    id = ItemAlias_FindSource(id, &found);
    ItemObject *obj = ItemObject_Create(g_itemClassTable[id].tick);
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

/* Allocates an item object for an item id, resolving alias ids to their
 * source item first. The alias of ITEM_HONOO_NO_MOTO_HIT (or the item
 * itself spawned with that alias) is forced to a plain ITEM_HONOO_NO_MOTO_HIT
 * item. */
ItemObject *ItemObject_SpawnWithAlias(int id, int aliasKind) {
    ItemObject *obj = ItemObject_CreateSpecial(id, aliasKind);
    if (obj) {
        return obj;
    }
    return ItemObject_CreateAliased(id, aliasKind);
}

/* The type of the ground at position (0: none) and its height. */
signed char ItemObject_GetGroundTypeAt(Vec position, float *height, Vec *normal) {
    unsigned int flags;
#ifdef __MWERKS__
    /* sic: the address of the parameter, so the three floats of the normal
     * land on the stack and the caller's Vec is never filled. */
    Vec *out = (Vec *)&normal;
#else
    Vec unused;
    Vec *out = &unused;
    (void)normal;
#endif

    if (!Terrain_GetGroundHeightWithPenetration(&position, height, out, &flags, 10.0f)) {
        return 0;
    }
    flags = Terrain_ApplyCup2FlagPatch(flags);
    return Terrain_FlagsToTypeId(flags);
}

unsigned char ItemObject_RaycastWall(Vec from, Vec to, Vec *outPos, Vec *outNormal) {
    return Terrain_RaycastWall(&from, &to, outPos, outNormal);
}

/* Sphere test between two item objects; on overlap the lower-priority one (or
 * both on a tie) is pushed out along the centre line and flagged as hit. */
void ItemObject::CheckPairCollision(ItemObject *other) {
    ItemObject *obj[2];
    Vec pos[2];
    float radius[2];
    int i;

    if (this == 0 || other == 0) {
        return;
    }
    obj[0] = this;
    obj[1] = other;
    if (hitPriority == ITEMPRI_FRAGILE && other->hitPriority == ITEMPRI_FRAGILE) {
        return;
    }

    for (i = 0; i < 2; i++) {
        Vec3_Copy(&pos[i], &obj[i]->center);
        radius[i] = obj[i]->radius;
    }

    if (Vec3_Distance(&pos[0], &pos[1]) - radius[0] - radius[1] < 0.0f) {
        int hit[2];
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
                Vec push;
                obj[i]->hitState = ITEMHIT_HIT;
                obj[i]->hitSource = ITEMHIT_SRC_ITEM;
                Vec3_Subtract_DestFirst(&push, &pos[i], &pos[1 - i]);
                Vec3_SetLength(&push, &push, radius[1 - i]);
                Vec3_Add_DestFirst(&obj[i]->hitImpulse, &push, &obj[1 - i]->velocity);
            }
        }
    }
}

/* Item sphere against the kart's cone. The kart is a vertical cone of height
 * 60*scale whose radius blends from 10*scale*k at the base to 40*scale*k at
 * the top. On contact, items of ITEMPRI_FRAGILE to _MEDIUM are knocked upward
 * and remember the kart; _HEAVY stops the kart. */
void ItemObject::CheckKartCollision(ItemObject *self) {
    Vec kartPos;
    Vec itemPos;
    float kartY;
    float height;
    float baseR;
    float topR;
    float itemR;
    float y;

    if (this == 0 || self == 0) {
        return;
    }

    Vec3_Copy(&kartPos, &position);
    float scale = this->scale;
    float radiusScale = kartCollision.radiusScale;
    height = 60.0f * scale;
    baseR = (10.0f * scale) * radiusScale;
    topR = (40.0f * scale) * radiusScale;
    Vec3_Copy(&itemPos, &self->center);

    kartY = kartPos.y;
    itemR = self->radius;
    float itemY = itemPos.y;
    float top = kartY + height;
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

    float dist = Vec3_HorizontalDistance(&kartPos, &itemPos);
    if (0.0f < dist - ((topR - baseR) / height * (y - kartY) + baseR) - itemR) {
        return;
    }

    if (self->hitPriority == ITEMPRI_FRAGILE || self->hitPriority == ITEMPRI_LIGHT ||
        self->hitPriority == ITEMPRI_MEDIUM) {
        self->hitState = ITEMHIT_HIT;
        self->hitSource = ITEMHIT_SRC_KART;
        Vec3_Set(&self->hitImpulse, 0.0f, 1.0f, 0.0f);
        self->hitBy = this;
    } else if (self->hitPriority == ITEMPRI_HEAVY) {
        hitState = ITEMHIT_HIT;
        hitSource = ITEMHIT_SRC_ITEM;
        Vec3_Set(&hitImpulse, 0.0f, 0.0f, 0.0f);
    }
}
