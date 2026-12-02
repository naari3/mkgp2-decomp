/* Dossun_State2_Drop (0x800ED010): drop state of the Dossun (Thwomp)
 * item. Sub-state 0 finds the ground under the item, sub-state 1 waits
 * until the item has fallen to it, sub-state 2 arms the landing timer and
 * fades the item out once it runs down. The kind (0xCB) picks the spin and
 * the drift of the falling item. */
#include "game/types/ItemObject.h"
#include "game/types/DossunWork.h"
#include "game/types/Vec.h"

#include "game/types/DossunWork.h"

#ifdef __MWERKS__
extern signed char ItemObject_GetGroundTypeAt(Vec pos, float *outGroundY, int mode);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern signed char ItemObject_GetGroundTypeAt(Vec *, float *, int);
static inline signed char ItemObject_GetGroundTypeAt_ByValue(Vec pos, float *outGroundY, int mode) { return ItemObject_GetGroundTypeAt(&pos, outGroundY, mode); }
#define ItemObject_GetGroundTypeAt ItemObject_GetGroundTypeAt_ByValue
#endif
extern float Vec3_ToYaw(const Vec *v);
extern float BuildOrientationFromYaw(float yaw);
extern float FAbs_FloatAsDouble(float x);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern float AngleStepTowards_Shortest(float cur, float target, float step);


void Dossun_State2_Drop(ItemObject *self, DossunWork *w)
{
    switch (self->step) {
    case 0:
        if (self->mode != 9) {
            ItemObject_GetGroundTypeAt(self->position, &w->groundY, 0);
        } else {
            w->groundY = self->position.y - 60.0f;
        }
        self->step++;
    case 1:
        switch (self->mode) {
        case 4:
            self->step++;
            self->subStep = 0;
            break;
        case 9:
            if (self->position.y < w->groundY) {
                self->step++;
                self->subStep = 0;
            }
            break;
        case 0:
        case 5:
            if (60.0f + w->groundY < self->position.y) {
                self->step++;
                self->subStep = 0;
            }
            break;
        }
        break;
    case 2:
        switch (self->subStep) {
        case 0:
            if (self->mode == 4) {
                if (1.570796f < FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_ToYaw(&self->velocity) - self->rotation.y))) {
                    w->tetherScale = -1.0f;
                } else {
                    w->tetherScale = 1.0f;
                }
            }
            switch (self->mode) {
            case 4:
                w->timers[0] = 10;
                break;
            case 9:
                w->timers[0] = 0;
                break;
            case 0:
                w->timers[0] = 0;
                break;
            case 5:
                w->timers[0] = 0;
                break;
            }
            self->subStep++;
            break;
        case 1:
            break;
        }
        if (w->timers[0] == 0) {
            self->sprite.alpha -= 0.1f;
            if (self->sprite.alpha < 0.0f) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
                return;
            }
        }
        break;
    }
    Item_DecayVelocityScalar(self, 5.0f);
    switch (self->mode) {
    case 4:
        self->velocity.y += -0.1f;
        break;
    case 9:
        self->velocity.y += -0.5f;
        break;
    case 0:
        self->velocity.y += 0.1f;
        break;
    case 5:
        self->velocity.y += 0.1f;
        break;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(0.034906577f * w->tetherScale + self->rotation.x);
        break;
    case 9:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    case 0:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    case 5:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, 0.0f, 0.017453289f);
        break;
    }
    self->rotation.z = AngleStepTowards_Shortest(self->rotation.z, 0.0f, 0.017453289f);
}
