/* ItemStateBlock: the items that take the kart over for a while (explosion,
 * trap, projectile, boss grab, tornado). Included by car.cpp. */
/* The row of an item in one of the tables, or -1. */
template <class T>
int ItemTable_Find(const T *tbl, int count, int itemId) {
    int i;
    for (i = 0; i < count; i++) {
        if (tbl->id == itemId) {
            return i;
        }
        tbl++;
    }
    return -1;
}

static inline void ItemVecSet(float *v, float x, float y, float z) { v[0] = x; v[1] = y; v[2] = z; }

inline int ItemStateBlock::TryStart(int itemId, void *source) { /* 0x800512E4 size:0x20  TryStart__14ItemStateBlockFiPv */
    return this->TryStartByCategory(itemId, source);
}

/* The category tables are file-local .rodata (see the definitions near the
 * top), so the table walk is addressed off the section anchor
 * (addi r0,r31,K; add; lwz 4/8). The boss-grab branch is an inline: inlining
 * it makes MWCC give the idx<<4 offset r29 and the billboard r27. */
static inline void TryStartBossGrab(ItemStateBlock *self, void *source, int idx) {
    clPlayCamera *bb2;
    ItemEffect_BossGrab(self->guard.get(), self->owner->movement->orientation[0], source, sBossGrabItems[idx].valA);
    bb2 = self->owner->camera.get();
    ShadowBillboard_SetHoldMode(bb2, 4);
    {
        Vec3c vg;
        {
            KartMovement *m3 = self->owner->movement.get();
            float gz, gy, gx;
            gz = m3->orientation[3][2];
            gy = m3->orientation[3][1];
            gx = m3->orientation[3][0];
            vg.x = gx;
            vg.y = gy;
            vg.z = gz;
        }
        ShadowBillboard_SetFixedPosition(bb2, &vg);
    }
    self->owner->ShakeWheel();
    {
        KartMovement *m4 = self->owner->movement.get();
        m4->velocity.x = 0.0f;
        m4->velocity.y = 0.0f;
        m4->velocity.z = 0.0f;
        m4->fallVelocity.x = 0.0f;
        m4->fallVelocity.y = 0.0f;
        m4->fallVelocity.z = 0.0f;
        m4->movementOffset.x = 0.0f;
        m4->movementOffset.y = 0.0f;
        m4->movementOffset.z = 0.0f;
    }
    self->activeId = sBossGrabItems[idx].valB;
    self->activeFlag = sBossGrabItems[idx].valC;
}
inline int ItemStateBlock::TryStartByCategory(int itemId, void *source) { /* 0x80051304 size:0x344  TryStartByCategory__14ItemStateBlockFiPv */
    int idx;

    idx = ItemTable_Find(sProjectileItems, 0x1a, itemId);
    if (idx >= 0) {
        if (this->curItemId >= 0) {
            return 2;
        }
        if (itemId == ITEM_BLOCK_M || itemId == ITEM_BLOCK_L) {
            int st = this->owner->driver->chara;
            if (st == CHARA_MARIO || st == CHARA_LUIGI) {
                return 2;
            }
        }
        this->curItemId = itemId;
        this->Projectile(idx, source);
        return 0;
    }
    idx = ItemTable_Find(sTrapItems, 0xb, itemId);
    if (idx >= 0) {
        if (this->curItemId >= 0) {
            return 2;
        }
        this->curItemId = itemId;
        this->Trap(idx, source);
        return 0;
    }
    idx = ItemTable_Find(sExplosionItems, 0x9, itemId);
    if (idx >= 0) {
        if (this->curItemId >= 0) {
            return 2;
        }
        this->curItemId = itemId;
        this->Explosion(idx, source);
        return 0;
    }
    idx = ItemTable_Find(sTornadoItems, 0x1, itemId);
    if (idx >= 0) {
        clPlayCamera *bb;

        if (this->curItemId >= 0) {
            return 2;
        }
        this->curItemId = itemId;
        ItemEffect_TornadoLift(this->guard.get(), this->owner->movement->orientation[0]);
        this->owner->ShakeWheel();
        {
            KartMovement *m = this->owner->movement.get();
            m->velocity.x = 0.0f;
            m->velocity.y = 0.0f;
            m->velocity.z = 0.0f;
            m->fallVelocity.x = 0.0f;
            m->fallVelocity.y = 0.0f;
            m->fallVelocity.z = 0.0f;
            m->movementOffset.x = 0.0f;
            m->movementOffset.y = 0.0f;
            m->movementOffset.z = 0.0f;
        }
        bb = this->owner->camera.get();
        ShadowBillboard_SetHoldMode(bb, 2);
        Vec3c vt;
        {
            KartMovement *m2 = this->owner->movement.get();
            float fx, fy, fz;
            fz = m2->orientation[3][2];
            fy = m2->orientation[3][1];
            fx = m2->orientation[3][0];
            vt.x = fx;
            vt.y = fy;
            vt.z = fz;
        }
        ShadowBillboard_SetFixedPosition(bb, &vt);
        this->activeId = sTornadoItems[idx].valA;
        this->activeFlag = sTornadoItems[idx].valB;
        return 0;
    }
    idx = ItemTable_Find(sBossGrabItems, 0x1, itemId);
    if (idx >= 0) {
        if (this->curItemId >= 0) {
            return 2;
        }
        this->curItemId = itemId;
        TryStartBossGrab(this, source, idx);
        return 0;
    }
    return 1;
}

/* MSL-style inline sqrtf (frsqrte + 3 NR steps, volatile store-reload);
 * consts referenced via lbl externs so no local rodata is emitted. */
static inline float ItemEffect_sqrtf(float x) {
    volatile float y;
    if (x > 0.0f) {
        double guess = __frsqrte(x);
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        guess = 0.5 * guess * (3.0 - x * (guess * guess));
        y = (float)(x * guess);
        return y;
    }
    return x;
}

/* Returns the length the vector had. */
static inline float ItemVecNormalize(float *v) {
    float len = KI_len3(v);
    if (len <= 0.0f) {
        v[0] = v[1] = v[2] = 0.0f;
        return 0.0f;
    }
    float inv = 1.0f / len;
    v[0] *= inv; v[1] *= inv; v[2] *= inv;
    return len;
}
static inline void ItemVec3Set(Vec3 *const v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }
static inline void ItemVecFrom(Vec3c *const v, const float *const src) { v->x = src[0]; v->y = src[1]; v->z = src[2]; }

/* The kart's velocity, through a plain copy. */
static inline void ItemGetVelocity(Vec3c *const out, const KartMovement *mv) {
    Vec3 velocity;
    ItemVec3Set(&velocity, mv->velocity.x, mv->velocity.y, mv->velocity.z);
    ItemVecFrom(out, &velocity.x);
}

/* const source: GC/2.6 then hoists the velocity loads into the prologue. The
 * three vectors have destructors; p is declared where it is filled, so its
 * cleanup range starts there as in the target's table. */
inline void ItemStateBlock::Explosion(int idx, const void *source) { /* 0x80051648 size:0x1EC  Explosion__14ItemStateBlockFiPCv */
    const ItemObject *obj = (const ItemObject *)source;
    Vec3c a(0.0f, 20.0f, 0.0f); /* sp+0x24 */
    Vec3c d; /* sp+0x18 */
    clPlayCamera *bb;
    float vx, mag, vy, vz;

    vx = obj->velocity.x;
    vy = obj->velocity.y;
    vz = obj->velocity.z;
    d.x = vx;
    d.y = vy;
    d.z = vz;
    mag = ItemEffect_sqrtf(d.z * d.z + (d.x * d.x + d.y * d.y));
    if (mag <= 0.0f) {
        d.x = d.y = d.z = 0.0f;
    } else {
        float inv = 1.0f / mag;
        d.x = d.x * inv;
        d.y = d.y * inv;
        d.z = d.z * inv;
    }
    ItemStateSlotC_TryArm(this->guard.get(), &a, &d, (struct Matrix44 *)this->owner->movement->orientation[0]);
    this->owner->ShakeWheel();
    {
        KartMovement *m = this->owner->movement.get();
        m->velocity.x = 0.0f;
        m->velocity.y = 0.0f;
        m->velocity.z = 0.0f;
        m->fallVelocity.x = 0.0f;
        m->fallVelocity.y = 0.0f;
        m->fallVelocity.z = 0.0f;
        m->movementOffset.x = 0.0f;
        m->movementOffset.y = 0.0f;
        m->movementOffset.z = 0.0f;
    }
    bb = this->owner->camera.get();
    ShadowBillboard_SetHoldMode(bb, 3);
    Vec3c p; /* sp+0xc */
    {
        KartMovement *m2 = this->owner->movement.get();
        float fx, fy, fz;
        fz = m2->orientation[3][2];
        fy = m2->orientation[3][1];
        fx = m2->orientation[3][0];
        p.x = fx;
        p.y = fy;
        p.z = fz;
    }
    ShadowBillboard_SetFixedPosition(bb, &p);
    *(IdFlagPair *)&this->activeId = *(const IdFlagPair *)&sExplosionItems[idx].valA;
}

/* Trap__14ItemStateBlockFiPv / Projectile__14ItemStateBlockFiPv: matched 2026-11-10, see regalloc_patterns §83
 * (literal 1/60, multiplier through Proj_scale, id/flag pair copied as a struct). */
static inline void Proj_scale(float *v, float k) { v[0] = v[0] * k; v[1] = v[1] * k; v[2] = v[2] * k; }
inline void ItemStateBlock::Trap(int idx, void *source) { /* 0x80051834 size:0x23C  Trap__14ItemStateBlockFiPv */
    float scale = 1.0f;
    int i;
    if (source != 0) {
        ItemObject *o = (ItemObject *)source;
        float mtx[16];
        float d[3];
        float dir[3];
        float *t = this->owner->movement->orientation[0];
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
                float t0 = pr[0] * pd[0];
                float t1 = pr[1] * pd[1];
                float sum = t0 + t1;
                float t2 = pr[2] * pd[2];
                if (t2 + sum < 0.0f) scale = -1.0f;
            }
        }
        scale *= sTrapItems[idx].scaleB;
    }
    {
        KartMovement *mv = this->owner->movement.get();
        Vec3c v;
        ItemGetVelocity(&v, mv);
        Proj_scale(&v.x, 1.0f / 60.0f);
        Proj_scale(&v.x, sTrapItems[idx].scaleA);
        /* the declared sixth float (k) is not set up by this caller: f3 holds a leftover product */
        ((void (*)(void *, float *, int, float, float))ItemEffectDamp_TryArm)(this->guard.get(), &v.x, sTrapItems[idx].mode, mv->yaw, scale);
    }
    {
        this->owner->driver->itemBus->slipYawRate = scale;
        *(IdFlagPair *)&this->activeId = *(const IdFlagPair *)&sTrapItems[idx].valC;
    }
}

/* Throws the owner's guard in the item's direction, at the owner's speed. */
inline void ItemStateBlock::Projectile(int idx, void *source) { /* 0x80051A70 size:0x248  Projectile__14ItemStateBlockFiPv */
    const ItemObject *obj = (const ItemObject *)source;
    Vec3c d;
    ItemVecSet(&d.x, obj->velocity.x, obj->velocity.y, obj->velocity.z);
    ItemVecNormalize(&d.x);
    KartMovement *mv = this->owner->movement.get();
    Vec3c ownVelocity;
    ItemGetVelocity(&ownVelocity, mv);
    Proj_scale(&d.x, KI_len3(&ownVelocity.x));
    Proj_scale(&d.x, 1.0f / 60.0f);
    Proj_scale(&d.x, sProjectileItems[idx].scaleA);
    ItemEffectImpact_TryArm(this->guard.get(), &d.x, this->owner->movement->orientation[0], sProjectileItems[idx].mode8);
    {
        *(IdFlagPair *)&this->activeId = *(const IdFlagPair *)&sProjectileItems[idx].valC;
    }
}

