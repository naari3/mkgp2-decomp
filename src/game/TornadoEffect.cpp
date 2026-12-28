#include "game/TerrainFlags.h"
#include "game/types/Matrix44.h"
#include "game/GameIds.h"
#include "game/PhysicsCollisionPrivate.h"
/* The kart's visual controller (TornadoEffect): wheel and tire effects, the
 * tornado model and its draw effect, .text 0x80056CB0..0x80058DE8.
 *
 * The file is built with -inline deferred: the whole file is read first and
 * the functions are generated from the last one to the first. They therefore
 * stand here in reverse address order, and the zero templates of the local
 * initializers (TornadoEffect::SpawnHitEffect, TornadoEffect::Tick,
 * TornadoEffect::InitDetails) come out in .rodata in source order, in front of
 * "tornado.dat". */
#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"
#include "game/ItemGroundProbe.h"
#include "game/DrawEffectKartFx.h"
#include "game/DrawEffectPool.h"
#include "game/clNormal3D.h"
#include "game/types/TornadoEffect.h"
#include "game/Item.h"
#include "game/StrPcbDevice.h"
#include "game/types/clDrawManager.h"
#include "game/types/teSingleton.h"
#include "game/KartItem.h"

struct DrawEffect;
/* game/DrawEffectKartFx.h declares these on another view of the effect */
/* by value, as the calls pass it; DrawEffectPool.h has the pointer form */
struct clNormal3D;


/* Whether the item being set is the one already shown; the tests on it read
 * it once and keep it, as an enum does. The names are ours. */
enum ItemVisualChange { ITEM_VISUAL_CHANGED, ITEM_VISUAL_SAME };

/* Callers stand in front of their callees in this file. */
void TornadoEffect_RenderCallback(void *e);

/* counts the second visuals set (heavy mushroom, invisibility); nothing reads it */
extern unsigned int g_tornadoSecondaryVisualCount;
class clDrawManager;
/* game/DrawEffectKartFx.h declares these on another view of the effect */

static inline unsigned char TE_StateHasFlag(ItemEffectBus *st, ItemEffectMask mask) {
    ItemEffectMask f = st->mask;
    f |= st->snapshot;
    if ((f & mask) == 0) {
        return 0;
    }
    return 1;
}

static inline unsigned char TE_StateHasFlagLo(ItemEffectBus *st, ItemEffectMask mask) {
    if ((st->mask & mask) == 0) {
        return 0;
    }
    return 1;
}

/* libm's double cos and sin; the unit takes no math header */

static inline void TE_MtxIdentity(Matrix44 *a) {
    int i;
    int j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            a->m[i][j] = 0.0f;
        }
    }
    a->m[0][0] = a->m[1][1] = a->m[2][2] = a->m[3][3] = 1.0f;
}

/* a = a * b, worked out in `product` first. */
static inline void TE_MtxMul(Matrix44 *a, const Matrix44 *b, float *product) {
    float *output;
    const float *right = b->v;
    int n;
    int i;
    int j;

    n = 0;
    output = product;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            float value = a->m[i][0] * right[0 + j];
            value += a->m[i][1] * right[4 + j];
            value += a->m[i][2] * right[8 + j];
            value += a->m[i][3] * right[12 + j];
            output[n + j] = value;
        }
        n += 4;
    }
    for (i = 0; i < 16; ++i) {
        a->v[i] = product[i];
    }
}

static inline void TE_MtxRotationZ(Matrix44 *a, float angle) {
    float c;
    float s;

    TE_MtxIdentity(a);
    c = cos(angle);
    s = sin(angle);
    a->m[0][0] = c;
    a->m[0][1] = s;
    a->m[1][1] = c;
    a->m[1][0] = -s;
}

static inline ItemEffectBus *TE_GetItemBus(const TornadoEffect *e) {
    return e->driver->itemBus;
}

/* The pointers are const themselves, like C++ references: with plain float *
 * parameters the three stores are dropped after inlining. */
static inline void TE_GetPosition(const ItemEffectBus *bus, float *const x, float *const y, float *const z) {
    *x = bus->position[0];
    *y = bus->position[1];
    *z = bus->position[2];
}

static inline void TE_SetVisualState(TornadoEffect *e, int r, int flag) {
    if (r == 0) {
        return;
    }
    if ((unsigned char)flag == 1) {
        e->visualStateFrames = 0;
    }
    e->visualState = r;
    if (e->visualState == 6) {
        e->drawSpecialEffect = 1;
    }
}

static inline void TE_SetVisualState2(TornadoEffect *e, int r, int flag) {
    if (r == 0) {
        return;
    }
    if ((unsigned char)flag == 1) {
        e->secondaryVisualStateFrames = 0;
    }
    e->secondaryVisualState = r;
}

/* TornadoEffect::SetPrimaryItemVisual's steps, as inlined at the end of
 * TornadoEffect::ClearItemVisual (the self-call there passes no eq). */
static inline void TE_ReapplyCompact(TornadoEffect *e, int item, int flag) {
    int prev = e->primaryItem;
    unsigned char same = item == prev;
    int r;
    int r2;

    if (prev != -1) {
        e->ClearItemVisual(prev);
    }
    e->primaryItem = item;
    r = 0;
    r2 = 0;
    switch (item) {
    case ITEM_KYODAIKA_KINOKO:
        if (!same) {
            e->scaleMode = 2;
            e->targetScale.x = 1.5f;
            e->targetScale.y = 1.5f;
            e->targetScale.z = 1.5f;
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        r = 4;
        break;
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        r = 2;
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
    case ITEM_GENKI_KINOKO:
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
    case ITEM_FAIRY:
        r = 5;
        break;
    case ITEM_HEAVY_KINOKO:
        r2 = 9;
        g_tornadoSecondaryVisualCount++;
        break;
    case ITEM_TOUMEI_KINOKO:
    case ITEM_REIKONKA:
        r2 = 10;
        g_tornadoSecondaryVisualCount++;
        break;
    }
    if (r != 0) {
        TE_SetVisualState(e, r, flag);
    }
    if (r2 != 0) {
        TE_SetVisualState2(e, r2, flag);
    }
}

/* 0x80058DDC size:0xC */
void TornadoEffect::TriggerShadowArea() {
    this->shadowAreaFrames = 2;
}

void TornadoEffect::SetPrimaryItemVisual(int item, int flag) {
    int prev = this->primaryItem;
    ItemVisualChange change = item == prev ? ITEM_VISUAL_SAME : ITEM_VISUAL_CHANGED;
    bool same = change != ITEM_VISUAL_CHANGED;
    int r;
    int r2;

    if (prev != -1) {
        ClearItemVisual(prev);
    }
    this->primaryItem = item;
    r = 0;
    r2 = 0;
    switch (item) {
    case ITEM_KYODAIKA_KINOKO:
        if (!same) {
            this->scaleMode = 2;
            this->targetScale.x = 1.5f;
            this->targetScale.y = 1.5f;
            this->targetScale.z = 1.5f;
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        r = 4;
        break;
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        r = 2;
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
    case ITEM_GENKI_KINOKO:
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
    case ITEM_FAIRY:
        r = 5;
        break;
    case ITEM_HEAVY_KINOKO:
        r2 = 9;
        g_tornadoSecondaryVisualCount++;
        break;
    case ITEM_TOUMEI_KINOKO:
    case ITEM_REIKONKA:
        r2 = 10;
        g_tornadoSecondaryVisualCount++;
        break;
    }
    if (r != 0) {
        TE_SetVisualState(this, r, flag);
    }
    if (r2 != 0) {
        TE_SetVisualState2(this, r2, flag);
    }
}

void TornadoEffect::SetSecondaryItemVisual(int item, int flag) {
    int prev = this->secondaryItem;
    ItemVisualChange change = item == prev ? ITEM_VISUAL_SAME : ITEM_VISUAL_CHANGED;
    bool same = change != ITEM_VISUAL_CHANGED;
    int r;
    if (prev != -1) {
        ClearItemVisual(prev);
    }
    this->secondaryItem = item;
    r = 0;
    switch (item) {
    case ITEM_DOKU_BANANA_HOU_2_HIT:
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = 6;
        break;
    case 0x120:
        break;
    }
    if (r == 0) {
        switch (item) {
        case ITEM_DEKATIBI_TIYA:
            if (this->mode == 0 && !same) {
                this->wheelScaleMode = 2;
                this->wheelScaleStep = 0.1f;
            }
            r = 6;
            break;
        case ITEM_KAKUKAKU_TIYA:
            if (!same) {
                this->wheelScale = 1.2f;
            }
            r = 6;
            break;
        case ITEM_ONARA:
        case ITEM_ONARA_HIT:
        case 0x117:
        case 0x119:
        case 0x11D:
            r = 6;
            break;
        case ITEM_HIGH_BEAM_HIT:
            r = 5;
            break;
        case ITEM_TERESA:
        case ITEM_HARISENBON:
        case ITEM_DOKU_BANANA_HOU_2_HIT:
        case ITEM_GABYOU:
        case ITEM_DOKU_KINOKO:
        case ITEM_NEBANEBA_OIL:
        case ITEM_NEBANEBA_OIL_HIT:
        case ITEM_ONBORO_HANDLE:
            r = 6;
            break;
        case ITEM_DENGEKI_STICK:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = 1;
            break;
        case ITEM_TIBIKKO_GUSURI:
            if (!same) {
                this->scaleMode = 2;
                this->targetScale.x = 0.75f;
                this->targetScale.y = 0.75f;
                this->targetScale.z = 0.75f;
            }
            break;
        case ITEM_TATUMAKI_HIT:
            this->model->SetJObjPositionXYZ(this->modelMatrix[12], this->modelMatrix[13],
                                            this->modelMatrix[14]);
            if (this->tireEffectsEnabled == 1) {
                this->model->SetColorAlphaOnly(0.3f, 0);
            } else {
                this->model->SetColorAlphaOnly(0.7f, 0);
            }
            this->renderFrames = 0x3C;
            break;
        case ITEM_BOSS_GARAGA:
            if (!same) {
                this->scaleMode = 2;
                this->targetScale.x = 0.2f;
                this->targetScale.y = 0.2f;
                this->targetScale.z = 0.2f;
            }
            break;
        case ITEM_PIE:
            break;
        case ITEM_USA_MIMI:
            break;
        }
    }
    if (r != 0) {
        TE_SetVisualState(this, r, flag);
    } else if (!same) {
        this->itemCooldown = 0x1E;
    }
}

/* Undoes the visual state of an item; then re-applies whichever item is
 * still active. */
void TornadoEffect::ClearItemVisual(int item) {
    int r = 0;
    int r2 = 0;
    int prev;

    switch (item) {
    case ITEM_DOKU_BANANA_HOU_2_HIT:
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = 6;
        break;
    case 0x120:
        break;
    }
    if (r == 0) {
        switch (item) {
        case ITEM_ONARA:
        case ITEM_ONARA_HIT:
        case 0x117:
        case 0x119:
        case 0x11D:
            r = 6;
            break;
        case ITEM_KYODAIKA_KINOKO:
        case ITEM_TIBIKKO_GUSURI:
            this->scaleMode = 2;
            this->targetScale.x = 1.0f;
            this->targetScale.y = 1.0f;
            this->targetScale.z = 1.0f;
            break;
        case ITEM_GUNYA_GUMMI:
            this->scaleMode = 3;
            this->targetScale.x = 1.0f;
            this->targetScale.y = 1.0f;
            this->targetScale.z = 1.0f;
            break;
        case ITEM_POWER_ESA:
        case ITEM_STAR_BANANA:
        case ITEM_PRINCESS_DRINK:
        case ITEM_MIRACLE_KINOKO:
        case ITEM_WARIO_CAR:
        case ITEM_SHELL_BODY:
        case ITEM_TAMAGO_BODY:
        case ITEM_STAR:
        case ITEM_MONSTER_SHIELD:
            r = 2;
            break;
        case ITEM_CAKE:
        case ITEM_NINNIKU:
        case ITEM_MONSTER_ESA:
        case ITEM_MELON:
        case ITEM_OISII_BANANA:
        case ITEM_NIKU:
        case ITEM_GENKI_KINOKO:
        case ITEM_SPECIAL_COIN_L:
        case ITEM_SPECIAL_COIN_M:
        case ITEM_FAIRY:
            r = 5;
            break;
        case ITEM_NURUNURU_KINOKO:
            r = 4;
            break;
        case ITEM_TERESA:
        case ITEM_HARISENBON:
        case ITEM_DOKU_BANANA_HOU_2_HIT:
        case ITEM_GABYOU:
        case ITEM_DOKU_KINOKO:
        case ITEM_NEBANEBA_OIL:
        case ITEM_NEBANEBA_OIL_HIT:
        case ITEM_ONBORO_HANDLE:
        case ITEM_DEKATIBI_TIYA:
        case ITEM_KAKUKAKU_TIYA:
            r = 6;
            break;
        case ITEM_HIGH_BEAM_HIT:
            r = 5;
            break;
        case ITEM_DENGEKI_STICK:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = 1;
            break;
        case ITEM_HEAVY_KINOKO:
            r2 = 9;
            break;
        case ITEM_TOUMEI_KINOKO:
        case ITEM_REIKONKA:
            r2 = 10;
            break;
        case ITEM_BOSS_GARAGA:
            this->scaleMode = 2;
            this->targetScale.x = 1.0f;
            this->targetScale.y = 1.0f;
            this->targetScale.z = 1.0f;
            break;
        }
    }
    if (r != 0) {
        if (r == 6) {
            if (this->mode == 0) {
                this->wheelScaleMode = 0;
            }
            this->wheelScaleMode = 1;
            this->targetWheelScale = 1.0f;
            if (this->targetWheelScale > this->wheelScale) {
                this->wheelScaleStep = 0.1f;
            } else {
                this->wheelScaleStep = (-0.1f);
            }
            this->drawSpecialEffect = 0;
        }
        this->visualState = 0;
    }
    if (r2 != 0) {
        this->secondaryVisualState = 0;
    }
    if (item == this->primaryItem) {
        this->primaryItem = -1;
    } else {
        this->secondaryItem = -1;
    }
    prev = this->primaryItem;
    if (prev != -1) {
        TE_ReapplyCompact(this, prev, 1);
    } else if (this->secondaryItem != -1) {
        SetSecondaryItemVisual(this->secondaryItem, 1);
    }
}

/* 0x80058510 size:0x24 */
void TornadoEffect::SetSecondaryVisualState(int v, unsigned char reset) {
    if (v == 0) {
        return;
    }
    if (reset == 1) {
        this->secondaryVisualStateFrames = 0;
    }
    this->secondaryVisualState = v;
}

/* 0x80057A8C: the kart's model matrix: scale, lean, then the position. GC/2.6
 * gives the const effect parameter its own alias set, allowing the three scale
 * loads to run between the identity stores. */
void TornadoEffect::ComposeRenderMatrix(const Matrix44 *src, Matrix44 *out) const {
    ItemEffectBus *st;
    float x, y, z;
    Matrix44 a;
    float t1[16];
    Matrix44 r;
    int k;
    float ang;
    float t3[16];
    float t2[16];

    TE_MtxIdentity(out);
    out->m[0][0] *= 1.2f * this->scale.x;
    out->m[1][1] *= 1.2f * this->scale.y;
    out->m[2][2] *= 1.2f * this->scale.z;
    TE_MtxMul(out, src, t1);

    st = TE_GetItemBus(this);
    TE_MtxIdentity(&a);
    ang = 0.017453292519943295 * Saturate_Double(this->lean, -10.0f, 10.0f);
    TE_MtxRotationZ(&r, ang);
    TE_MtxMul(&r, &a, t2);

    a = r;
    TE_MtxMul(&a, out, t3);
    for (k = 0; k < 16; k++) {
        out->v[k] = a.v[k];
    }

    if (TE_StateHasFlagLo(st, 0x10) == 1 || TE_StateHasFlagLo(st, 0x8) == 1) {
        float k = this->wheelScale;
        if (TE_StateHasFlagLo(this->driver->itemBus, 0x10) == 1) {
            k *= 1.0f + (1.0f - (float)__fabs((float)sin(this->spinAngle)));
        }
        out->m[3][1] += this->wheelHeight * (k - 1.0f);
    }
    TE_GetPosition(st, &x, &y, &z);
    out->m[3][0] += x;
    out->m[3][1] += y;
    out->m[3][2] += z;
}

/* 0x80057A4C size:0x40 */
void TornadoEffect::SetScale(unsigned char now, float x, float y, float z) {
    if (now == 1) {
        this->scale.x = x;
        this->scale.y = y;
        this->scale.z = z;
        this->targetScale.x = x;
        this->targetScale.y = y;
        this->targetScale.z = z;
    } else {
        this->scaleMode = 3;
        this->targetScale.x = x;
        this->targetScale.y = y;
        this->targetScale.z = z;
    }
}

/* 0x80057A18 size:0x34 */
void TornadoEffect::TriggerWheelScaleAnim(float v) {
    this->wheelScaleMode = 1;
    this->targetWheelScale = v;
    if (this->targetWheelScale > this->wheelScale) {
        this->wheelScaleStep = 0.1f;
    } else {
        this->wheelScaleStep = (-0.1f);
    }
}

/* 0x80057A08 size:0x10 */
void TornadoEffect::SetSpinAngle(float v) {
    this->previousSpinAngle = this->spinAngle;
    this->spinAngle = v;
}

/* 0x80057A00 size:0x8 */
float TornadoEffect::GetSpinAngle() {
    return this->spinAngle;
}

/* 0x800579D8 size:0x28 */
void TornadoEffect::SetSquashY(float y) {
    this->scaleMode = 1;
    this->targetScale.x = 1.0f;
    this->targetScale.y = y;
    this->targetScale.z = 1.0f;
    this->scale.x = 1.0f;
    this->scale.y = y;
    this->scale.z = 1.0f;
}

/* 0x80057960 size:0x78 */
void TornadoEffect::SpawnHitEffect(float x, float y, float z, float centerX, float centerY, float centerZ,
                                   float scale) {
    if (this->x14) {
        Vec pos = { x, y, z };
        DrawEffect_SpawnWithDescriptor(DRAWFX_NONE, pos);
    }
}

/* 0x800578DC size:0x84: copies a 4x4 matrix to e+0x1C. The pointer-to-const
 * source gets its own alias set (GC/2.6), so each load runs one ahead of the
 * previous store. */
void TornadoEffect::SetModelMatrix(const float *m) {
    int i;

    for (i = 0; i < 16; i++) {
        this->modelMatrix[i] = m[i];
    }
}

/* 0x800578D4 size:0x8 */
void TornadoEffect::SetSteer(float v) {
    this->steer = v;
}

/* 0x800578C4 size:0x10 */
void TornadoEffect::SetMatrixRow(float x, float y, float z) {
    this->matrixRow.x = x;
    this->matrixRow.y = y;
    this->matrixRow.z = z;
}

/* 0x8005785C size:0x68 */
void TornadoEffect::ResetTireStrength(float a, float b) {
    this->initialTireStrength = Saturate_Double(a, 0.0f, 1.0f);
    this->tireRate = Saturate_Double(b, 0.0f, 1.0f);
    this->tireStrength = this->initialTireStrength;
}

/* 0x800577FC size:0x60 */
void TornadoEffect::SetTireStrengthAndRate(float a, float b) {
    this->initialTireStrength = Saturate_Double(a, 0.0f, 1.0f);
    this->tireRate = Saturate_Double(b, 0.0f, 1.0f);
}

/* 0x800577C8 size:0x34 */
void TornadoEffect::SuppressTireEffect() {
    this->suppressTireEffect = 1;
    this->effect->SetTerrainTypes(0, 0);
}

/* 0x800577B0 size:0x18 */
void TornadoEffect::SetFullTireStrength(unsigned char on) {
    this->fullTireStrength = on;
    if (!on) {
        this->targetLean = 0.0f;
    }
}

/* 0x800577A8 size:0x8 */
void TornadoEffect::SetTargetLean(float v) {
    this->targetLean = v;
}

/* 0x8005778C size:0x1C */
void TornadoEffect::ResumeTireEffect(float v) {
    if (this->suppressTireEffect == 1) {
        this->pendingTireStrength = v;
    }
    this->suppressTireEffect = 0;
}

/* 0x80057738 size:0x54 */
void TornadoEffect::SetTerrainTypes(unsigned int leftFlags, unsigned int rightFlags) {
    this->leftTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(leftFlags));
    this->rightTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(rightFlags));
}

/* 0x8005771C size:0x1C */
void TornadoEffect::SetWarpTransit(unsigned char on) {
    this->warpTransit = on;
    if (this->warpTransit == 1) {
        this->warpFrames = -1;
    }
}

/* 0x800576D8 size:0x44 */
void TornadoEffect::StartWarpTransit() {
    this->effect->SetWarpTransit(0);
    this->warpTransit = 1;
    this->warpFrames = 15;
}

void TornadoEffect::Tick(int display) {
    float old;
    ItemEffectBus *st;
    float l;
    float r;

    st = this->driver->itemBus;
    if (this->shadowAreaFrames > 0) {
        this->shadowAreaFrames--;
    }
    if (TE_StateHasFlag(st, ITEMFX_KIN_STUCK) == 1) {
        this->driver->BroadcastParamToCarAndISE(st->heldItemType);
    } else {
        this->driver->BroadcastParamToCarAndISE(-1);
    }
    if (this->itemCooldown > 0) {
        this->itemCooldown--;
    }
    if (this->visualState != 0) {
        this->visualStateFrames++;
    }
    if (this->secondaryVisualState != 0) {
        this->secondaryVisualStateFrames++;
    }
    if (this->renderFrames > 0) {
        this->renderFrames--;
        this->model->SetJObjRotationY(this->model->GetJObjRotationY() - 3.0f);
        this->model->SetColorAlphaOnly(Saturate_Double(2.0f * ((float)this->renderFrames / 60.0f), 0.0f,
                                                       this->tireEffectsEnabled == 1 ? 0.3f : 0.7f),
                                       0);
    }

    old = this->wheelScale;
    switch (this->wheelScaleMode) {
    case 0:
        if (old > 1.0f) {
            this->wheelScale = old - 0.1f;
            if (this->wheelScale < 1.0f) {
                this->wheelScale = 1.0f;
            }
        } else {
            {
                float step = 0.1f;
                this->wheelScale = old + step;
            }
            if (this->wheelScale > 1.0f) {
                this->wheelScale = 1.0f;
            }
        }
        break;
    case 1:
        if (old > this->targetWheelScale) {
            this->wheelScale = old - 0.1f;
            if (this->wheelScale < this->targetWheelScale) {
                this->wheelScale = this->targetWheelScale;
            }
        } else {
            {
                float step = 0.1f;
                this->wheelScale = old + step;
            }
            if (this->wheelScale > this->targetWheelScale) {
                this->wheelScale = this->targetWheelScale;
            }
        }
        break;
    case 2: {
        float d = this->wheelScaleStep;
        float v = old + d;
        if (v > 1.25f || v < 0.75f) {
            this->wheelScaleStep = -d;
        }
        this->wheelScale = Saturate_Double(v, 0.75f, 1.25f);
        break;
    }
    }
    if (this->wheelScale > old) {
        if (this->scaleChange <= 0) {
            this->scaleChange = 1;
            this->wheelScaleChange = 1;
        }
    } else if (this->wheelScale < old) {
        if (this->scaleChange >= 0) {
            this->scaleChange = -1;
            this->wheelScaleChange = -1;
        }
    } else {
        this->scaleChange = 0;
        this->wheelScaleChange = 0;
    }
    this->driver->SetUniformScale_4Wheels(this->wheelScale);

    {
        float inc;
        float max;
        if (this->tireRate < 0.7f) {
            inc = 0.1f;
        } else {
            inc = (-0.1f);
        }
        max = 0.49f;
        if (this->fullTireStrength == 1) {
            max = 1.0f;
        }
        this->tireStrength = Saturate_Double(this->tireStrength + inc, 0.0f, max);
    }
    {
        float steer = this->steer;
        float a;
        l = this->tireStrength;
        r = l;
        {
            double d = __fabs(steer);
            a = d;
        }
        if (a > 0.2f) {
            float k = 0.5f * (1.0f - a) + 0.5f;
            if (steer < 0.0f) {
                l = l * k;
            } else {
                r = l * k;
            }
        }
    }
    if (this->tireEffectsEnabled == 0 || this->suppressTireEffect == 1 || this->warpTransit == 1) {
        l = 0.0f;
        r = l;
    }
    this->effect->SetAverageTireStrength(l, r);

    if (this->warpTransit == 1) {
        this->effect->SetWarpTransit(1);
        if (this->warpFrames > 0) {
            this->warpFrames--;
            if (this->warpFrames == 0) {
                this->effect->SetWarpTransit(0);
                this->warpTransit = 0;
            }
        }
    } else {
        this->effect->SetWarpTransit(0);
        this->warpFrames = 0;
    }

    if (this->suppressTireEffect == 1) {
        this->effect->SetTerrainTypes(0, 0);
    } else {
        if (this->tireEffectsEnabled == 1) {
            this->effect->SetTerrainTypes(this->leftTerrainType, this->rightTerrainType);
        } else {
            this->effect->SetTerrainTypes(0, 0);
        }
        if (this->pendingTireStrength > 0.0f && this->tireEffectsEnabled == 1) {
            this->effect->SetPendingTireStrength(this->pendingTireStrength);
        }
        this->pendingTireStrength = 0.0f;
    }

    {
        float add = 0.0f;
        st = this->driver->itemBus;
        if (TE_StateHasFlagLo(st, 0x20) == 1) {
            if (st->actionMode == 1) {
                add = (-10.0f);
            } else {
                add = 10.0f;
            }
        }
        this->lean = this->lean + Saturate_Double(this->targetLean + add - this->lean, (-1.5f), 1.5f);
        st->timer48 = 0.017453292519943295 * this->lean;
    }
    if (this->drawSpecialEffect == 1) {
        this->effect->SetDrawSpecialEffect(1);
    } else {
        this->effect->SetDrawSpecialEffect(0);
    }

    if (this->scaleMode == 0) {
        return;
    }
    switch (this->scaleMode) {
    case 1:
        this->scale.y += 0.016666668f;
        if (this->scale.y > 1.0f) {
            this->scale.y = 1.0f;
            this->scaleMode = 0;
        }
        break;
    case 2: {
        float t = this->targetScale.y;
        float c = this->scale.y;
        if (c < t) {
            c += 0.026f;
            if (c > t) {
                this->scaleMode = 0;
                c = t;
            }
        } else if (c > t) {
            c -= 0.028f;
            if (c < t) {
                this->scaleMode = 0;
                c = t;
            }
        }
        this->scale.x = c;
        this->scale.y = c;
        this->scale.z = c;
        break;
    }
    case 3: {
        float *tgt[3] = { &this->targetScale.x, &this->targetScale.y, &this->targetScale.z };
        float *cur[3] = { &this->scale.x, &this->scale.y, &this->scale.z };
        int done;
        int i;
        float **tp;
        float **cp;
        done = 0;
        tp = tgt;
        cp = cur;
        for (i = 0; i < 3; i++) {
            float t = **tp;
            float c = **cp;
            if (c < t) {
                c += 0.1f;
                if (c > t) {
                    c = t;
                    done++;
                }
            } else if (c > t) {
                c -= 0.1f;
                if (c < t) {
                    c = t;
                    done++;
                }
            }
            **cp = c;
            tp++;
            cp++;
        }
        if (done >= 3) {
            this->scaleMode = 0;
        }
        break;
    }
    }
}

/* TornadoEffect::SubmitRender @ 0x80056F40: queue TornadoEffect_RenderCallback
 * at the effect's joint position unless the race is seen from this kart's driver seat. */
void TornadoEffect::SubmitRender() {
    Vec pos;

    if (Kart_IsFirstPersonViewer(this->driver) == 0 && this->renderFrames > 0) {
        this->model->GetJObjPositionVec(&pos);
        teSingleton<clDrawManager>::GetInstance()
            ->AddSorted(TornadoEffect_RenderCallback, this->model, pos.x, pos.y, pos.z, 30.0f);
    }
}

/* 0x80056F1C size:0x24 */
void TornadoEffect_RenderCallback(void *e) {
    ((struct clNormal3D *)e)->RenderJObjTree(7);
}

/* TornadoEffect::TornadoEffect @ 0x80056EC0 (size 0x5C). The three Vec3c members have
 * an empty destructor (the shared Vec3c::~Vec3c), which gives the exception
 * table its destroy-member actions. */
TornadoEffect::TornadoEffect(unsigned char kind, KartDriver *drv, float x, float y, int character,
                             unsigned char tireEffects, float z) {
    mode = kind;
    characterId = character;
    tireEffectsEnabled = tireEffects;
    driver = drv;
    effect = 0;
    x14 = 0;
    wheelHeight = 1.0296825f;
    model = 0;
    InitDetails(drv, x, y, z);
}

/* TornadoEffect::InitDetails @ 0x80056CB0 (size 0x210). The spawn position
 * comes in f1..f3, passed straight through from the constructor. */
void TornadoEffect::InitDetails(KartDriver *drv, float x, float y, float z) {
    int i;
    Vec pos = { x, y, z };
    this->effect = DrawEffect_SpawnWithDescriptor(DRAWFX_KART, pos);
    this->effect->SetTarget((int)drv);
    this->matrixRow.x = 0.0f;
    this->matrixRow.y = 0.0f;
    this->matrixRow.z = 0.0f;
    for (i = 0; i < 16; i++) {
        this->localMatrix[i] = 0.0f;
    }
    this->localMatrix[15] = 1.0f;
    this->localMatrix[10] = 1.0f;
    this->localMatrix[5] = 1.0f;
    this->localMatrix[0] = 1.0f;
    this->steer = 0.0f;
    this->initialTireStrength = 0.0f;
    this->fullTireStrength = 0;
    this->tireStrength = 0.0f;
    this->tireRate = 0.0f;
    this->suppressTireEffect = 0;
    this->pendingTireStrength = 0.0f;
    this->leftTerrainType = TERRAIN_NONE;
    this->rightTerrainType = TERRAIN_NONE;
    this->flagD0 = 0;
    this->flagD1 = 0;
    this->warpTransit = 0;
    this->warpFrames = 0;
    this->scaleMode = 0;
    this->scale.x = 1.0f;
    this->scale.y = 1.0f;
    this->scale.z = 1.0f;
    this->targetScale.x = 1.0f;
    this->targetScale.y = 1.0f;
    this->targetScale.z = 1.0f;
    this->flagF8 = 0;
    this->valueFC = 0.0f;
    this->wheelScaleMode = 0;
    this->wheelScale = 1.0f;
    this->wheelScaleStep = 0.1f;
    this->previousSpinAngle = 0.0f;
    this->spinAngle = 0.0f;
    this->renderFrames = -1;
    this->targetLean = 0.0f;
    this->lean = 0.0f;
    this->visualState = 0;
    this->secondaryVisualState = 0;
    this->drawSpecialEffect = 0;
    this->visualStateFrames = 0;
    this->secondaryVisualStateFrames = 0;
    this->itemCooldown = 0;
    this->shadowAreaFrames = 0;
    this->scaleChange = 0;
    this->wheelScaleChange = 0;
    this->primaryItem = -1;
    this->secondaryItem = -1;
    this->model = new clNormal3D("tornado.dat", 1);
    if (this->tireEffectsEnabled == 1) {
        this->model->SetColorAlphaOnly(0.3f, 0);
    } else {
        this->model->SetColorAlphaOnly(0.7f, 0);
    }
    this->model->SetJObjScaleXYZ(1.0f, 3.0f, 1.0f);
}

/* .sbss 0x806D10A8..0x806D10B0, last definition first. The draw
 * manager pointer stands in this file's data, 4 bytes behind the counter. */
unsigned int g_tornadoSecondaryVisualCount;
