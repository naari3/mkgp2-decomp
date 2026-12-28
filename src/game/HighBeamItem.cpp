/* The onara and the high beam: Item_Tick_Onara, then the HighBeamItem
 * functions (this unit was BombItem.c).
 *
 * Item_Tick_Onara (0x800FBBD4): the onara (ITEM_ONARA). State 0 waits for the
 * use flag, then lights the kart wave glow, plays its sound at the kart and
 * starts a 10-frame countdown. State 1 spawns the cloud (ITEM_ONARA_HIT,
 * Item_Tick_SmokeCloud) by the kart once it runs out and frees the item. All
 * four item timers tick down every frame. */
#include "game/ItemTimer.h"
#include "game/types/Vec.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectFreeInline.h"
#include "game/MathLib.h"

#include "game/types/DrawEffect.h"

#include "game/types/ItemObject.h"
#include "game/DrawEffectAccess.h"

#include "game/DrawEffectSmokeFx.h"
#include "game/SoundMgr_SE.h"
#include "game/ItemObjectManager.h"
#include "game/ItemDispose.h"
#include "game/Item.h"
#include "game/ItemTicks.h"
#include "game/types/BombWork.h"
#include "game/types/KartDriver.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/types/VfxSlot.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/types/math_fns.h"
#include "game/ItemFinish.h"
#include "game/ItemStateInline.h"
#include "game/DrawEffectPool.h"
#include "game/types/MtxTypes.h"
#include "game/DrawEffectSlotInline.h"
const Vec g_onaraCloudOffset = { 0.0f, 10.0f, -10.0f };

/* Defined below. */
void Item_HighBeam_UpdateBeam(ItemObject *self, float (*mtx)[4]);
void Item_HighBeam_InitOrDestroyBeam(ItemObject *self);

/* The sub steps of the used high beam (0 is ITEM_STEP_SETUP). */
enum HighBeamSubStep {
    HIGHBEAM_MOUNT = 1, /* moves to the front of the kart, then the beam starts */
    HIGHBEAM_SHINE = 2, /* 600 frames (900 aliased), or until the effect ends */
    HIGHBEAM_FADE = 3
};

/* Item_Tick_HighBeam (0x800FC854): the high beam (ITEM_HIGH_BEAM,
 * it_b_01_high_beam.dat) in the kart's hand. State 1 keeps it on the hand
 * joint until it is used (flag 1) or discarded (flag 2). Once used, phase 0
 * starts the timer (900 or 600 frames by team) and phase 1 grows it in and
 * spawns the beam (Item_HighBeam_InitOrDestroyBeam), phase 2 ends it when
 * the timer runs out or the kart loses the item flag, and phase 3 fades it
 * out. While thrown it rides in front of the
 * kart, lerped from the hand matrix. State 3 frees the item. */
void Item_Tick_HighBeam(ItemObject *self) {
    Mtx44 m;
    Mtx44 root;
    Mtx44 local;
    Mtx m34;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_B_01_HIGH_BEAM);
        self->sprite.SetMatrixSourceEnabled(1);
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case ITEM_STEP_SETUP:
            self->sprite.alpha = 0.0f;
            self->step++;
        case ITEM_STEP_HELD:
            Item_BuildLocalTransformFromHandJoint(2.0f, 2.356194f, 1.2f, self, 1);
            Item_HideInFirstPerson(self, self->common.driver);
            switch (self->common.launch) {
            case ITEM_LAUNCH_RELEASE:
                self->sprite.animated = 1;
                self->common.launch = 0;
                self->sprite.alpha = 1.0f;
                Item_NextStep(self);
                break;
            case ITEM_LAUNCH_DISCARD:
                self->common.launch = 0;
                Item_Finish(self);
                break;
            }
            break;
        case ITEM_STEP_THROWN:
            switch (self->subStep) {
            case ITEM_STEP_SETUP:
                self->common.u14.tether = 0.0f;
                if (self->common.aliased) {
                    self->common.timers[0] = 900;
                } else {
                    self->common.timers[0] = 600;
                }
                SoundMgr_PlaySE_Positional(0x83, self->position, 0);
                self->subStep++;
            case HIGHBEAM_MOUNT:
                self->common.u14.tether += 0.1f;
                if (1.0f < self->common.u14.tether) {
                    self->common.u14.tether = 1.0f;
                    self->common.child = ItemObject_AllocFromPool(Item_HighBeam_InitOrDestroyBeam);
                    if (self->common.child != 0) {
                        self->common.child->common.aliased = self->common.aliased;
                        self->common.child->common.driver = self->common.driver;
                        self->common.child->common.owner = self->common.owner;
                    }
                    self->subStep++;
                }
                break;
            case HIGHBEAM_SHINE:
                if (!self->common.driver->itemBus->HasFlag(ITEMFX_HIGH_BEAM)) {
                    self->common.timers[0] = 0;
                }
                if (self->common.timers[0] == 0) {
                    if (self->common.child != 0) {
                        self->common.child->common.launch = ITEM_LAUNCH_RELEASE;
                        Item_HighBeam_InitOrDestroyBeam(self->common.child);
                        self->common.child = 0;
                    }
                    self->subStep++;
                }
                break;
            case HIGHBEAM_FADE:
                Item_FadeOut(self, 0.1f);
                break;
            }
            Item_HideInFirstPerson(self, self->common.driver);
            Mtx_TransposeToMtx44(root, self->common.driver->GetKartRootMtx());
            Matrix4_Identity(local);
            Matrix4_PreMultiplyRotX(0.087266445f, local, local);
            Matrix4_PreMultiplyTranslation(0.0f, 3.0f, 10.0f, local, local);
            Matrix4_Multiply(m, local, root);
            Matrix4_Identity(local);
            Mtx44_Scale_Uniform(1.5f, local, local);
            Matrix4_Multiply(m, local, m);
            Mtx_TransposeFromMtx44(m34, m);
            Mtx_Lerp(self->sprite.matrix, m34, self->sprite.matrix, self->common.u14.tether);
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            self->scale = 1.5f * self->common.driver->GetItemSizeFactor();
            Item_HighBeam_UpdateBeam(self->common.child, self->sprite.matrix);
            break;
        }
        break;
    case ITEM_STATE_REACT:
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }
    ItemObject_TickTimers(self->common.timers);
}

/* Sets up the high beam's beam effect and its three glows (hidden, the
 * item now counted as ITEM_HIGH_BEAM_HIT), and frees them all when let go. */
void Item_HighBeam_InitOrDestroyBeam(ItemObject *self) {
    BombWork *work = (BombWork *)self->work;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->released = 0;
        self->kind = ITEM_HIGH_BEAM_HIT;
        self->sprite.modelIndex = 0x9B; /* no_model */
        work->fx[0] = DrawEffect_SpawnDirect(Effect_Noop_Update);
        if (work->fx[0] != 0) {
            work->fx[0]->slot.BindResource(FXMODEL_IT_B_01_HIGH_BEAM);
            work->fx[0]->slot.SetMatrixSourceEnabled(1);
            work->fx[0]->slot.flags = 4;
            work->fx[0]->slot.SetAnimSpeed(0.3f);
            work->fx[0]->slot.visible = 0;
        }
        for (i = 1; i < 4; i++) {
            work->fx[i] = DrawEffect_SpawnDirect(Effect_Noop_Update);
            if (work->fx[i] != 0) {
                work->fx[i]->slot.BindResource(FXMODEL_MARUBOKE_G);
                work->fx[i]->slot.SetMatrixSourceEnabled(1);
                work->fx[i]->slot.flags = 4;
                work->fx[i]->slot.visible = 0;
            }
        }
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if (work->launch) {
            DrawEffect_FreeAndClear(&work->fx[0]);
            for (i = 1; i < 4; i++) {
                DrawEffect_FreeAndClear(&work->fx[i]);
            }
            ItemObject_FreeToPool(self);
        }
        break;
    }
}

static float HighBeam_Scale(ItemObject *self) {
    return 1.5f * (((BombWork *)self->work)->driver)->GetItemSizeFactor();
}

/* Item_HighBeam_UpdateBeam: places the high beam's light
 * (ITEM_HIGH_BEAM_HIT). It hits drivers in two growing radii around the beam
 * matrix, then four effects are laid out along the beam's reach: the flash
 * at the centre, a wall splash where a wall cuts the reach short, and two
 * ground shockwave rings, each tilted to the ground and faded with the
 * distance. */
void Item_HighBeam_UpdateBeam(ItemObject *self, float (*mtx)[4]) {
    BombWork *w = (BombWork *)self->work;
    float m[4][4];
    float splashMtx[4][4];
    float ringMtx[4][4];
    float ring2Mtx[4][4];
    Vec center;
    Vec hit;
    Vec nrm;
    Vec step;
    Vec rel;
    Vec p;
    Vec ring2Offset;
    DrawEffect *e;
    int blocked;
    float dist;
    float reach;
    float stretchX;
    float reachRatio;
    float heightLimit;
    float height;
    float ring2Reach;
    float stretchZ;
    float groundY;
    float ring2GroundY;

    if (self == 0) {
        return;
    }
    Mtx_TransposeToMtx44(m, mtx);
    Mtx44_GetTranslation_ColMajor(&center, m);
    self->rotation.y = Mtx44_GetYawOfPosZ(m);
    self->rotation.x = Mtx44_GetPitchOfPosZ(m);
    Vec3_Set(&self->position, 0.0f, 0.0f, 25.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->scale = 10.0f * (1.5f * (((BombWork *)self->work)->driver)->GetItemSizeFactor());
    Item_PropagateHitToDriversInRadius(self, w->driver);
    Vec3_Set(&self->position, 0.0f, 0.0f, 50.0f);
    Mtx44_TransformVec3(&self->position, m, self->position);
    self->scale = 15.0f * HighBeam_Scale(self);
    Item_PropagateHitToDriversInRadius(self, w->driver);

    e = w->fx[0];
    if (e != 0) {
        Mtx_Copy(e->slot.mtx, mtx);
        Mtx44_GetTranslation_RowMajor(&e->pos, e->slot.mtx);
        e->scale = HighBeam_Scale(self);
        e->slot.visible = 1;
        DrawEffect_HideInFirstPerson(e, w->driver);
        e->slot.TickAnim(1);
    }

    dist = Vec3_HorizontalDistance(&center, &self->position);
    reach = dist;
    Vec3_Copy(&hit, &self->position);
    blocked = ItemObject_RaycastWall(center, self->position, &hit, &nrm);
    if (blocked) {
        Vec3_Subtract_DestFirst(&step, &self->position, &center);
        Vec3_Scale((1.0f / dist) * Vec3_HorizontalDistance(&center, &hit), &step, &step);
        Vec3_Add_DestFirst(&hit, &center, &step);
        Vec3_Set(&step, 0.0f, 0.0f, -1.0f);
        Vec2_RotateY(&step, &step, Vec3_ToYaw(&nrm));
        Vec3_Add_DestFirst(&hit, &hit, &step);
        reach = Vec3_HorizontalDistance(&center, &hit);
    }

    e = w->fx[1];
    if (e != 0) {
        if (blocked) {
            Vec3_Copy(&e->pos, &hit);
            e->rot.y = Angle_Wrap(3.141592f + Vec3_ToYaw(&nrm));
            e->scale = reach / dist;
            if (e->scale < 0.2f) {
                e->scale = 0.2f;
            }
            if (1.0f < e->scale) {
                e->scale = 1.0f;
            }
            e->scale *= 0.2f * self->scale;
            e->slot.alpha = (dist - reach) / dist;
            if (1.0f < e->slot.alpha) {
                e->slot.alpha = 1.0f;
            }
            stretchX = 3.0f * (FAbs_FloatAsDouble(Angle_Wrap(self->rotation.y - Vec3_ToYaw(&nrm))) /
                         1.570796f) +
                 1.0f;
            Vec3_Subtract_DestFirst(&rel, &center, &e->pos);
            Vec2_RotateY(&rel, &rel, -e->rot.y);
            e->rot.z = atan2f(rel.y, rel.x);
            Matrix4_Identity(splashMtx);
            Mtx44_Scale_PerAxis(splashMtx, splashMtx, e->scale * stretchX, e->scale, e->scale);
            Matrix4_PreMultiplyRotZ(e->rot.z, splashMtx, splashMtx);
            Matrix4_PreMultiplyRotY(e->rot.y, splashMtx, splashMtx);
            Mtx44_Translate(splashMtx, splashMtx, e->pos);
            Mtx_TransposeFromMtx44(e->slot.mtx, splashMtx);
            e->slot.TickAnim(1);
            e->slot.visible = 1;
        } else {
            e->slot.visible = 0;
        }
    }

    e = w->fx[2];
    if (e != 0) {
        if (ItemObject_GetGroundTypeAt(hit, &groundY, 0)) {
            reachRatio = reach / dist;
            heightLimit = 5.0f * reachRatio;
            height = hit.y - groundY;
            if (height < heightLimit) {
                Vec3_Copy(&e->pos, &hit);
                e->pos.y = groundY;
                e->rot.y = self->rotation.y;
                e->rot.x = Item_ProbeForwardGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                e->rot.z = Item_ProbeLateralGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                e->pos.y += 2.0f;
                e->scale = reachRatio * (heightLimit - height) / heightLimit;
                if (e->scale < 0.2f) {
                    e->scale = 0.2f;
                }
                if (1.0f < e->scale) {
                    e->scale = 1.0f;
                }
                e->scale *= 0.2f * self->scale;
                e->slot.alpha = (dist - reach) / dist;
                if (1.0f < e->slot.alpha) {
                    e->slot.alpha = 1.0f;
                }
                stretchZ = 3.0 * ((0.2617993298918009 -
                             FAbs_FloatAsDouble(Angle_Wrap(self->rotation.x - e->rot.x))) /
                            0.26179933547973633) +
                     1.0;
                if (4.0f < stretchZ) {
                    stretchZ = 4.0f;
                }
                Matrix4_Identity(ringMtx);
                Matrix4_PreMultiplyRotX(-1.570796f, ringMtx, ringMtx);
                Mtx44_Scale_PerAxis(ringMtx, ringMtx, e->scale, e->scale, e->scale * stretchZ);
                Matrix4_PreMultiplyRotZ(e->rot.z, ringMtx, ringMtx);
                Matrix4_PreMultiplyRotX(e->rot.x, ringMtx, ringMtx);
                Matrix4_PreMultiplyRotY(e->rot.y, ringMtx, ringMtx);
                Mtx44_Translate(ringMtx, ringMtx, e->pos);
                Mtx_TransposeFromMtx44(e->slot.mtx, ringMtx);
                e->slot.visible = 1;
            } else {
                e->slot.visible = 0;
            }
        } else {
            e->slot.visible = 0;
        }
    }

    e = w->fx[3];
    if (e != 0) {
        ring2Reach = reach - 5.0f;
        if (0.0f < ring2Reach) {
            Vec3_Subtract_DestFirst(&ring2Offset, &hit, &center);
            Vec3_ScaleXZ(&ring2Offset, &ring2Offset, (1.0f / reach) * ring2Reach);
            Vec3_Add_DestFirst(&p, &center, &ring2Offset);
            if (ItemObject_GetGroundTypeAt(p, &ring2GroundY, 0)) {
                float heightLimit;
                float height;
                float reachRatio;
                float stretchZ;
                reachRatio = ring2Reach / dist;
                heightLimit = 5.0f * reachRatio;
                height = p.y - ring2GroundY;
                if (height < heightLimit) {
                    Vec3_Copy(&e->pos, &p);
                    e->pos.y = ring2GroundY;
                    e->rot.y = self->rotation.y;
                    e->rot.x = Item_ProbeForwardGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                    e->rot.z = Item_ProbeLateralGroundPitch(e->pos, e->rot.y, 5.0f, 0.0f);
                    e->pos.y += 2.0f;
                    e->scale = reachRatio;
                    if (e->scale < 0.2f) {
                        e->scale = 0.2f;
                    }
                    e->scale *= 0.1f * self->scale;
                    e->slot.alpha = (heightLimit - height) / heightLimit;
                    if (1.0f < e->slot.alpha) {
                        e->slot.alpha = 1.0f;
                    }
                    stretchZ = 3.0 * ((0.2617993298918009 -
                                 FAbs_FloatAsDouble(Angle_Wrap(self->rotation.x - e->rot.x))) /
                                0.26179933547973633) +
                         1.0;
                    if (4.0f < stretchZ) {
                        stretchZ = 4.0f;
                    }
                    Matrix4_Identity(ring2Mtx);
                    Matrix4_PreMultiplyRotX(-1.570796f, ring2Mtx, ring2Mtx);
                    Mtx44_Scale_PerAxis(ring2Mtx, ring2Mtx, e->scale, e->scale, e->scale * stretchZ);
                    Matrix4_PreMultiplyRotZ(e->rot.z, ring2Mtx, ring2Mtx);
                    Matrix4_PreMultiplyRotX(e->rot.x, ring2Mtx, ring2Mtx);
                    Matrix4_PreMultiplyRotY(e->rot.y, ring2Mtx, ring2Mtx);
                    Mtx44_Translate(ring2Mtx, ring2Mtx, e->pos);
                    Mtx_TransposeFromMtx44(e->slot.mtx, ring2Mtx);
                    e->slot.visible = 1;
                } else {
                    e->slot.visible = 0;
                }
            } else {
                e->slot.visible = 0;
            }
        }
    }
}

/* Wario's gas: on use the gas effect and sound 0xB7, then 10 frames later
 * the gas cloud (ITEM_ONARA_HIT) behind the kart; then the item goes. */
void Item_Tick_Onara(ItemObject *self) {
    DrawEffect *glow;
    ItemObject *cloud;
    Vec pos;
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        if (self->common.launch) {
            glow = DrawEffect_SpawnDirect(Effect_WarioGas_Update);
            if (glow != 0) {
                glow->work.driver = self->common.driver;
            }
            Mtx44_GetTranslation_RowMajor(&pos, self->common.driver->GetKartRootMtx());
            SoundMgr_PlaySE_Positional(0xB7, pos, 0);
            self->common.timers[0] = 10;
            self->state++;
        }
        break;
    case ITEM_STATE_ACTIVE:
        if (self->common.timers[0] == 0) {
            cloud = ItemObject_SpawnWithAlias(ITEM_ONARA_HIT, 0xFF);
            if (cloud != 0) {
                cloud->common.aliased = self->common.aliased;
                cloud->common.aliasKind = self->common.aliasKind;
                Mtx_TransposeToMtx44(m, self->common.driver->GetKartRootMtx());
                Mtx44_TransformVec3(&cloud->position, m, g_onaraCloudOffset);
                cloud->common.owner = self->common.owner;
                cloud->common.driver = self->common.driver;
            }
            Item_Dispose(self);
            return;
        }
        break;
    }
    ItemObject_TickTimers(self->common.timers);
}
