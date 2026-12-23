extern void ItemObject_DecrementCategoryBudget();
extern signed char ItemObject_GetGroundTypeAt(void *, void *, int);
extern int Item_AdvanceTetherToJoint13(float, float, float, void *, void *);
extern void Item_DecayVelocityScalar(void *, float);
extern void SpriteSlot_InitNonLoop();
extern void SpriteSlot_SetTransform(void *, void *, void *, float);

#pragma exceptions on
void TornadoLaunch_Tick(ItemObject *self)
{
    Vec pos;
    Vec rot;
    ItemWorkCommon *work = &self->common;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        SpriteSlot_InitNonLoop(&self->sprite, 0x4e);
        self->hitPriority = 4;
        self->hitState = 0;
        self->state = ITEM_STATE_ACTIVE;
        self->step = 0;
        /* fall through */
    case ITEM_STATE_ACTIVE:
        TornadoItem_TickActive(self, work);
        break;
    case ITEM_STATE_REACT:
        switch (self->mode) {
        case 3:
            TornadoLaunch_Tether(self, work);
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
    case ITEM_STATE_DONE:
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
