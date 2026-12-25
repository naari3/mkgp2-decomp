/* ItemSecondaryLane::Handle and ItemEffectTable: what an item does to the kart
 * that uses it or is hit by it. Included by car.cpp twice (see there). */
#ifndef CAR_ITEM_APPLY_FUNCTIONS
/* ApplyBoost__11clCarObjectFif's text again, expanded in
 * ItemSecondaryLane::Handle and ItemEffectTable::GenericHandler. */
static inline unsigned char Car_ApplyBoost(clCarObject *self, int id, float amount) {
    if (self->stateBlock->guard.get()->IsActive() == 1) {
        return 0;
    }
    SoundObj_PlaySE(self->audio.get(), 0x5);
    SoundObj_PlaySE_Direct(self->audio.get(), 0x55);
    self->fade.get()->Apply(id, amount);
    self->boosting = 1;
    self->engineVolume = lbl_806D26F4;
    return 1;
}

/* CancelEffects__11clCarObjectFv's text again, expanded three times in
 * Handle__17ItemSecondaryLaneFi. */
static inline int HIE_Cancel(clCarObject *self) {
    self->stateBlock->ClearActive();
    self->effectTable->Clear();
    ItemEffectBus_ClearMask(self->driver.p->itemBus, 0xFFFFFFFFFFFFFFFFULL);
    SoundObj_PlaySE_Direct(self->audio.p, 0x64);
    return 1;
}

static inline unsigned char HIE_IsRunKind(ItemEffectTable *tbl) {
    if (tbl->run18 == 0x98) {
        return 1;
    }
    if (tbl->run18 == 0x92) {
        return 1;
    }
    return 0;
}

inline int ItemSecondaryLane::Handle(int itemId) { /* 0x8004F858 size:0x7B8  Handle__17ItemSecondaryLaneFi */
    unsigned char found;
    unsigned int i;
    unsigned char found2;
    short *p;
    int j;
    unsigned char ok;

    found = 0;
    for (i = 0; i < 38; i++) {
        if (itemId == (int)sHandledEffectItems[i]) {
            found = 1;
            break;
        }
    }
    if (!found) {
        return 0;
    }
    if (this->owner->stateBlock.p->guard.p->IsActive() == 1) {
        return 1;
    }
    found2 = 0;
    p = CarObject_HandleItemEffect_data_803F75D0;
    for (j = 0; j < 13; j++) {
        if (itemId == *p) {
            found2 = 1;
            break;
        }
        p++;
    }
    if (HIE_IsRunKind(this->owner->effectTable.p) == 1 && !found2) {
        return 1;
    }
    ok = 1;
    if (this->itemId >= 0) {
        this->Clear();
    }
    this->blend = lbl_806D26EC;
    switch (itemId) {
    case 0x17:
        ok = Car_ApplyBoost(this->owner, 5, lbl_806D26F0);
        break;
    case 0x24: case 0x15: case 0x1F: case 0x1E: case 0x20: case 0x16: case 0x10: case 0x0E: case 0x28:
        this->blend = *(float *)&lbl_806D26F8;
        ok = HIE_Cancel(this->owner);
        break;
    case 0x26: case 0x25: case 0x0C: case 0x14: case 0x0D: case 0x11: case 0x18: case 0x13: case 0x27: case 0x0F: case 0x8B: case 0x91:
        this->blend = lbl_806D2700;
        ok = HIE_Cancel(this->owner);
        break;
    case 0x19:
        this->blend = 8.0f;
        this->owner->movement.p->scale = lbl_806D2708;
        break;
    case 0x141:
        HIE_Cancel(this->owner);
        ok = Car_ApplyBoost(this->owner, 6, lbl_806D26F0);
        break;
    case 0x1B:
        this->blend = 8.0f;
        break;
    case 0x1A:
        this->blend = 8.0f;
        break;
    case 0x142:
        ok = Car_ApplyBoost(this->owner, 6, lbl_806D26F0);
        break;
    case 0x21:
        this->blend = *(float *)&lbl_806D270C;
        break;
    case 0x1C:
        this->blend = 8.0f;
        break;
    case 0x1D:
        this->blend = *(float *)&lbl_806D270C;
        break;
    case 0x23:
        this->blend = *(float *)&lbl_806D270C;
        break;
    case 0x22:
        this->blend = *(float *)&lbl_806D2710;
        break;
    case 0x52:
        this->blend = lbl_806D2714;
        break;
    case 0x99:
        this->blend = lbl_806D2714;
        break;
    case 0x9A:
        this->blend = lbl_806D2714;
        break;
    case 0x8C:
        this->blend = *(float *)&lbl_806D270C;
        break;
    case 0x9D:
        this->blend = lbl_806D2714;
        break;
    case 0x9B:
        this->blend = lbl_806D2714;
        break;
    default:
        return 0;
    }
    if (!ok) {
        return 1;
    }
    this->itemId = itemId;
    TornadoEffect_ApplyItemVisual_Compact(this->owner->tornado.p, this->itemId, 1);
    KartItemAudio_PlayThrowConfirmSE(this->owner->audio.p, this->itemId);
    ItemEffectBus_ApplyItemConfirm(this->owner->driver.p->itemBus, this->itemId);
    return 2;
}

inline int ItemEffectTable::Apply(int itemId, void *itemObj, int duration) { /* 0x80050010 size:0x20  Apply__15ItemEffectTableFiPvi */
    return this->SelectAndDispatch(itemId, itemObj, duration);
}

/* Matched (GC/2.6, compiler-emitted extab): the remap scan is an inline
 * returning the pick (keeps the sel<0 branch pair), the ignore-list scan is
 * `while (p--, n-- > 0)` over a 1-entry table, and the owner message send
 * is a real virtual call (slot 0x34) so the vtable temp is r12/r12. */
C_REGION_END
static inline int RemapPick(const ItemRemapEntry *e, int itemId, void *itemObj) {
    if (itemId != e->itemId) return -1;
    switch (e->type) {
    case 0:
        return e->values[HSD_Randi(e->count)];
    case 1:
        if (itemObj == 0) return e->values[0];
        {
            int b = (unsigned char)ItemObject_GetWorkByte((struct ItemObject *)itemObj, 0);
            if (b < 0 || b >= e->count) b = 0;
            return e->values[b];
        }
    default:
        return e->values[0];
    }
}
static inline int RemapItem(int itemId, void *itemObj) {
    const ItemRemapEntry *e = sItemRemapTable;
    int n = 7;
    do {
        int s = RemapPick(e, itemId, itemObj);
        if (s >= 0) return s;
        e++;
    } while (--n > 0);
    return itemId;
}
static inline int FindIgnored(int id) {
    const int *p = &lbl_806D26E0[1];
    int n = 1;
    while (p--, n-- > 0) {
        if (id == *p) return id;
    }
    return -1;
}
inline int ItemEffectTable::SelectAndDispatch(int itemId, void *itemObj, int duration) { /* 0x80050030 size:0x180  SelectAndDispatch__15ItemEffectTableFiPvi */
    int sel = RemapItem(itemId, itemObj);
    int id = FindIgnored(sel);
    if (id != -1) {
        ItemObject msg;
        clCarObject *o = this->owner;
        float *pos = o->movement->orientation[3];
        msg.kind = id;
        msg.position.x = pos[0];
        msg.position.y = pos[1];
        msg.position.z = pos[2];
        o->ApplyIncomingItem(&msg, -1);
        return 1;
    }
    return GenericHandler(sel, itemObj, duration);
}

inline int ItemEffectTable::GenericHandler(int itemId, void *itemObj, int duration) { /* 0x800501B0 size:0x140 GenericHandler__15ItemEffectTableFiPvi */
    unsigned int n;
    ItemEffectDesc *desc;

    if (owner->stateBlock->guard.get()->IsActive() == 0 &&
        run14 <= 0 && itemId == ITEM_DASH_KINOKO) {
        Car_ApplyBoost(owner, 5, lbl_806D26F0);
        return 2;
    }
    desc = (ItemEffectDesc *)sItemEffectDescs;
    for (n = 0; n < 0x3a; n++) {
        if ((unsigned char)(desc->itemId == itemId) == 1) {
            if (owner->stateBlock->guard.get()->IsActive() == 1 ||
                run14 > 0) {
                return 2;
            }
            return OnHit(desc, itemId, itemObj, duration);
        }
        desc++;
    }
    return 1;
}

/* GC/2.6 (TU setting) hoists the desc->laneIdx load into the prologue. */
inline int ItemEffectTable::OnHit(const ItemEffectDesc *desc, int itemId, void *itemObj, int duration) { /* 0x800502F0 size:0x120  OnHit__15ItemEffectTableFPC14ItemEffectDesciPvi */
    clCarObject *owner;
    struct EffectSteering *effectState;
    struct SpeedInitOwner *mediaReq;
    int id;
    ItemEffectLane *lane;
    mediaReq = this->speed;
    lane = &this->lanes[desc->laneIdx];
    effectState = this->steering;
    owner = this->owner;
    id = lane->itemId;
    if (id >= 0) {
        TornadoEffect_ApplyItemVisual_Primary(owner->tornado.get(), id);
        KartItemAudio_StopSEByItemId(owner->audio.get(), id);
        ItemEffectBus_ApplyItemEventClear(owner->driver->itemBus, id);
        EffectState_ReleaseAndClear(effectState);
        MediaBoard_SendAndCheck(mediaReq);
        ShadowBillboard_SetHeightOffset(owner->camera.get(), lbl_806D26EC);
        lane->itemId = -1;
        lane->itemKind = -1;
        lane->state8 = 0;
        lane->stateC = 0;
        lane->state10 = 0;
        lane->blend = lbl_806D26FC;
    }
    this->intensity10 *= -1.0f;
    ItemEffect_Dispatch(lane, this->owner, this->laneKindC, this->steering, this->speed, desc, itemId, itemObj, duration, this->intensity10);
    if (this->run14 < desc->priorityC) {
        this->run14 = desc->priorityC;
    }
    this->run18 = itemId;
    return 0;
}

inline void ItemEffect_Dispatch(ItemEffectLane *lane_, clCarObject *owner, unsigned char kind, struct EffectSteering *effectState, struct SpeedInitOwner *mediaReq, const ItemEffectDesc *desc, int itemId, void *itemObj, int duration, float intensity) { /* 0x80050410 size:0x53C */
    ItemEffectLaneRun *lane = (ItemEffectLaneRun *)lane_;

    lane->itemId = itemId;
    lane->itemObj = itemObj;
    lane->desc = desc;
    if (duration < 0) {
        lane->timer = lane->desc->duration10;
    } else {
        lane->timer = duration;
    }
    if (lane->desc->kind14 == 1) {
        if (lane->itemObj != 0) {
            ItemObject *o = (ItemObject *)lane->itemObj;
            float mtx[16];
            float d[3];
            float dir[3];
            float *t = owner->movement.p->orientation[0];
            int i;
            for (i = 0; i < 16; i++) mtx[i] = t[i];
            {
                float *q = mtx;
                float *pd = d;
                float *pr = dir;
                {
                    float dy = o->position.y - q[13];
                    float dx = o->position.x - q[12];
                    float dz = o->position.z - q[14];
                    pd[0] = dx; pd[1] = dy; pd[2] = dz;
                }
                pr[0] = q[0]; pr[1] = q[1]; pr[2] = q[2];
                {
                    float t0 = pd[0] * pr[0];
                    float t1 = pd[1] * pr[1];
                    float sum = t0 + t1;
                    float t2 = pd[2] * pr[2];
                    if (t2 + sum < lbl_806D26EC) {
                        lane->blend = -1.0f;
                    } else {
                        lane->blend = lbl_806D26FC;
                    }
                }
            }
        } else {
            lane->blend = intensity;
        }
        if (lane->blend > lbl_806D26EC) {
            lane->mode = 1;
        } else {
            lane->mode = 2;
        }
    } else {
        lane->mode = 0;
        lane->blend = lbl_806D26FC;
    }

    if (lane->desc->strPcbKind8 == 1) {
        KartMovement *mov;
        float sp;

        if (owner->isPlayer != 0) {
            StrPcb_StartShake(StrPcb_GetInstance(), 0xc, 2, -1.0f);
        }
        mov = owner->movement.p;
        mov->velocity.x = mov->velocity.x * lbl_806D2718;
        mov->velocity.y = mov->velocity.y * lbl_806D2718;
        mov->velocity.z = mov->velocity.z * lbl_806D2718;
        {
            float ref;
            sp = lbl_806D2718 * mov->progress;
            ref = mov->speedTable[mov->speedClass].maxProgress;
            if (sp > ref) sp = ref;
            mov->progress = sp;
        }
        if (owner->itemHitCooldown <= 0) {
            KartMovement_PitchUpAndLift(owner->movement.p, lbl_806D26EC, lbl_806D26EC, lbl_806D26EC);
            owner->itemHitCooldown = 0x2d;
        }
    } else {
        if (owner->itemHitCooldown <= 0) {
            owner->itemHitCooldown = 0x2d;
        }
    }

    if (lane->timer >= 0 && lane->itemId >= 0) {
        const ItemEffectDesc *d2;
        float blendv;
        int steer;

        d2 = lane->desc;
        blendv = lane->blend;
        steer = d2->steerKind18;
        if (steer != 0 && kind != 0) {
            float sc20 = d2->steerScale20;
            float prod = sc20 * blendv;
            switch (steer) {
            case 1:
                EffectSteering_InitForLock(effectState, d2->steerParam1c, prod);
                break;
            case 2:
                EffectSteering_InitForVibrate(effectState, d2->steerParam1c, prod, d2->steerParam24);
                break;
            case 3:
                EffectSteering_InitForVibrate_Sub(effectState, d2->steerParam1c, prod);
                break;
            case 4:
                EffectSteering_InitForViscosity_Uniform(effectState, d2->steerParam1c, prod, d2->steerParam24);
                break;
            case 5:
                EffectSteering_InitForViscosity(effectState, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28, d2->steerParam2c, d2->steerParam30);
                break;
            case 6:
                EffectSteering_InitForSplit(effectState, (int)sc20, d2->steerParam1c);
                break;
            case 7:
                EffectSteering_InitForShake(effectState, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28);
                break;
            case 8:
                EffectSteering_InitForScale(effectState, d2->steerParam1c, sc20);
                break;
            case 9:
                EffectSteering_InitForDelay(effectState, (int)sc20, d2->steerParam1c);
                break;
            }
        }
        d2 = lane->desc;
        if (d2->speedKind34 != 0) {
            switch (d2->speedKind34) {
            case 1:
                EffectSpeed_ApplySpeedScale(mediaReq, d2->speedParam38, d2->speedParam3c);
                break;
            case 2:
                InterpolationStep(mediaReq, d2->speedParam38, d2->speedParam3c);
                break;
            }
        }
        {
            const ItemEffectDesc *d4 = lane->desc;
            int camk = d4->camKind40;
            if (camk != 0 && kind != 0) {
                float f44 = d4->camParam44;
                switch (camk) {
                case 3:
                    ShadowBillboard_TriggerSpinFlash(owner->camera.p);
                    TornadoEffect_SetColorY(owner->tornado.p, lbl_806D2700);
                    break;
                case 1: {
                    clScreenEffect *cam;
                    if ((cam = g_screenEffect) == 0) {
                        cam = 0;
                    }
                    CameraEffect_Apply(cam, f44, 1);
                    break;
                }
                case 2: {
                    clScreenEffect *cam;
                    if ((cam = g_screenEffect) == 0) {
                        cam = 0;
                    }
                    CameraEffect_Apply(cam, f44, 3);
                    break;
                }
                }
            }
        }
        {
            const ItemEffectDesc *d5 = lane->desc;
            void *io = lane->itemObj;
            ItemEffectApplyFn fnp = d5->onApply50;
            if (fnp != 0) {
                fnp(d5, owner, effectState, mediaReq, io, kind, 1);
            }
        }
    }
    {
        const ItemEffectDesc *d6 = lane->desc;
        void *io2 = lane->itemObj;
        if (d6->impactKind48 != 0 && io2 != 0) {
            switch (d6->impactKind48) {
            case 1: {
                KartMovement *mv2 = owner->movement.p;
                mv2->velocity.x = lbl_806D26EC;
                mv2->velocity.y = lbl_806D26EC;
                mv2->velocity.z = lbl_806D26EC;
                mv2->fallVelocity.x = lbl_806D26EC;
                mv2->fallVelocity.y = lbl_806D26EC;
                mv2->fallVelocity.z = lbl_806D26EC;
                mv2->movementOffset.x = lbl_806D26EC;
                mv2->movementOffset.y = lbl_806D26EC;
                mv2->movementOffset.z = lbl_806D26EC;
                (owner)->ApplyImpact(1, ((ItemObject *)io2)->position.x, ((ItemObject *)io2)->position.y, ((ItemObject *)io2)->position.z);
                break;
            }
            }
        }
    }
}

inline void ItemEffectTable::TickLanes() { /* 0x8005094C size:0x3A4  TickLanes__15ItemEffectTableFv */
    clCarObject *own2;
    clCarObject *own;
    struct EffectSteering *est2;
    struct EffectSteering *est;
    struct SpeedInitOwner *mreq2;
    struct SpeedInitOwner *mreq;
    unsigned char kc;
    ItemLaneRunCursor *cursor;
    int id;
    ItemLaneRunCursor *other;
    unsigned int expired;
    unsigned int i;

    if (this->run14 > 0) {
        this->run14 = this->run14 - 1;
    }
    this->TickStatus();
    cursor = (ItemLaneRunCursor *)this;
    expired = 0;
    for (i = 0; i < 2; i++) {
        int state;

        if (cursor->itemId < 0) {
            state = 0;
        } else if (cursor->timer > 0 && (cursor->timer = cursor->timer - 1, cursor->timer <= 0)) {
            state = 2;
        } else {
            state = 1;
        }
        if (state != 1) {
            expired += 1;
        }
        if (state == 2) {
            id = cursor->itemId;
            mreq = this->speed;
            est = this->steering;
            own = this->owner;
            if (id >= 0) {
                TornadoEffect_ApplyItemVisual_Primary(own->tornado.get(), id);
                KartItemAudio_StopSEByItemId(own->audio.get(), id);
                ItemEffectBus_ApplyItemEventClear(own->driver->itemBus, id);
                EffectState_ReleaseAndClear(est);
                MediaBoard_SendAndCheck(mreq);
                ShadowBillboard_SetHeightOffset(own->camera.get(), lbl_806D26EC);
                cursor->itemId = -1;
                cursor->timer = -1;
                cursor->desc = 0;
                cursor->itemObj = 0;
                cursor->mode = 0;
                cursor->blend = lbl_806D26FC;
            }
            {
                int n = i - 1;
                if (n >= 0) {
                    kc = this->laneKindC;
                    mreq2 = this->speed;
                    est2 = this->steering;
                    other = (ItemLaneRunCursor *)((char *)this + n * 0x18);
                    own2 = this->owner;
                    if (other->itemId >= 0) {
                        if (other->timer >= 0 && other->itemId >= 0) {
                            const ItemEffectDesc *d2;
                            float blendv;
                            int steer;

                            d2 = other->desc;
                            blendv = other->blend;
                            steer = d2->steerKind18;
                            if (steer != 0 && kc != 0) {
                                float sc20 = d2->steerScale20;
                                float prod = sc20 * blendv;
                                switch (steer) {
                                case 1:
                                    EffectSteering_InitForLock(est2, d2->steerParam1c, prod);
                                    break;
                                case 2:
                                    EffectSteering_InitForVibrate(est2, d2->steerParam1c, prod, d2->steerParam24);
                                    break;
                                case 3:
                                    EffectSteering_InitForVibrate_Sub(est2, d2->steerParam1c, prod);
                                    break;
                                case 4:
                                    EffectSteering_InitForViscosity_Uniform(est2, d2->steerParam1c, prod, d2->steerParam24);
                                    break;
                                case 5:
                                    EffectSteering_InitForViscosity(est2, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28, d2->steerParam2c, d2->steerParam30);
                                    break;
                                case 6:
                                    EffectSteering_InitForSplit(est2, (int)sc20, d2->steerParam1c);
                                    break;
                                case 7:
                                    EffectSteering_InitForShake(est2, d2->steerParam1c, prod, d2->steerParam24, d2->steerParam28);
                                    break;
                                case 8:
                                    EffectSteering_InitForScale(est2, d2->steerParam1c, sc20);
                                    break;
                                case 9:
                                    EffectSteering_InitForDelay(est2, (int)sc20, d2->steerParam1c);
                                    break;
                                }
                            }
                            d2 = other->desc;
                            if (d2->speedKind34 != 0) {
                                switch (d2->speedKind34) {
                                case 1:
                                    EffectSpeed_ApplySpeedScale(mreq2, d2->speedParam38, d2->speedParam3c);
                                    break;
                                case 2:
                                    InterpolationStep(mreq2, d2->speedParam38, d2->speedParam3c);
                                    break;
                                }
                            }
                            {
                                const ItemEffectDesc *d4 = other->desc;
                                int camk = d4->camKind40;
                                if (camk != 0 && kc != 0) {
                                    float f44 = d4->camParam44;
                                    switch (camk) {
                                    case 3:
                                        ShadowBillboard_TriggerSpinFlash(own2->camera.get());
                                        TornadoEffect_SetColorY(own2->tornado.get(), lbl_806D2700);
                                        break;
                                    case 1: {
                                        clScreenEffect *cam;
                                        if ((cam = g_screenEffect) == 0) {
                                            cam = 0;
                                        }
                                        CameraEffect_Apply(cam, f44, 1);
                                        break;
                                    }
                                    case 2: {
                                        clScreenEffect *cam;
                                        if ((cam = g_screenEffect) == 0) {
                                            cam = 0;
                                        }
                                        CameraEffect_Apply(cam, f44, 3);
                                        break;
                                    }
                                    }
                                }
                            }
                            {
                                const ItemEffectDesc *d5 = other->desc;
                                void *io = other->itemObj;
                                ItemEffectApplyFn fnp = d5->onApply50;
                                if (fnp != 0) {
                                    fnp(d5, own2, est2, mreq2, io, kc, 0);
                                }
                            }
                        }
                        TornadoEffect_ApplyItemVisual_Secondary(own2->tornado.get(), other->itemId, 1);
                    }
                }
            }
        }
        cursor = (ItemLaneRunCursor *)((char *)cursor + 0x18);
    }
    if (expired == 2) {
        this->run18 = -1;
    }
}

static inline unsigned char KartItem_PlayLandingBoostSE(clCarObject *owner) {
    clRankLog *stats;

    if (!owner->movement.get()->TryJump(1.0f)) {
        return 0;
    }
    stats = SINGLETON_INSTANCE(g_rankLog);
    if (stats) {
        TitleStats_IncTotalRaces(stats, owner->kartSlot);
    }
    SoundObj_PlaySE_Direct(owner->audio.get(), 0x56);
    return 1;
}

inline void ItemEffectTable::TickStatus() { /* 0x80050CF0 size:0x410  TickStatus__15ItemEffectTableFv */
    ItemEffectBus *bus;
    TornadoEffect *fx;
    unsigned char hit;
    float s;
    float c;

    bus = this->owner->driver->itemBus;
    fx = this->owner->tornado.p; /* the member itself: get() here makes fx and the bus trade r30/r31 */
    {
        unsigned long long fl = bus->mask;
        if (Flags_Test(fl, 0x200000ULL) == 1 && Flags_Test(fl, 0x4000000000000000ULL) == 1) {
            if (this->Apply(0x118, 0, -1) == 0) {
                TornadoEffect_ApplyItemVisual_Secondary(fx, 0x118, 1);
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x8ULL) == 1) {
        hit = 1;
        this->run1c++;
        if (this->run1c > 20) {
            this->run1c = 0;
            if (HSD_Randf() < 0.5f) {
                hit = 0;
            }
            if (hit == 1) {
                TornadoEffect_TriggerWheelScaleAnim(fx, 1.5f);
                EffectSteering_SetInputViscosityTarget(this->steering, 1.0f);
            } else {
                TornadoEffect_TriggerWheelScaleAnim(fx, 0.5f);
                EffectSteering_SetInputViscosityTarget(this->steering, 0.0f);
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x100000000000ULL) == 1) {
        this->runBlend20 += 0.008333334f;
        if (this->runBlend20 > 1.0f) {
            this->runBlend20 -= 1.0f;
        }
        s = sin(3.1415927f * this->runBlend20);
        c = 1.0f - s;
        ShadowBillboard_SetHeightOffset(this->owner->camera.get(), 4.0f - 4.0f * c);
        c = 1.1f * c + 0.1f;
        s = 1.1f * s + 0.1f;
        TornadoEffect_SetColorRGBLerp(fx, 1, s, c, 1.0f);
    }
    if (ItemBus_TestFlags(bus, 0x2000000000000ULL) == 1) {
        this->runBlend24 += 0.016666668f;
        if (this->runBlend24 > 0.5f) {
            if (KartItem_PlayLandingBoostSE(this->owner) == 1) {
                this->runBlend24 = 0.0f;
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x2000000000000000ULL) == 1) {
        if (!EffectState_HasContent(this->steering)) {
            this->intensity10 *= -1.0f;
            EffectSteering_InitForVibrate(this->steering, 1.0f, 0.8f * this->intensity10, 0.05f);
        }
    }
    if (ItemBus_TestFlags(bus, 0x1000000000000000ULL) == 1) {
        if (this->laneKindC == 1) {
            CameraEffect_Apply(SINGLETON_INSTANCE(g_screenEffect), 1.0f, 1);
        }
    }
}

#else
int ItemEffectDesc_OnApply_BoostLandingSE(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051100 size:0x84 */
    if (isPrimary == 1) {
        if (owner->movement.get()->TryJump(lbl_806D26FC) != 0) {
            clRankLog *stats;

            if ((stats = g_rankLog) == 0) {
                stats = 0;
            }
            if (stats != 0) {
                TitleStats_IncTotalRaces(stats, owner->kartSlot);
            }
            SoundObj_PlaySE_Direct(owner->audio.get(), 0x56);
        }
    }
    return desc->itemId;
}

int ItemEffectDesc_OnApply_FreezeKartOrSlowdown(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051184 size:0xD8 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if ((unsigned char)ItemObject_GetWorkByte((struct ItemObject *)itemObj, 0) == 0) {
        TornadoEffect_SetColorY(owner->tornado.get(), lbl_806D27EC);
        EffectSpeed_ApplySpeedScale((struct SpeedInitOwner *)mediaReq, lbl_806D26E8, lbl_806D2738);
    } else {
        KartMovement *mov;

        mov = owner->movement.get();
        mov->velocity.x = lbl_806D26EC;
        mov->velocity.y = lbl_806D26EC;
        mov->velocity.z = lbl_806D26EC;
        mov->fallVelocity.x = lbl_806D26EC;
        mov->fallVelocity.y = lbl_806D26EC;
        mov->fallVelocity.z = lbl_806D26EC;
        mov->movementOffset.x = lbl_806D26EC;
        mov->movementOffset.y = lbl_806D26EC;
        mov->movementOffset.z = lbl_806D26EC;
        (owner)->ApplyImpact(1, ((ItemObject *)itemObj)->position.x, ((ItemObject *)itemObj)->position.y, ((ItemObject *)itemObj)->position.z);
    }
    return desc->itemId;
}

int ItemEffectDesc_OnApply_MushroomBoost(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x8005125C size:0x88 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if (owner->stateBlock->guard.get()->IsActive() != 1) {
        SoundObj_PlaySE(owner->audio.get(), 5);
        SoundObj_PlaySE_Direct(owner->audio.get(), 0x55);
        owner->fade.get()->Apply(5, lbl_806D26F0);
        owner->boosting = 1;
        owner->engineVolume = lbl_806D26F4;
    }
    /* target falls off without a return value on this path (r3 garbage) */
}

#endif
