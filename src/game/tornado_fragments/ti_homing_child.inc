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
        Mtx44_GetTranslation_RowMajor(&kartPos.x, KartDriver_GetKartRootMtx(TI_PTR(self->work, 0x98)));
        Vec3_Subtract_DestFirst(Tornado_Anchor(self), &kartPos.x, &work->children[0]->position.x);
        Vec3_Copy(Tornado_PreviousTargetPosition(self), &work->children[0]->position.x);
        work->finished = 0;
        self->state = self->state + 1;
        break;
    case 1:
        break;
    }
    ctrl = ((KartDriver *)TI_PTR(self->work, 0x98))->itemBus;
    if ((ctrl->mask & 0x0100000000000000ULL) == 0) {
        work->finished = 1;
    }
    Vec3_Copy(&prev.x, Tornado_Anchor(self));
    if (Item_AdvanceTrackedHomingState(work->children[0], Tornado_Anchor(self), lbl_806D6260) != 0) {
        work->finished = 1;
    }
    Vec3_Subtract_DestFirst(&moved.x, Tornado_Anchor(self), &prev.x);
    Vec3_Subtract_DestFirst(&toTarget.x, &work->children[0]->position.x, Tornado_PreviousTargetPosition(self));
    Vec3_Add_DestFirst(&sum.x, &moved.x, &toTarget.x);
    Tornado_SetBusPosition(ctrl->position, sum.x, sum.y, sum.z);
    Vec3_Copy(Tornado_PreviousTargetPosition(self), &work->children[0]->position.x);
    if (work->finished != 0) {
        SpriteSlot_Container_Free(self);
    }
}
#pragma exceptions reset
