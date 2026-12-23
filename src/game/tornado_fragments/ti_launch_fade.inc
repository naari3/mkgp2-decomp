/* The launch tick's tether and fade-out blocks. Plain static functions
 * defined ahead of TornadoItem_TickActive: they are generated (and their
 * constants pooled) first, then inlined into TornadoLaunch_Tick and dropped. */
extern void ItemObject_DecrementCategoryBudget();
extern signed char ItemObject_GetGroundTypeAt(void *, void *, int);
extern int Item_AdvanceTetherToJoint13(float, float, float, void *, void *);
extern void Item_DecayVelocityScalar(void *, float);
extern float AngleStepTowards_Shortest(float, float, float);
extern float Vec3_ToPitch();

#pragma exceptions on
static void TornadoLaunch_Tether(ItemObject *self, ItemWorkCommon *work)
{
    switch (self->step) {
    case ITEM_STEP_SETUP:
        GetSpawnPosition(&self->velocity, 0.0f, 0.0f, 0.0f);
        self->sprite.castShadow = 0;
        work->u14.tether = 0.0f;
        work->u18.tetherScale = self->scale;
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (Item_AdvanceTetherToJoint13(work->u18.tetherScale, 0.087266445f, 0.087266445f, self, &work->u14.tether) != 0) {
        self->sprite.animated = 0;
        self->state = ITEM_STATE_DONE;
        self->step = 0;
    }
}

static void FadeAlpha(ItemObject *self)
{
    self->sprite.alpha = self->sprite.alpha - 0.05f;
}

static void Fall(ItemObject *self)
{
    float gravity = -0.2f;

    self->velocity.y = self->velocity.y + gravity;
}

static float TipForward(float x)
{
    return BuildOrientationFromYaw(x - 0.10471973f);
}

static void Slow(ItemObject *self)
{
    Item_DecayVelocityScalar(self, 1.5f);
}

static inline void TornadoLaunch_FadeOut(ItemObject *self, ItemWorkCommon *work)
{
    Vec initialPos;
    Vec pos;
    float groundY;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        initialPos = self->position;
        ItemObject_GetGroundTypeAt(&initialPos, &work->u14.groundY, 0);
        if (self->mode != 5) {
            work->timers[0] = 10;
        } else {
            work->timers[0] = 0;
        }
        self->step++;
        /* fall through */
    case ITEM_STEP_RUN:
        break;
    }
    if (work->timers[0] == 0) {
        FadeAlpha(self);
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->state = ITEM_STATE_DONE;
            self->step = 0;
            return;
        }
    }
    Fall(self);
    pos = self->position;
    if (ItemObject_GetGroundTypeAt(&pos, &groundY, 0) != 0) {
        self->position.y = self->position.y + (groundY - work->u14.groundY);
        work->u14.groundY = groundY;
    }
    switch (self->mode) {
    case 4:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case 7:
        self->rotation.x = TipForward(self->rotation.x);
        break;
    case 9:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    case 5:
        self->rotation.x = AngleStepTowards_Shortest(self->rotation.x, Vec3_ToPitch(&self->velocity), 0.087266445f);
        break;
    }
    Slow(self);
}

#pragma exceptions reset
