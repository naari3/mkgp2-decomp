/* ItemSecondaryLane::Handle and ItemEffectTable: what an item does to the kart
 * that uses it or is hit by it. Included by car.cpp. */
static inline unsigned char HIE_IsTibikkoOrGunyaRunning(ItemEffectTable *tbl) {
    if (tbl->effectItemId == ITEM_GUNYA_GUMMI) {
        return 1;
    }
    if (tbl->effectItemId == ITEM_TIBIKKO_GUSURI) {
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
    p = g_itemsUsableUnderTibikkoGunya;
    for (j = 0; j < 13; j++) {
        if (itemId == *p) {
            found2 = 1;
            break;
        }
        p++;
    }
    if (HIE_IsTibikkoOrGunyaRunning(this->owner->effectTable.p) == 1 && !found2) {
        return 1;
    }
    ok = 1;
    if (this->itemId >= 0) {
        this->Clear();
    }
    this->blend = 0.0f;
    switch (itemId) {
    case ITEM_DASH_KINOKO:
        ok = this->owner->ApplyBoost(5, 3.0f);
        break;
    case ITEM_STAR: case ITEM_PRINCESS_DRINK: case ITEM_SHELL_BODY: case ITEM_WARIO_CAR: case ITEM_TAMAGO_BODY: case ITEM_MIRACLE_KINOKO: case ITEM_STAR_BANANA: case ITEM_POWER_ESA: case ITEM_MONSTER_SHIELD:
        this->blend = 6.0f;
        ok = this->owner->CancelEffects();
        break;
    case ITEM_SPECIAL_COIN_M: case ITEM_SPECIAL_COIN_L: case ITEM_CAKE: case ITEM_NIKU: case ITEM_NINNIKU: case ITEM_MELON: case ITEM_GENKI_KINOKO: case ITEM_OISII_BANANA: case ITEM_FAIRY: case ITEM_MONSTER_ESA: case ITEM_EIYO_DRINK: case ITEM_MAME_DRINK:
        this->blend = 0.5f;
        ok = this->owner->CancelEffects();
        break;
    case ITEM_KYODAIKA_KINOKO:
        this->blend = 8.0f;
        this->owner->movement.p->scale = 1.5f;
        break;
    case 0x141:
        this->owner->CancelEffects();
        ok = this->owner->ApplyBoost(6, 3.0f);
        break;
    case ITEM_NURUNURU_KINOKO:
        this->blend = 8.0f;
        break;
    case ITEM_KYUUSYUU_KINOKO:
        this->blend = 8.0f;
        break;
    case 0x142:
        ok = this->owner->ApplyBoost(6, 3.0f);
        break;
    case ITEM_REIKONKA:
        this->blend = 5.0f;
        break;
    case ITEM_TOUMEI_KINOKO:
        this->blend = 8.0f;
        break;
    case ITEM_HEAVY_KINOKO:
        this->blend = 5.0f;
        break;
    case ITEM_HANSYA_SHIELD:
        this->blend = 5.0f;
        break;
    case ITEM_SHIELD:
        this->blend = 7.0f;
        break;
    case ITEM_HIGH_BEAM:
        this->blend = 10.0f;
        break;
    case ITEM_SUPER_STAR:
        this->blend = 10.0f;
        break;
    case ITEM_MAGNET:
        this->blend = 10.0f;
        break;
    case ITEM_UNIBO:
        this->blend = 5.0f;
        break;
    case ITEM_PUMP:
        this->blend = 10.0f;
        break;
    case ITEM_BANANA_TRAIN:
        this->blend = 10.0f;
        break;
    default:
        return 0;
    }
    if (!ok) {
        return 1;
    }
    this->itemId = itemId;
    TornadoEffect_SetPrimaryItemVisual(this->owner->tornado.p, this->itemId, 1);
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
    static const int kIgnored[1] = {62};
    const int *p = &kIgnored[1];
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
        float *pos = o->movement->orientation.m[3];
        msg.kind = id;
        msg.position.x = pos[0];
        msg.position.y = pos[1];
        msg.position.z = pos[2];
        o->ApplyIncomingItem(&msg, -1);
        return 1;
    }
    return ApplyTableEffect(sel, itemObj, duration);
}

/* The dash mushroom boosts; any other item with a row in sItemEffectDescs
 * starts that row's effect (OnHit) unless the kart is guarded. */
inline int ItemEffectTable::ApplyTableEffect(int itemId, void *itemObj, int duration) { /* 0x800501B0 size:0x140 */
    unsigned int n;
    ItemEffectDesc *desc;

    if (owner->stateBlock->guard.get()->IsActive() == 0 &&
        hitGuardFrames <= 0 && itemId == ITEM_DASH_KINOKO) {
        owner->ApplyBoost(5, 3.0f);
        return 2;
    }
    desc = (ItemEffectDesc *)sItemEffectDescs;
    for (n = 0; n < 0x3a; n++) {
        if ((unsigned char)(desc->itemId == itemId) == 1) {
            if (owner->stateBlock->guard.get()->IsActive() == 1 ||
                hitGuardFrames > 0) {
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
        TornadoEffect_ClearItemVisual(owner->tornado.get(), id);
        KartItemAudio_StopSEByItemId(owner->audio.get(), id);
        ItemEffectBus_ApplyItemEventClear(owner->driver->itemBus, id);
        EffectState_ReleaseAndClear(effectState);
        EffectSpeed_Stop(mediaReq);
        owner->camera.get()->SetHeightOffset(0.0f);
        lane->itemId = -1;
        lane->timer = -1;
        lane->desc = 0;
        lane->itemObj = 0;
        lane->mode = 0;
        lane->blend = 1.0f;
    }
    this->intensity10 *= -1.0f;
    ItemEffect_Dispatch(lane, this->owner, this->laneKindC, this->steering, this->speed, desc, itemId, itemObj, duration, this->intensity10);
    if (this->hitGuardFrames < desc->hitGuardFrames) {
        this->hitGuardFrames = desc->hitGuardFrames;
    }
    this->effectItemId = itemId;
    return 0;
}

inline void ItemEffect_Dispatch(ItemEffectLane *lane_, clCarObject *owner, unsigned char kind, struct EffectSteering *effectState, struct SpeedInitOwner *mediaReq, const ItemEffectDesc *desc, int itemId, void *itemObj, int duration, float intensity) { /* 0x80050410 size:0x53C */
    ItemEffectLane *lane = lane_;

    lane->itemId = itemId;
    lane->itemObj = itemObj;
    lane->desc = desc;
    if (duration < 0) {
        lane->timer = lane->desc->defaultDuration;
    } else {
        lane->timer = duration;
    }
    if (lane->desc->bySide == 1) {
        if (lane->itemObj != 0) {
            ItemObject *o = (ItemObject *)lane->itemObj;
            float mtx[16];
            float d[3];
            float dir[3];
            float *t = owner->movement.p->orientation.m[0];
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
                    if (t2 + sum < 0.0f) {
                        lane->blend = -1.0f;
                    } else {
                        lane->blend = 1.0f;
                    }
                }
            }
        } else {
            lane->blend = intensity;
        }
        if (lane->blend > 0.0f) {
            lane->mode = 1;
        } else {
            lane->mode = 2;
        }
    } else {
        lane->mode = 0;
        lane->blend = 1.0f;
    }

    if (lane->desc->slowsKart == 1) {
        KartMovement *mov;

        owner->ShakeWheel();
        mov = owner->movement.p;
        Car_ScaleSpeed(mov, 0.35f);
        if (owner->itemHitCooldown <= 0) {
            owner->movement.p->PitchUpAndLift(0.0f, 0.0f, 0.0f);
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
        steer = d2->steerKind;
        if (steer != 0 && kind != 0) {
            float scale = d2->steerScale;
            float prod = scale * blendv;
            switch (steer) {
            case ITEMSTEER_LOCK:
                EffectSteering_InitForLock(effectState, d2->steerDuration, prod);
                break;
            case ITEMSTEER_VIBRATE:
                EffectSteering_InitForVibrate(effectState, d2->steerDuration, prod, d2->steerArg1);
                break;
            case ITEMSTEER_VIBRATE_UNTIMED:
                EffectSteering_InitForVibrate_Untimed(effectState, d2->steerDuration, prod);
                break;
            case ITEMSTEER_VISCOSITY_UNIFORM:
                EffectSteering_InitForViscosity_Uniform(effectState, d2->steerDuration, prod, d2->steerArg1);
                break;
            case ITEMSTEER_VISCOSITY:
                EffectSteering_InitForViscosity(effectState, d2->steerDuration, prod, d2->steerArg1, d2->steerArg2, d2->steerArg3, d2->steerArg4);
                break;
            case ITEMSTEER_SPLIT:
                EffectSteering_InitForSplit(effectState, (int)scale, d2->steerDuration);
                break;
            case ITEMSTEER_SHAKE:
                EffectSteering_InitForShake(effectState, d2->steerDuration, prod, d2->steerArg1, d2->steerArg2);
                break;
            case ITEMSTEER_SCALE:
                EffectSteering_InitForScale(effectState, d2->steerDuration, scale);
                break;
            case ITEMSTEER_DELAY:
                EffectSteering_InitForDelay(effectState, (int)scale, d2->steerDuration);
                break;
            }
        }
        d2 = lane->desc;
        if (d2->speedKind != 0) {
            switch (d2->speedKind) {
            case ITEMSPEED_SPEED:
                EffectSpeed_ApplySpeedScale(mediaReq, d2->speedSeconds, d2->speedValue);
                break;
            case ITEMSPEED_GRIP:
                EffectSpeed_ApplyGripScale(mediaReq, d2->speedSeconds, d2->speedValue);
                break;
            }
        }
        {
            const ItemEffectDesc *d4 = lane->desc;
            int camk = d4->camKind;
            if (camk != 0 && kind != 0) {
                float fxTime = d4->camDuration;
                switch (camk) {
                case ITEMCAM_SPIN:
                    owner->camera.p->TriggerSpinFlash();
                    TornadoEffect_SetSquashY(owner->tornado.p, 0.5f);
                    break;
                case ITEMCAM_FADE: {
                    clScreenEffect *cam;
                    if ((cam = teSingleton<clScreenEffect>::ms_instance) == 0) {
                        cam = 0;
                    }
                    cam->Start(fxTime, SCREENFX_FADE);
                    break;
                }
                case ITEMCAM_FLASH: {
                    clScreenEffect *cam;
                    if ((cam = teSingleton<clScreenEffect>::ms_instance) == 0) {
                        cam = 0;
                    }
                    cam->Start(fxTime, SCREENFX_FLASH);
                    break;
                }
                }
            }
        }
        {
            const ItemEffectDesc *d5 = lane->desc;
            void *io = lane->itemObj;
            ItemEffectApplyFn fnp = d5->onApply;
            if (fnp != 0) {
                fnp(d5, owner, effectState, mediaReq, io, kind, 1);
            }
        }
    }
    {
        const ItemEffectDesc *d6 = lane->desc;
        void *io2 = lane->itemObj;
        if (d6->impactKind != 0 && io2 != 0) {
            switch (d6->impactKind) {
            case ITEMIMPACT_STOP: {
                KartMovement *mv2 = owner->movement.p;
                mv2->velocity.x = 0.0f;
                mv2->velocity.y = 0.0f;
                mv2->velocity.z = 0.0f;
                mv2->fallVelocity.x = 0.0f;
                mv2->fallVelocity.y = 0.0f;
                mv2->fallVelocity.z = 0.0f;
                mv2->movementOffset.x = 0.0f;
                mv2->movementOffset.y = 0.0f;
                mv2->movementOffset.z = 0.0f;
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

    if (this->hitGuardFrames > 0) {
        this->hitGuardFrames = this->hitGuardFrames - 1;
    }
    this->TickStatus();
    /* fakematch (byte offset): the lanes are walked through a view based at the table, 0x28 bytes before lanes[0], stepped by 0x18. natural: &this->lanes[i] / &this->lanes[n], or a cursor started at lanes and incremented. 12-27, lane 1: both change the code. this->lanes[i] / this->lanes[n] written out at every use (no row pointer) differs only in registers: the walker lands in r31 where the target has r27; the same with int i or i and expired declared first. */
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
                TornadoEffect_ClearItemVisual(own->tornado.get(), id);
                KartItemAudio_StopSEByItemId(own->audio.get(), id);
                ItemEffectBus_ApplyItemEventClear(own->driver->itemBus, id);
                EffectState_ReleaseAndClear(est);
                EffectSpeed_Stop(mreq);
                own->camera.get()->SetHeightOffset(0.0f);
                cursor->itemId = -1;
                cursor->timer = -1;
                cursor->desc = 0;
                cursor->itemObj = 0;
                cursor->mode = 0;
                cursor->blend = 1.0f;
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
                            steer = d2->steerKind;
                            if (steer != 0 && kc != 0) {
                                float scale = d2->steerScale;
                                float prod = scale * blendv;
                                switch (steer) {
                                case ITEMSTEER_LOCK:
                                    EffectSteering_InitForLock(est2, d2->steerDuration, prod);
                                    break;
                                case ITEMSTEER_VIBRATE:
                                    EffectSteering_InitForVibrate(est2, d2->steerDuration, prod, d2->steerArg1);
                                    break;
                                case ITEMSTEER_VIBRATE_UNTIMED:
                                    EffectSteering_InitForVibrate_Untimed(est2, d2->steerDuration, prod);
                                    break;
                                case ITEMSTEER_VISCOSITY_UNIFORM:
                                    EffectSteering_InitForViscosity_Uniform(est2, d2->steerDuration, prod, d2->steerArg1);
                                    break;
                                case ITEMSTEER_VISCOSITY:
                                    EffectSteering_InitForViscosity(est2, d2->steerDuration, prod, d2->steerArg1, d2->steerArg2, d2->steerArg3, d2->steerArg4);
                                    break;
                                case ITEMSTEER_SPLIT:
                                    EffectSteering_InitForSplit(est2, (int)scale, d2->steerDuration);
                                    break;
                                case ITEMSTEER_SHAKE:
                                    EffectSteering_InitForShake(est2, d2->steerDuration, prod, d2->steerArg1, d2->steerArg2);
                                    break;
                                case ITEMSTEER_SCALE:
                                    EffectSteering_InitForScale(est2, d2->steerDuration, scale);
                                    break;
                                case ITEMSTEER_DELAY:
                                    EffectSteering_InitForDelay(est2, (int)scale, d2->steerDuration);
                                    break;
                                }
                            }
                            d2 = other->desc;
                            if (d2->speedKind != 0) {
                                switch (d2->speedKind) {
                                case ITEMSPEED_SPEED:
                                    EffectSpeed_ApplySpeedScale(mreq2, d2->speedSeconds, d2->speedValue);
                                    break;
                                case ITEMSPEED_GRIP:
                                    EffectSpeed_ApplyGripScale(mreq2, d2->speedSeconds, d2->speedValue);
                                    break;
                                }
                            }
                            {
                                const ItemEffectDesc *d4 = other->desc;
                                int camk = d4->camKind;
                                if (camk != 0 && kc != 0) {
                                    float fxTime = d4->camDuration;
                                    switch (camk) {
                                    case ITEMCAM_SPIN:
                                        own2->camera.get()->TriggerSpinFlash();
                                        TornadoEffect_SetSquashY(own2->tornado.get(), 0.5f);
                                        break;
                                    case ITEMCAM_FADE: {
                                        clScreenEffect *cam;
                                        if ((cam = teSingleton<clScreenEffect>::ms_instance) == 0) {
                                            cam = 0;
                                        }
                                        cam->Start(fxTime, SCREENFX_FADE);
                                        break;
                                    }
                                    case ITEMCAM_FLASH: {
                                        clScreenEffect *cam;
                                        if ((cam = teSingleton<clScreenEffect>::ms_instance) == 0) {
                                            cam = 0;
                                        }
                                        cam->Start(fxTime, SCREENFX_FLASH);
                                        break;
                                    }
                                    }
                                }
                            }
                            {
                                const ItemEffectDesc *d5 = other->desc;
                                void *io = other->itemObj;
                                ItemEffectApplyFn fnp = d5->onApply;
                                if (fnp != 0) {
                                    fnp(d5, own2, est2, mreq2, io, kc, 0);
                                }
                            }
                        }
                        TornadoEffect_SetSecondaryItemVisual(own2->tornado.get(), other->itemId, 1);
                    }
                }
            }
        }
        cursor = (ItemLaneRunCursor *)((char *)cursor + 0x18);
    }
    if (expired == 2) {
        this->effectItemId = -1;
    }
}

static inline unsigned char KartItem_PlayLandingBoostSE(clCarObject *owner) {
    clRankLog *stats;

    if (!owner->movement.get()->TryJump(1.0f)) {
        return 0;
    }
    stats = teSingleton<clRankLog>::GetInstance();
    if (stats) {
        stats->IncTotalRaces(owner->kartSlot);
    }
    KartAudioChannel_PlaySE(owner->audio.get(), 0x56);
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
                TornadoEffect_SetSecondaryItemVisual(fx, 0x118, 1);
            }
        }
    }
    if (ItemBus_TestFlags(bus, 0x8ULL) == 1) {
        hit = 1;
        this->wheelWobbleFrames++;
        if (this->wheelWobbleFrames > 20) {
            this->wheelWobbleFrames = 0;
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
        this->squashPhase += 0.008333334f;
        if (this->squashPhase > 1.0f) {
            this->squashPhase -= 1.0f;
        }
        s = sin(3.1415927f * this->squashPhase);
        c = 1.0f - s;
        this->owner->camera.get()->SetHeightOffset(4.0f - 4.0f * c);
        c = 1.1f * c + 0.1f;
        s = 1.1f * s + 0.1f;
        TornadoEffect_SetScale(fx, 1, s, c, 1.0f);
    }
    if (ItemBus_TestFlags(bus, 0x2000000000000ULL) == 1) {
        this->landingSeTimer += 0.016666668f;
        if (this->landingSeTimer > 0.5f) {
            if (KartItem_PlayLandingBoostSE(this->owner) == 1) {
                this->landingSeTimer = 0.0f;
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
            teSingleton<clScreenEffect>::GetInstance()->Start(1.0f, 1);
        }
    }
}

int ItemEffectDesc_OnApply_MushroomBoost(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x8005125C size:0x88 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if (owner->stateBlock->guard.get()->IsActive() != 1) {
        KartAudioChannel_PlayVoice(owner->audio.get(), 5);
        KartAudioChannel_PlaySE(owner->audio.get(), 0x55);
        owner->fade.get()->Apply(5, 3.0f);
        owner->boosting = 1;
        owner->engineVolume = 0.858f;
    }
    /* target falls off without a return value on this path (r3 garbage) */
}

int ItemEffectDesc_OnApply_FreezeKartOrSlowdown(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051184 size:0xD8 */
    if (isPrimary == 0) {
        return desc->itemId;
    }
    if ((unsigned char)ItemObject_GetWorkByte((struct ItemObject *)itemObj, 0) == 0) {
        TornadoEffect_SetSquashY(owner->tornado.get(), 0.01f);
        EffectSpeed_ApplySpeedScale((struct SpeedInitOwner *)mediaReq, 0.1f, 0.6f);
    } else {
        KartMovement *mov;

        mov = owner->movement.get();
        mov->velocity.x = 0.0f;
        mov->velocity.y = 0.0f;
        mov->velocity.z = 0.0f;
        mov->fallVelocity.x = 0.0f;
        mov->fallVelocity.y = 0.0f;
        mov->fallVelocity.z = 0.0f;
        mov->movementOffset.x = 0.0f;
        mov->movementOffset.y = 0.0f;
        mov->movementOffset.z = 0.0f;
        (owner)->ApplyImpact(1, ((ItemObject *)itemObj)->position.x, ((ItemObject *)itemObj)->position.y, ((ItemObject *)itemObj)->position.z);
    }
    return desc->itemId;
}

/* The klaxon (ITEM_KLAXON) makes the kart jump. */
int ItemEffectDesc_OnApply_KlaxonJump(const ItemEffectDesc *desc, clCarObject *owner, void *effectState, void *mediaReq, void *itemObj, unsigned char kind, unsigned char isPrimary) { /* 0x80051100 size:0x84 */
    if (isPrimary == 1) {
        if (owner->movement.get()->TryJump(1.0f) != 0) {
            clRankLog *stats;

            if ((stats = teSingleton<clRankLog>::ms_instance) == 0) {
                stats = 0;
            }
            if (stats != 0) {
                stats->IncTotalRaces(owner->kartSlot);
            }
            KartAudioChannel_PlaySE(owner->audio.get(), 0x56);
        }
    }
    return desc->itemId;
}
