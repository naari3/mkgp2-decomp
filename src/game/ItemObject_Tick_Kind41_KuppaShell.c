/* ItemObject_Tick_Kind41_KuppaShell (0x800F1F84): per-frame tick of the
 * Kuppa (Bowser) shell. State 1 is held/flying, state 2 dispatches on how
 * it left the flying state: tether back to the kart, break into a shell
 * pile, or keep rolling while it fades out. */
#include "game/types/ItemObject.h"
#include "game/types/KuppaShellWork.h"
#include "game/types/Vec.h"

#include "game/types/KuppaShellWork.h"

extern const char lbl_8032F548[];
extern const char lbl_8032F564[];
extern int g_ccClass;
extern void SpriteSlot_InitNonLoop(void *slot, int animId);
extern void SpriteSlot_SetJointVisibilityByName(void *slot, const char *name, int a, int b);
extern void KuppaShell_State1_Held(ItemObject *self, KuppaShellWork *w);
extern void GetSpawnPosition(void *out, float x, float y, float z);
extern int Item_AdvanceTetherToJoint13(ItemObject *self, float *tether, float scale, float a, float b);
extern void ShellPile_Spawn(ItemObject *self, KuppaShellWork *w);
extern void Item_AccelClampVelocity(ItemObject *self, float accel, float maxv);
extern float BuildOrientationFromYaw(float yaw);
extern void Item_DecayVelocityScalar(ItemObject *self, float k);
extern int Item_CheckWallCollision(ItemObject *self, Vec *n, int flag);
#ifdef __MWERKS__
extern void Item_BounceOffWall(ItemObject *self, Vec n, int se, int flag, float k1, float k2);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Item_BounceOffWall(ItemObject *, Vec *, int, int, float, float);
static inline void Item_BounceOffWall_ByValue(ItemObject *self, Vec n, int se, int flag, float k1, float k2) { Item_BounceOffWall(self, &n, se, flag, k1, k2); }
#define Item_BounceOffWall Item_BounceOffWall_ByValue
#endif
extern int Item_AdvanceFallingDrop(ItemObject *self, int *out, void *groundY, float f);
#ifdef __MWERKS__
extern float Item_ProbeLateralGroundPitch(Vec pos, float yaw, float a, float b);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern float Item_ProbeLateralGroundPitch(Vec *, float, float, float);
static inline float Item_ProbeLateralGroundPitch_ByValue(Vec pos, float yaw, float a, float b) { return Item_ProbeLateralGroundPitch(&pos, yaw, a, b); }
#define Item_ProbeLateralGroundPitch Item_ProbeLateralGroundPitch_ByValue
#endif
extern float FAbs_FloatAsDouble(float x);
extern void Vec2_RotateY(void *dst, void *src, float a);
extern void ItemObject_DecrementCategoryBudget(ItemObject *self);
extern void SpriteSlot_Container_Free(void *self);
extern void Vec3_Add_DestFirst(void *dst, void *a, void *b);
#ifdef __MWERKS__
extern void SpriteSlot_SetTransform(void *slot, Vec pos, Vec rot, float scale);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void SpriteSlot_SetTransform(void *, Vec *, Vec *, float);
static inline void SpriteSlot_SetTransform_ByValue(void *slot, Vec pos, Vec rot, float scale) { SpriteSlot_SetTransform(slot, &pos, &rot, scale); }
#define SpriteSlot_SetTransform SpriteSlot_SetTransform_ByValue
#endif


static inline void KuppaShell_RollFade(ItemObject *self, KuppaShellWork *w)
{
    Vec n;
    int landed;
    float gy;

    switch (self->step) {
    case 0:
        if (self->mode != 5) {
            w->timers[0] = 10;
        } else {
            w->timers[0] = 0;
        }
        self->step++;
    case 1:
        break;
    }
    if (w->timers[0] == 0) {
        self->sprite.alpha -= 0.05f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    self->velocity.y += -0.2f;
    Item_AccelClampVelocity(self, g_ccClass == 0 ? 12.0f : 17.0f, g_ccClass == 0 ? 1.0f : 2.0f);
    self->rotation.y = BuildOrientationFromYaw(0.26179934f + self->rotation.y);
    Item_DecayVelocityScalar(self, 8.0f);
    if (Item_CheckWallCollision(self, &n, 0)) {
        Item_BounceOffWall(self, n, 0, 0, 0.5f, 0.0f);
    }
    if (Item_AdvanceFallingDrop(self, &landed, &gy, 2.5f) && landed != 0) {
        self->velocity.y *= 0.1f;
        self->rotation.z = Item_ProbeLateralGroundPitch(self->position, self->rotation.y, 5.0f, self->position.y - gy);
        if (0.26179934f < FAbs_FloatAsDouble(self->rotation.z)) {
            if (0.0f < self->rotation.z) {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(self->rotation.z - 0.26179934f));
            } else {
                Vec2_RotateY(&self->velocity, &self->velocity, 0.1f * -(0.26179934f + self->rotation.z));
            }
        }
    }
}

static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

void ItemObject_Tick_Kind41_KuppaShell(ItemObject *self)
{
    KuppaShellWork *w = (KuppaShellWork *)(self->work);

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x45);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_8032F548, 0x10, 0);
        SpriteSlot_SetJointVisibilityByName(&self->sprite, lbl_8032F564, 0x10, 1);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
    case 1:
        KuppaShell_State1_Held(self, w);
        break;
    case 2:
        switch (self->mode) {
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
                self->sprite.castShadow = 0;
                w->tether = 0.0f;
                w->tetherScale = self->scale;
                self->step++;
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &w->tether, w->tetherScale, 0.087266445f, 0.087266445f)) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            ShellPile_Spawn(self, w);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 7:
            ShellPile_Spawn(self, w);
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            break;
        case 9:
            KuppaShell_RollFade(self, w);
            break;
        case 5:
            KuppaShell_RollFade(self, w);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }
    Vec3_Add_DestFirst(&self->position, &self->position, &self->velocity);
    SpriteSlot_SetTransform(&self->sprite, self->position, self->rotation, self->scale);
    Timer_Tick(&w->timers[0]);
    Timer_Tick(&w->timers[1]);
    Timer_Tick(&w->timers[2]);
    Timer_Tick(&w->timers[3]);
}
