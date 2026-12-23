/* Homing child, flight and held tornado states. */
#include "src/game/tornado_fragments/ti_shared.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"

/* Held and thrown tornadoes keep three child sprites in the common
 * child slot and the two slots that follow it. */
typedef union TornadoFlightWork {
    ItemWorkCommon common;
    struct {
        unsigned char finished;
        unsigned char pad01[0x17];
        float scaleStep;
        float phase;
        float widthScale;
        unsigned char pad24[0x1c];
        Vec previousTargetPosition;
        unsigned char *fx;
        unsigned char pad50[12];
        ItemObject *children[3];
    };
} TornadoFlightWork;

#define TORNADO_WORK(item) ((TornadoFlightWork *)(void *)&(item)->common)

extern ItemObject *ItemObject_AllocFromPool();

/* HoldTick addresses the five joint names relative to the start of this pool. */
#include "game/speed_curves.h"
static const char tornadoFlightJoint[] = "tornado_tornado_joint";
static const char tornadoFlightJoint2[] = "tornado_tornado2_joint";
static const char tornadoHeldJoint1[] = "tornado_item_trunado_item1_joint";
static const char tornadoHeldJoint2[] = "tornado_item_trunado_item2_joint";
static const char tornadoHeldJoint3[] = "tornado_item_tornado_item3_joint";

#include "src/game/tornado_fragments/ti_homing_child.inc"
extern int Item_AdvanceFallingDrop(void *, float, void *, void *);
extern void Vec3_Scale(float k, void *dst, void *src);
extern int Item_AdvanceTetherToJoint13(float, float, float, void *, void *);
extern void GetSpawnPosition(void *out, float x, float y, float z);

#pragma exceptions on
static void TornadoFlight_TetherToKart(ItemObject *self, TornadoFlightWork *sub)
{
    switch (self->step) {
    case 0:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        sub->common.u14.tether = 0.0f;
        sub->scaleStep = self->scale;
        self->step = self->step + 1;
        /* fall through */
    case 1:
        if (Item_AdvanceTetherToJoint13(sub->scaleStep, 0.0f, 0.0f, self, &sub->common.u14.tether) != 0) {
            self->sprite.alpha = 0.0f;
            sub->common.timers[0] = 0x78;
            self->step = self->step + 1;
        }
        break;
    case 2:
        if (sub->common.timers[0] == 0) {
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
        break;
    }
}

static void TornadoFlight_Shrink(ItemObject *self, TornadoFlightWork *sub)
{
    switch (self->step) {
    case 0:
        sub->scaleStep = 0.2f;
        self->step = self->step + 1;
        /* fall through */
    case 1:
        self->sprite.alpha = self->sprite.alpha - 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            sub->common.timers[0] = 0x78;
            self->step = self->step + 1;
            break;
        }
        Vec3_Scale(0.9f, &self->velocity, &self->velocity);
        if (Item_AdvanceFallingDrop(self, 0.0f, 0, 0) != 0) {
            self->velocity.y += -0.6f;
        } else {
            self->velocity.y = 0.0f;
        }
        sub->scaleStep *= 0.8f;
        sub->widthScale = sub->widthScale + sub->scaleStep;
        break;
    case 2:
        if (sub->common.timers[0] == 0) {
            self->state = ITEM_STATE_DONE;
            self->step = 0;
        }
        break;
    }
}
#pragma exceptions reset

#include "src/game/tornado_fragments/ti_lock_on.inc"
#include "src/game/tornado_fragments/ti_flight.inc"
#include "src/game/tornado_fragments/ti_hold.inc"
