/* The kart's visual controller (KartVisual): wheel and tire effects, the
 * tornado model and its draw effect, .text 0x80056CB0..0x80058DE8.
 *
 * The file is built with -inline deferred: the whole file is read first and
 * the functions are generated from the last one to the first. They therefore
 * stand here in reverse address order, and the zero templates of the local
 * initializers (KartVisual::SpawnHitEffect, KartVisual::Tick,
 * KartVisual::InitDetails) come out in .rodata in source order, in front of
 * "tornado.dat". */
#include "game/Clamp.h"
#include "game/TerrainFlags.h"
#include "game/types/Matrix44.h"
#include "game/GameIds.h"
#include "game/PhysicsCollisionPrivate.h"
#include "game/types/math_fns.h"

#include "game/types/Vec.h"
#include "game/types/clNormal3D.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/KartDriver.h"
#include "game/types/Vec.h"
#include "game/ItemGroundProbe.h"
#include "game/DrawEffectKartFx.h"
#include "game/DrawEffectPool.h"
#include "game/clNormal3D.h"
#include "game/types/KartVisual.h"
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
void KartVisual_RenderCallback(void *e);

/* counts the second visuals set (heavy mushroom, invisibility); nothing reads it */
extern unsigned int g_kartVisualSecondaryCount;
class clDrawManager;
/* game/DrawEffectKartFx.h declares these on another view of the effect */

/* libm's double cos and sin; the unit takes no math header */

/* The pointers are const themselves, like C++ references: with plain float *
 * parameters the three stores are dropped after inlining. */
inline void ItemEffectBus::GetPosition(float *const x, float *const y, float *const z) const {
    *x = position[0];
    *y = position[1];
    *z = position[2];
}

inline void KartVisual::SetVisualState(int r, int restart) {
    if (r == 0) {
        return;
    }
    if ((unsigned char)restart == 1) {
        visualStateFrames = 0;
    }
    visualState = r;
    if (visualState == KARTVIS_HIT) {
        drawSpecialEffect = 1;
    }
}

inline void KartVisual::SetVisualState2(int r, int restart) {
    if (r == 0) {
        return;
    }
    if ((unsigned char)restart == 1) {
        secondaryVisualStateFrames = 0;
    }
    secondaryVisualState = r;
}

/* KartVisual::SetPrimaryItemVisual's steps, as inlined at the end of
 * KartVisual::ClearItemVisual (the self-call there passes no eq). */
inline void KartVisual::ReapplyCompact(int item, int restart) {
    int prev = primaryItem;
    unsigned char same = item == prev;
    int r;
    int r2;

    if (prev != -1) {
        ClearItemVisual(prev);
    }
    primaryItem = item;
    r = 0;
    r2 = 0;
    switch (item) {
    case ITEM_KYODAIKA_KINOKO:
        if (!same) {
            scaleMode = KARTSCALE_UNIFORM;
            targetScale.Set(1.5f, 1.5f, 1.5f);
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        r = KARTVIS_SLIPPERY;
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
        r = KARTVIS_POWER_GLOW;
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
        r = KARTVIS_WHITE_GLOW;
        break;
    case ITEM_HEAVY_KINOKO:
        r2 = KARTVIS_HEAVY;
        g_kartVisualSecondaryCount++;
        break;
    case ITEM_TOUMEI_KINOKO:
    case ITEM_REIKONKA:
        r2 = KARTVIS_INVISIBLE;
        g_kartVisualSecondaryCount++;
        break;
    }
    if (r != 0) {
        SetVisualState(r, restart);
    }
    if (r2 != 0) {
        SetVisualState2(r2, restart);
    }
}

/* 0x80058DDC size:0xC */
void KartVisual::TriggerShadowArea() {
    this->shadowAreaFrames = 2;
}

/* Shows the item's effect on the kart: the giant mushroom's scale-up, or a
 * visual state (the render callbacks KartVisual::DispatchEffectRenderByState
 * picks; 9 and 10, the heavy and invisible mushrooms', in the secondary
 * state). restart 1 starts the state's frame count again. */
void KartVisual::SetPrimaryItemVisual(int item, int restart) {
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
            this->scaleMode = KARTSCALE_UNIFORM;
            this->targetScale.Set(1.5f, 1.5f, 1.5f);
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        r = KARTVIS_SLIPPERY;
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
        r = KARTVIS_POWER_GLOW;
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
        r = KARTVIS_WHITE_GLOW;
        break;
    case ITEM_HEAVY_KINOKO:
        r2 = KARTVIS_HEAVY;
        g_kartVisualSecondaryCount++;
        break;
    case ITEM_TOUMEI_KINOKO:
    case ITEM_REIKONKA:
        r2 = KARTVIS_INVISIBLE;
        g_kartVisualSecondaryCount++;
        break;
    }
    if (r != 0) {
        SetVisualState(r, restart);
    }
    if (r2 != 0) {
        SetVisualState2(r2, restart);
    }
}

/* SetPrimaryItemVisual for the item that hit the kart: most hits give
 * KARTVIS_HIT, the electric stick's (and its kin's) KARTVIS_SHOCK_BLINK, the
 * high beam's KARTVIS_WHITE_GLOW; the shrinking potion and Boss Galaga shrink
 * the kart, the tornado fades its model for 60 frames. A hit without a visual
 * state gives 30 frames of the damage blink instead. */
void KartVisual::SetSecondaryItemVisual(int item, int restart) {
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
    /* 0x116..0x121: ids past the end of g_itemClassTable (278 rows), with no
     * names; car.cpp marks a kart struck by ITEM_DENGEKI_STICK as 0x11C. */
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = KARTVIS_HIT;
        break;
    case 0x120:
        break;
    }
    if (r == 0) {
        switch (item) {
        case ITEM_DEKATIBI_TIYA:
            if (this->isRaceKart == 0 && !same) {
                this->wheelScaleMode = WHEELSCALE_PULSE;
                this->wheelScaleStep = 0.1f;
            }
            r = KARTVIS_HIT;
            break;
        case ITEM_KAKUKAKU_TIYA:
            if (!same) {
                this->wheelScale = 1.2f;
            }
            r = KARTVIS_HIT;
            break;
        case ITEM_ONARA:
        case ITEM_ONARA_HIT:
        case 0x117:
        case 0x119:
        case 0x11D:
            r = KARTVIS_HIT;
            break;
        case ITEM_HIGH_BEAM_HIT:
            r = KARTVIS_WHITE_GLOW;
            break;
        case ITEM_TERESA:
        case ITEM_HARISENBON:
        case ITEM_DOKU_BANANA_HOU_2_HIT:
        case ITEM_GABYOU:
        case ITEM_DOKU_KINOKO:
        case ITEM_NEBANEBA_OIL:
        case ITEM_NEBANEBA_OIL_HIT:
        case ITEM_ONBORO_HANDLE:
            r = KARTVIS_HIT;
            break;
        case ITEM_DENGEKI_STICK:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = KARTVIS_SHOCK_BLINK;
            break;
        case ITEM_TIBIKKO_GUSURI:
            if (!same) {
                this->scaleMode = KARTSCALE_UNIFORM;
                this->targetScale.Set(0.75f, 0.75f, 0.75f);
            }
            break;
        case ITEM_TATUMAKI_HIT:
            this->model->SetJObjPositionXYZ(this->modelMatrix.v[12], this->modelMatrix.v[13],
                                            this->modelMatrix.v[14]);
            if (this->tireEffectsEnabled == 1) {
                this->model->SetColorAlphaOnly(0.3f, 0);
            } else {
                this->model->SetColorAlphaOnly(0.7f, 0);
            }
            this->renderFrames = 0x3C;
            break;
        case ITEM_BOSS_GARAGA:
            if (!same) {
                this->scaleMode = KARTSCALE_UNIFORM;
                this->targetScale.Set(0.2f, 0.2f, 0.2f);
            }
            break;
        case ITEM_PIE:
            break;
        case ITEM_USA_MIMI:
            break;
        }
    }
    if (r != 0) {
        SetVisualState(r, restart);
    } else if (!same) {
        this->itemCooldown = 0x1E;
    }
}

/* Undoes the visual state of an item; then re-applies whichever item is
 * still active. */
void KartVisual::ClearItemVisual(int item) {
    int r = 0;
    int r2 = 0;
    int prev;

    switch (item) {
    case ITEM_DOKU_BANANA_HOU_2_HIT:
    case 0x11E:
    case 0x11F:
    case 0x121:
        r = KARTVIS_HIT;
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
            r = KARTVIS_HIT;
            break;
        case ITEM_KYODAIKA_KINOKO:
        case ITEM_TIBIKKO_GUSURI:
            this->scaleMode = KARTSCALE_UNIFORM;
            this->targetScale.Set(1.0f, 1.0f, 1.0f);
            break;
        case ITEM_GUNYA_GUMMI:
            this->scaleMode = KARTSCALE_PER_AXIS;
            this->targetScale.Set(1.0f, 1.0f, 1.0f);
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
            r = KARTVIS_POWER_GLOW;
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
            r = KARTVIS_WHITE_GLOW;
            break;
        case ITEM_NURUNURU_KINOKO:
            r = KARTVIS_SLIPPERY;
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
            r = KARTVIS_HIT;
            break;
        case ITEM_HIGH_BEAM_HIT:
            r = KARTVIS_WHITE_GLOW;
            break;
        case ITEM_DENGEKI_STICK:
        case 0x116:
        case 0x118:
        case 0x11C:
            r = KARTVIS_SHOCK_BLINK;
            break;
        case ITEM_HEAVY_KINOKO:
            r2 = KARTVIS_HEAVY;
            break;
        case ITEM_TOUMEI_KINOKO:
        case ITEM_REIKONKA:
            r2 = KARTVIS_INVISIBLE;
            break;
        case ITEM_BOSS_GARAGA:
            this->scaleMode = KARTSCALE_UNIFORM;
            this->targetScale.Set(1.0f, 1.0f, 1.0f);
            break;
        }
    }
    if (r != 0) {
        if (r == KARTVIS_HIT) {
            if (this->isRaceKart == 0) {
                this->wheelScaleMode = WHEELSCALE_NORMAL;
            }
            TriggerWheelScaleAnim(1.0f);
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
        ReapplyCompact(prev, 1);
    } else if (this->secondaryItem != -1) {
        SetSecondaryItemVisual(this->secondaryItem, 1);
    }
}

/* 0x80058510 size:0x24 */
void KartVisual::SetSecondaryVisualState(int v, unsigned char reset) {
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
void KartVisual::ComposeRenderMatrix(const Matrix44 *src, Matrix44 *out) const {
    float x, y, z;

    out->Identity();
    out->m[0][0] *= 1.2f * this->scale.x;
    out->m[1][1] *= 1.2f * this->scale.y;
    out->m[2][2] *= 1.2f * this->scale.z;
    *out *= *src;

    ItemEffectBus *st = this->driver->GetItemBus();
    Matrix44 pose;
    pose.Identity();
    float angle = 0.017453292519943295 * Saturate<float>(this->lean, -10.0f, 10.0f);
    pose.RotateZ(angle);
    pose *= *out;
    out->Set(pose);

    if (st->HasFlag(0x10) == 1 || st->HasFlag(0x8) == 1) {
        float k = this->wheelScale;
        if (this->driver->itemBus->HasFlag(0x10) == 1) {
            k *= 1.0f + (1.0f - fabsf(sinf(this->spinAngle)));
        }
        out->m[3][1] += this->wheelHeight * (k - 1.0f);
    }
    st->GetPosition(&x, &y, &z);
    out->m[3][0] += x;
    out->m[3][1] += y;
    out->m[3][2] += z;
}

/* 0x80057A4C size:0x40 */
void KartVisual::SetScale(unsigned char now, float x, float y, float z) {
    if (now == 1) {
        this->scale.Set(x, y, z);
        this->targetScale.Set(x, y, z);
    } else {
        this->scaleMode = KARTSCALE_PER_AXIS;
        this->targetScale.Set(x, y, z);
    }
}

/* 0x80057A18 size:0x34 */
void KartVisual::TriggerWheelScaleAnim(float v) {
    this->wheelScaleMode = WHEELSCALE_TARGET;
    this->targetWheelScale = v;
    if (this->targetWheelScale > this->wheelScale) {
        this->wheelScaleStep = 0.1f;
    } else {
        this->wheelScaleStep = (-0.1f);
    }
}

/* 0x80057A08 size:0x10 */
void KartVisual::SetSpinAngle(float v) {
    this->previousSpinAngle = this->spinAngle;
    this->spinAngle = v;
}

/* 0x80057A00 size:0x8 */
float KartVisual::GetSpinAngle() {
    return this->spinAngle;
}

/* 0x800579D8 size:0x28 */
void KartVisual::SetSquashY(float y) {
    this->scaleMode = KARTSCALE_UNSQUASH;
    this->targetScale.Set(1.0f, y, 1.0f);
    this->scale.Set(1.0f, y, 1.0f);
}

/* 0x80057960 size:0x78 */
void KartVisual::SpawnHitEffect(float x, float y, float z, float centerX, float centerY, float centerZ,
                                   float scale) {
    if (this->x14) {
        Vec pos = { x, y, z };
        DrawEffect_SpawnWithDescriptor(DRAWFX_NONE, pos);
    }
}

/* 0x800578DC size:0x84: copies a 4x4 matrix to e+0x1C. The pointer-to-const
 * source gets its own alias set (GC/2.6), so each load runs one ahead of the
 * previous store. */
void KartVisual::SetModelMatrix(const float *m) {
    modelMatrix.Set(*(const Matrix44 *)m);
}

/* 0x800578D4 size:0x8 */
void KartVisual::SetSteer(float v) {
    this->steer = v;
}

/* 0x800578C4 size:0x10 */
void KartVisual::SetMatrixRow(float x, float y, float z) {
    this->matrixRow.Set(x, y, z);
}

/* 0x8005785C size:0x68 */
void KartVisual::ResetTireStrength(float a, float b) {
    SetTireStrengthAndRate(a, b);
    this->tireStrength = this->initialTireStrength;
}

/* 0x800577FC size:0x60 */
void KartVisual::SetTireStrengthAndRate(float a, float b) {
    this->initialTireStrength = Saturate<float>(a, 0.0f, 1.0f);
    this->tireRate = Saturate<float>(b, 0.0f, 1.0f);
}

/* 0x800577C8 size:0x34 */
void KartVisual::SuppressTireEffect() {
    this->suppressTireEffect = 1;
    this->effect->SetTerrainTypes(0, 0);
}

/* 0x800577B0 size:0x18 */
void KartVisual::SetFullTireStrength(unsigned char on) {
    this->fullTireStrength = on;
    if (!on) {
        this->targetLean = 0.0f;
    }
}

/* 0x800577A8 size:0x8 */
void KartVisual::SetTargetLean(float v) {
    this->targetLean = v;
}

/* 0x8005778C size:0x1C */
void KartVisual::ResumeTireEffect(float v) {
    if (this->suppressTireEffect == 1) {
        this->pendingTireStrength = v;
    }
    this->suppressTireEffect = 0;
}

/* 0x80057738 size:0x54 */
void KartVisual::SetTerrainTypes(unsigned int leftFlags, unsigned int rightFlags) {
    this->leftTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(leftFlags));
    this->rightTerrainType = Terrain_FlagsToTypeId(Terrain_ApplyCup2FlagPatch(rightFlags));
}

/* 0x8005771C size:0x1C */
void KartVisual::SetDashFx(unsigned char on) {
    this->dashFx = on;
    if (this->dashFx == 1) {
        this->dashFxFrames = -1;
    }
}

/* 0x800576D8 size:0x44 */
void KartVisual::PulseDashFx() {
    this->effect->SetDashFx(0);
    this->dashFx = 1;
    this->dashFxFrames = 15;
}

/* Each frame: counts down the shadow-area, cooldown and tornado-fade frames
 * (the tornado spins and fades the model), reports a stuck item, eases the
 * wheel scale to 1, to its target or by its step, sets the tire effects and
 * the dash effect (with its frame count), leans the kart (by 10 more while
 * ITEMFX bit 0x20 is set, the side from actionMode), and eases the kart's
 * scale back to 1 or to targetScale. */
void KartVisual::Tick(int display) {
    float old;
    ItemEffectBus *st;
    float l;
    float r;

    st = this->driver->itemBus;
    if (this->shadowAreaFrames > 0) {
        this->shadowAreaFrames--;
    }
    if (st->HasOrHadFlag(ITEMFX_KIN_STUCK) == 1) {
        this->driver->ReportStuckItem(st->heldItemType);
    } else {
        this->driver->ReportStuckItem(-1);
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
        this->model->SetColorAlphaOnly(Saturate<float>(2.0f * ((float)this->renderFrames / 60.0f), 0.0f,
                                                       this->tireEffectsEnabled == 1 ? 0.3f : 0.7f),
                                       0);
    }

    old = this->wheelScale;
    switch (this->wheelScaleMode) {
    case WHEELSCALE_NORMAL:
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
    case WHEELSCALE_TARGET:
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
    case WHEELSCALE_PULSE: {
        float d = this->wheelScaleStep;
        float v = old + d;
        if (v > 1.25f || v < 0.75f) {
            this->wheelScaleStep = -d;
        }
        this->wheelScale = Saturate<float>(v, 0.75f, 1.25f);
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
        this->tireStrength = Saturate<float>(this->tireStrength + inc, 0.0f, max);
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
    if (this->tireEffectsEnabled == 0 || this->suppressTireEffect == 1 || this->dashFx == 1) {
        l = 0.0f;
        r = l;
    }
    this->effect->SetAverageTireStrength(l, r);

    if (this->dashFx == 1) {
        this->effect->SetDashFx(1);
        if (this->dashFxFrames > 0) {
            this->dashFxFrames--;
            if (this->dashFxFrames == 0) {
                this->effect->SetDashFx(0);
                this->dashFx = 0;
            }
        }
    } else {
        this->effect->SetDashFx(0);
        this->dashFxFrames = 0;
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
        if (st->HasFlag(0x20) == 1) {
            if (st->actionMode == 1) {
                add = (-10.0f);
            } else {
                add = 10.0f;
            }
        }
        this->lean = this->lean + Saturate<float>(this->targetLean + add - this->lean, (-1.5f), 1.5f);
        st->timer48 = 0.017453292519943295 * this->lean;
    }
    if (this->drawSpecialEffect == 1) {
        this->effect->SetDrawSpecialEffect(1);
    } else {
        this->effect->SetDrawSpecialEffect(0);
    }

    if (this->scaleMode == KARTSCALE_NONE) {
        return;
    }
    switch (this->scaleMode) {
    case KARTSCALE_UNSQUASH:
        this->scale.y += 0.016666668f;
        if (this->scale.y > 1.0f) {
            this->scale.y = 1.0f;
            this->scaleMode = KARTSCALE_NONE;
        }
        break;
    case KARTSCALE_UNIFORM: {
        float t = this->targetScale.y;
        float c = this->scale.y;
        if (c < t) {
            c += 0.026f;
            if (c > t) {
                this->scaleMode = KARTSCALE_NONE;
                c = t;
            }
        } else if (c > t) {
            c -= 0.028f;
            if (c < t) {
                this->scaleMode = KARTSCALE_NONE;
                c = t;
            }
        }
        this->scale.Set(c, c, c);
        break;
    }
    case KARTSCALE_PER_AXIS: {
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
            this->scaleMode = KARTSCALE_NONE;
        }
        break;
    }
    }
}

/* KartVisual::SubmitRender @ 0x80056F40: queue KartVisual_RenderCallback
 * at the effect's joint position unless the race is seen from this kart's driver seat. */
void KartVisual::SubmitRender() {
    Vec pos;

    if (Kart_IsFirstPersonViewer(this->driver) == 0 && this->renderFrames > 0) {
        this->model->GetJObjPositionVec(&pos);
        teSingleton<clDrawManager>::GetInstance()
            ->AddSorted(KartVisual_RenderCallback, this->model, pos.x, pos.y, pos.z, 30.0f);
    }
}

/* 0x80056F1C size:0x24 */
void KartVisual_RenderCallback(void *e) {
    ((struct clNormal3D *)e)->RenderJObjTree(7);
}

/* KartVisual::KartVisual @ 0x80056EC0 (size 0x5C). The three Vec3c members have
 * an empty destructor (the shared Vec3c::~Vec3c), which gives the exception
 * table its destroy-member actions. */
KartVisual::KartVisual(unsigned char raceKart, KartDriver *drv, float x, float y, int character,
                             unsigned char tireEffects, float z) {
    isRaceKart = raceKart;
    characterId = character;
    tireEffectsEnabled = tireEffects;
    driver = drv;
    effect = 0;
    x14 = 0;
    wheelHeight = 1.0296825f;
    model = 0;
    InitDetails(drv, x, y, z);
}

/* KartVisual::InitDetails @ 0x80056CB0 (size 0x210). The spawn position
 * comes in f1..f3, passed straight through from the constructor. */
void KartVisual::InitDetails(KartDriver *drv, float x, float y, float z) {
    int i;
    Vec pos = { x, y, z };
    this->effect = DrawEffect_SpawnWithDescriptor(DRAWFX_KART, pos);
    this->effect->SetTarget((int)drv);
    SetMatrixRow(0.0f, 0.0f, 0.0f);
    this->localMatrix.Identity();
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
    this->dashFx = 0;
    this->dashFxFrames = 0;
    this->scaleMode = KARTSCALE_NONE;
    this->scale.Set(1.0f, 1.0f, 1.0f);
    this->targetScale.Set(1.0f, 1.0f, 1.0f);
    this->flagF8 = 0;
    this->valueFC = 0.0f;
    this->wheelScaleMode = WHEELSCALE_NORMAL;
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
unsigned int g_kartVisualSecondaryCount;
