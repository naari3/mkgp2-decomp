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

inline int ItemStateBlock::TryStart(int itemId, ItemObject *source) { /* 0x800512E4 size:0x20 */
    return this->TryStartByCategory(itemId, source);
}

/* The category tables are file-local .rodata (see the definitions near the
 * top), so the table walk is addressed off the section anchor
 * (addi r0,r31,K; add; lwz 4/8). The boss-grab branch is an inline: inlining
 * it makes MWCC give the idx<<4 offset r29 and the billboard r27. */
static inline void TryStartBossGrab(ItemStateBlock *self, ItemObject *source, int idx) {
    clPlayCamera *bb2;
    self->damage.get()->BossGrab(&self->owner->movement->orientation, source, sBossGrabItems[idx].duration);
    bb2 = self->owner->camera.get();
    bb2->SetHoldMode(CAMHOLD_FIXED);
    {
        Vec3c vg;
        KartMovement *kart = self->owner->movement.get();
        vg.Set(kart->orientation.m[3][0], kart->orientation.m[3][1], kart->orientation.m[3][2]);
        bb2->SetFixedPosition(&vg);
    }
    self->owner->ShakeWheel();
    KartMovement *m4 = self->owner->movement.get();
    m4->velocity.Set(0.0f, 0.0f, 0.0f);
    m4->fallVelocity.Set(0.0f, 0.0f, 0.0f);
    m4->movementOffset.Set(0.0f, 0.0f, 0.0f);
    self->effect = sBossGrabItems[idx].effect;
}
inline int ItemStateBlock::TryStartByCategory(int itemId, ItemObject *source) { /* 0x80051304 size:0x344 */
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
        this->damage.get()->TornadoLift(&this->owner->movement->orientation);
        this->owner->ShakeWheel();
        KartMovement *m = this->owner->movement.get();
        m->velocity.Set(0.0f, 0.0f, 0.0f);
        m->fallVelocity.Set(0.0f, 0.0f, 0.0f);
        m->movementOffset.Set(0.0f, 0.0f, 0.0f);
        bb = this->owner->camera.get();
        bb->SetHoldMode(CAMHOLD_FIXED_XZ);
        Vec3c vt;
        KartMovement *m2 = this->owner->movement.get();
        vt.Set(m2->orientation.m[3][0], m2->orientation.m[3][1], m2->orientation.m[3][2]);
        bb->SetFixedPosition(&vt);
        this->effect = sTornadoItems[idx].effect;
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

static inline void ItemVec3Set(Vec *const v, float x, float y, float z) { v->x = x; v->y = y; v->z = z; }

/* The kart's velocity, through a plain copy. */
static inline void ItemGetVelocity(Vec3c *const out, const KartMovement *mv) {
    Vec velocity;
    ItemVec3Set(&velocity, mv->velocity.x, mv->velocity.y, mv->velocity.z);
    out->Set(velocity.x, velocity.y, velocity.z);
}

/* const source: GC/2.6 then hoists the velocity loads into the prologue. The
 * three vectors have destructors; p is declared where it is filled, so its
 * cleanup range starts there as in the target's table. */
inline void ItemStateBlock::Explosion(int idx, const ItemObject *source) { /* 0x80051648 size:0x1EC */
    const ItemObject *obj = source;
    Vec3c a(0.0f, 20.0f, 0.0f); /* sp+0x24 */
    Vec3c d; /* sp+0x18 */
    clPlayCamera *bb;

    d.Set(obj->velocity.x, obj->velocity.y, obj->velocity.z);
    d.Normalize();
    this->damage.get()->TryArmFly(&a, &d, &this->owner->movement->orientation);
    this->owner->ShakeWheel();
    KartMovement *m = this->owner->movement.get();
    m->velocity.Set(0.0f, 0.0f, 0.0f);
    m->fallVelocity.Set(0.0f, 0.0f, 0.0f);
    m->movementOffset.Set(0.0f, 0.0f, 0.0f);
    bb = this->owner->camera.get();
    bb->SetHoldMode(CAMHOLD_RISE);
    Vec3c p; /* sp+0xc */
    KartMovement *m2 = this->owner->movement.get();
    p.Set(m2->orientation.m[3][0], m2->orientation.m[3][1], m2->orientation.m[3][2]);
    bb->SetFixedPosition(&p);
    this->effect = sExplosionItems[idx].effect;
}

/* Trap__14ItemStateBlockFiPv / Projectile__14ItemStateBlockFiPv: matched 2026-11-10, see regalloc_patterns §83
 * (literal 1/60, id/flag pair copied as a struct). */
inline void ItemStateBlock::Trap(int idx, ItemObject *source) { /* 0x80051834 size:0x23C */
    float scale = 1.0f;
    int i;
    if (source != 0) {
        ItemObject *o = source;
        Matrix44 mtx;
        mtx.Set(this->owner->movement->orientation);
        Vec3c d(o->position.x - mtx.m[3][0], o->position.y - mtx.m[3][1], o->position.z - mtx.m[3][2]);
        Vec3c dir(mtx.m[0][0], mtx.m[0][1], mtx.m[0][2]);
        if (dir.Dot(d) < 0.0f) {
            scale = -1.0f;
        }
        scale *= sTrapItems[idx].slipScale;
    }
    {
        KartMovement *mv = this->owner->movement.get();
        Vec3c v;
        ItemGetVelocity(&v, mv);
        v.Scale(1.0f / 60.0f);
        v.Scale(sTrapItems[idx].velocityScale);
        this->damage.get()->TryArmSlip(&v, sTrapItems[idx].timer, mv->yaw, scale);
    }
    {
        this->owner->driver->itemBus->slipYawRate = scale;
        this->effect = sTrapItems[idx].effect;
    }
}

/* The item pushes the kart along the item's direction, at the kart's own speed
 * scaled by the row's velocityScale (the impact damage action). */
inline void ItemStateBlock::Projectile(int idx, ItemObject *source) { /* 0x80051A70 size:0x248 */
    const ItemObject *obj = source;
    Vec3c d;
    d.Set(obj->velocity.x, obj->velocity.y, obj->velocity.z);
    d.Normalize();
    KartMovement *mv = this->owner->movement.get();
    Vec3c ownVelocity;
    ItemGetVelocity(&ownVelocity, mv);
    d.Scale(ownVelocity.Length());
    d.Scale(1.0f / 60.0f);
    d.Scale(sProjectileItems[idx].velocityScale);
    this->damage.get()->TryArmImpact(&d, &this->owner->movement->orientation, sProjectileItems[idx].timer);
    {
        this->effect = sProjectileItems[idx].effect;
    }
}

