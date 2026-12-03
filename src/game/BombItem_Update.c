#include "game/types/ItemObject.h"
#include "game/types/BombWork.h"

extern void BombItem_TickActive(ItemObject *, BombWork *);
extern float BuildOrientationFromYaw(float);
extern void GetSpawnPosition(Vec *, float, float, float);
extern void ItemObject_DecrementCategoryBudget(ItemObject *);
extern ItemObject *ItemObject_SpawnWithAlias(int, int);
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern void Item_DecayVelocityScalar(ItemObject *, float);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
#ifdef __MWERKS__
extern Vec JointByName_GetWorldPosition(void *, const char *);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void JointByName_GetWorldPosition(Vec *, void *, const char *);
static inline Vec JointByName_GetWorldPosition_ByValue(void *a0, const char *a1) { Vec port_ret; JointByName_GetWorldPosition(&port_ret, a0, a1); return port_ret; }
#define JointByName_GetWorldPosition JointByName_GetWorldPosition_ByValue
#endif
extern void SpriteSlot_Container_Free(ItemObject *);
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
extern void SpriteSlot_TickAnim(void *);
extern void Vec3_Add_DestFirst(Vec *, Vec *, Vec *);
extern void Vec3_Copy(Vec *, Vec *);
extern void Vec3_Subtract_DestFirst(Vec *, Vec *, Vec *);
extern void VfxEffect_UpdateTwoChildSpinAndSound_Helper(void *, Vec *, float, float);
extern char lbl_8032FA60[];

static inline void BombItem_UpdateFade(ItemObject *item, ItemWorkCommon *work)
{
    switch (item->step) {
    case 0:
        if (item->mode != 5) work->timers[0] = 10;
        else work->timers[0] = 0;
        item->step++;
        /* fall through */
    case 1:
        break;
    }
    if (work->timers[0] == 0) {
        item->sprite.alpha -= 0.05f;
        if (item->sprite.alpha < 0.0f) {
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            return;
        }
    }
    Item_DecayVelocityScalar(item, 2.0f);
    if (item->mode == 9) {
        item->velocity.y += -0.1f;
        item->rotation.x = BuildOrientationFromYaw(0.08726644515991211f + item->rotation.x);
    }
}

void BombItem_Update(ItemObject *item)
{
    ItemWorkCommon *work = &item->common;
    ItemObject *spawn;
    Vec joint;
    Vec position;
    Vec rotation;
    Vec effectPosition;
    switch (item->state) {
    case 0:
        work->active = 1;
        SpriteSlot_InitNonLoop(&item->sprite, 0x4D);
        item->sprite.flags = 4;
        item->hitPriority = 3;
        item->hitState = 0;
        item->state = 1;
        item->step = 0;
        /* fall through */
    case 1:
        BombItem_TickActive(item, (BombWork *)work);
        break;
    case 2:
        switch (item->mode) {
        case 0:
            spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            break;
        case 3:
            switch (item->step) {
            case 0:
                GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
                item->sprite.castShadow = 0;
                work->u14.tether = 0.0f;
                work->u18.tetherScale = item->scale;
                item->step++;
                /* fall through */
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.08726644515991211f, 0.08726644515991211f, item, &work->u14.tether)) {
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
            }
            break;
        case 4:
            spawn = ItemObject_SpawnWithAlias(0x63, 0xFF);
            if (spawn) {
                spawn->common.aliased = work->aliased;
                spawn->common.aliasKind = work->aliasKind;
                Vec3_Copy(&spawn->position, &item->position);
                spawn->common.owner = work->owner;
                spawn->common.driver = work->driver;
            }
            item->sprite.animated = 0;
            item->state = 3;
            item->step = 0;
            break;
        case 6:
            switch (item->step) {
            case 0:
                GetSpawnPosition(&item->velocity, 0.0f, 0.0f, 0.0f);
                item->sprite.castShadow = 0;
                Vec3_Subtract_DestFirst(&work->anchor, &item->position, &item->hitBy->position);
                work->timers[0] = 30;
                item->step++;
                /* fall through */
            case 1:
                break;
            }
            Item_DecayVelocityScalar(item, 2.0f);
            if (Item_OrbitAnchorKart(item, &work->anchor, work->timers[0], 0.26179933547973633f, 0.26179933547973633f)) {
                item->sprite.animated = 0;
                item->state = 3;
                item->step = 0;
            }
            break;
        case 9:
            BombItem_UpdateFade(item, work);
            break;
        case 5:
            BombItem_UpdateFade(item, work);
            break;
        }
        break;
    case 3:
        if (work->fx) ((ItemObject *)work->fx)->step = 1;
        work->fx = 0;
        ItemObject_DecrementCategoryBudget(item);
        SpriteSlot_Container_Free(item);
        return;
    }
    Vec3_Add_DestFirst(&item->position, &item->position, &item->velocity);
    rotation = item->rotation;
    position = item->position;
    SpriteSlot_SetTransform(&item->sprite, &position, &rotation, item->scale);
    SpriteSlot_TickAnim(&item->sprite);
    joint = JointByName_GetWorldPosition(&item->sprite, lbl_8032FA60);
    effectPosition = joint;
    VfxEffect_UpdateTwoChildSpinAndSound_Helper(work->fx, &effectPosition, item->scale, item->sprite.alpha);
    if (work->timers[0]) work->timers[0]--;
    if (work->timers[1]) work->timers[1]--;
    if (work->timers[2]) work->timers[2]--;
    if (work->timers[3]) work->timers[3]--;
}
