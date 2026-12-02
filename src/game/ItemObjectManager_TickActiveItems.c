/* ItemObjectManager_TickActiveItems (0x800D85B8): per-frame update of the
 * 256 item objects: run each live item's tick callbacks and sprite anim,
 * refresh its world position (optionally from a named joint) and collision
 * radius, then test every live pair once for item/item or item/kart hits. */

#include "game/types/ItemClassEntry.h"
#include "game/types/ItemObjectManager.h"

extern void ItemHitRegistry_PruneStale(void);
extern void ItemObject_CheckKartCollision(ItemObject *kart, ItemObject *other);
extern void ItemObject_CheckPairCollision(ItemObject *a, ItemObject *b);
extern int JointByName_GetWorldPosition(Vec *out, void *sprite, const char *joint);
extern void SpriteSlot_TickAnim(SpriteSlot *sprite);
extern void Vec3_Copy(Vec *dst, const Vec *src);

extern ItemClassEntry g_itemDescriptorTable[];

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
            ItemClassEntry *desc = &g_itemDescriptorTable[a->sprite.cls];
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
#pragma use_lmw_stmw reset
