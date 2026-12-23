
static inline void Tornado_SetBusPosition(float *v, float x, float y, float z)
{
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

#pragma exceptions on
void Tornado_HomingChildTick(ItemObject *self)
{
    Vec kartPos;
    Vec prev;
    Vec moved;
    Vec toTarget;
    Vec sum;
    ItemEffectBus *ctrl;
    TornadoFlightWork *work = TORNADO_WORK(self);

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(self->common.driver));
        Vec3_Subtract_DestFirst(&self->common.anchor, &kartPos, &work->children[0]->position);
        Vec3_Copy(&work->previousTargetPosition, &work->children[0]->position);
        work->finished = 0;
        self->state = self->state + 1;
        break;
    case ITEM_STATE_ACTIVE:
        break;
    }
    ctrl = self->common.driver->itemBus;
    if ((ctrl->mask & 0x0100000000000000ULL) == 0) {
        work->finished = 1;
    }
    Vec3_Copy(&prev, &self->common.anchor);
    if (Item_AdvanceTrackedHomingState(work->children[0], &self->common.anchor.x, 1.0f) != 0) {
        work->finished = 1;
    }
    Vec3_Subtract_DestFirst(&moved, &self->common.anchor, &prev);
    Vec3_Subtract_DestFirst(&toTarget, &work->children[0]->position, &work->previousTargetPosition);
    Vec3_Add_DestFirst(&sum, &moved, &toTarget);
    Tornado_SetBusPosition(ctrl->position, sum.x, sum.y, sum.z);
    Vec3_Copy(&work->previousTargetPosition, &work->children[0]->position);
    if (work->finished != 0) {
        SpriteSlot_Container_Free(self);
    }
}
#pragma exceptions reset
