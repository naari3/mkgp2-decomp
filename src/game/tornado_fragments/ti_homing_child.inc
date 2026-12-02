extern const float lbl_806D6260;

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
    case 0:
        Mtx44_GetTranslation_RowMajor(&kartPos.x, KartDriver_GetKartRootMtx(self->common.driver));
        Vec3_Subtract_DestFirst(&self->common.anchor.x, &kartPos.x, &work->children[0]->position.x);
        Vec3_Copy(&work->previousTargetPosition.x, &work->children[0]->position.x);
        work->finished = 0;
        self->state = self->state + 1;
        break;
    case 1:
        break;
    }
    ctrl = self->common.driver->itemBus;
    if ((ctrl->mask & 0x0100000000000000ULL) == 0) {
        work->finished = 1;
    }
    Vec3_Copy(&prev.x, &self->common.anchor.x);
    if (Item_AdvanceTrackedHomingState(work->children[0], &self->common.anchor.x, lbl_806D6260) != 0) {
        work->finished = 1;
    }
    Vec3_Subtract_DestFirst(&moved.x, &self->common.anchor.x, &prev.x);
    Vec3_Subtract_DestFirst(&toTarget.x, &work->children[0]->position.x, &work->previousTargetPosition.x);
    Vec3_Add_DestFirst(&sum.x, &moved.x, &toTarget.x);
    Tornado_SetBusPosition(ctrl->position, sum.x, sum.y, sum.z);
    Vec3_Copy(&work->previousTargetPosition.x, &work->children[0]->position.x);
    if (work->finished != 0) {
        SpriteSlot_Container_Free(self);
    }
}
#pragma exceptions reset
