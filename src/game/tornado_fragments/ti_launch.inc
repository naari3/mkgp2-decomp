extern void ItemObject_DecrementCategoryBudget();
extern signed char ItemObject_GetGroundTypeAt(void *, void *, int);
extern int Item_AdvanceTetherToJoint13(void *, void *, float, float, float);
extern void Item_DecayVelocityScalar(void *, float);
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetTransform(void *, void *, void *, float);

extern const float lbl_806D61F0;
extern const float lbl_806D61F4;
extern const float lbl_806D61F8;
extern const float lbl_806D61FC;
extern const float lbl_806D6200;
extern const float lbl_806D6204;

#pragma exceptions on
static inline void TornadoLaunch_FadeOut(ItemObject *self, ItemWorkCommon *work)
{
    Vec initialPos;
    Vec pos;
    float groundY;

    switch (self->step) {
    case 0:
        initialPos = self->position;
        ItemObject_GetGroundTypeAt(&initialPos, &work->u14.groundY, 0);
        if (self->mode != 5) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        self->step++;
        /* fall through */
    case 1:
        break;
    }
    if (work->timers[0] == 0) {
        self->sprite.alpha = self->sprite.alpha - lbl_806D61F8;
        if (self->sprite.alpha < lbl_806D61F0) {
            self->sprite.animated = 0;
            self->state = 3;
            self->step = 0;
            return;
        }
    }
    self->velocity.y = self->velocity.y + lbl_806D61FC;
    pos = self->position;
    if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - work->u14.groundY);
        work->u14.groundY = groundY;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6200);
        break;
    case 7:
        self->rotation.x = BuildOrientationFromYaw(self->rotation.x - lbl_806D6200);
        break;
    case 9:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), lbl_806D61F4);
        break;
    case 5:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), lbl_806D61F4);
        break;
    }
    Item_DecayVelocityScalar(self, lbl_806D6204);
}

void TornadoLaunch_Tick(ItemObject *self)
{
    Vec pos;
    Vec rot;
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case 0:
        SpriteSlot_InitNonLoop(&self->sprite, 0x4e);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = 1;
        self->step = 0;
        /* fall through */
    case 1:
        TornadoItem_TickActive(self, work);
        break;
    case 2:
        switch (self->mode) {
        case 3:
            switch (self->step) {
            case 0:
                GetSpawnPosition(&self->velocity, lbl_806D61F0, lbl_806D61F0, lbl_806D61F0);
                self->sprite.castShadow = 0;
                work->u14.tether = lbl_806D61F0;
                work->u18.tetherScale = self->scale;
                self->step++;
                /* fall through */
            case 1:
                break;
            }
            if (Item_AdvanceTetherToJoint13(self, &work->u14.tether, work->u18.tetherScale, lbl_806D61F4, lbl_806D61F4) != 0) {
                self->sprite.animated = 0;
                self->state = 3;
                self->step = 0;
            }
            break;
        case 4:
            TornadoLaunch_FadeOut(self, work);
            break;
        case 7:
            TornadoLaunch_FadeOut(self, work);
            break;
        case 9:
            TornadoLaunch_FadeOut(self, work);
            break;
        case 5:
            TornadoLaunch_FadeOut(self, work);
            break;
        }
        break;
    case 3:
        ItemObject_DecrementCategoryBudget(self);
        SpriteSlot_Container_Free(self);
        return;
    }

    Vec3_Add_DestFirst(&self->position.x, &self->position.x, &self->velocity.x);
    rot = self->rotation;
    pos = self->position;
    SpriteSlot_SetTransform(&self->sprite, &pos, &rot, self->scale);
    if (work->timers[0] != 0) {
        work->timers[0]--;
    }
    if (work->timers[1] != 0) {
        work->timers[1]--;
    }
    if (work->timers[2] != 0) {
        work->timers[2]--;
    }
    if (work->timers[3] != 0) {
        work->timers[3]--;
    }
}
#pragma exceptions reset
