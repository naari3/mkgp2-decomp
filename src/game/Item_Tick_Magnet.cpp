/* 0x80119234..0x801193F4: the magnet (ITEM_MAGNET, it_w_07_magnet.dat) while
 * held. */
#include "game/types/ItemObject.h"
#include "game/GameIds.h"
#include "game/types/DrawEffect.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/Vec.h"

#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectSpriteFx.h"
#include "game/MathLib.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"

/* The magnet stays in the hand, turned to the camera, with its ring effect
 * (Effect_MagnetRing_Update); used, it goes with the ring. */
void Item_Tick_Magnet(ItemObject *self) {
    ItemWorkCommon *work = &self->common;
    float m[4][4];
    Vec *camera;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_07_MAGNET);
        self->ShowFadingIn();
        work->fx = DrawEffect_SpawnDirect(Effect_MagnetRing_Update);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        Item_BuildLocalTransformFromHandJoint(1.0f, 0.0f, 1.0f, self, ITEMHOLD_FADE_IN);
        camera = &g_drawEffectCamera.eye;
        self->rotation.x = Vec3_PitchTo(camera, &self->position);
        self->rotation.y = Vec3_HorizontalYawTo(camera, &self->position);
        Matrix4_FromScale(m, self->scale);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        self->sprite.SetMatrix(m);
        self->HideInFirstPerson(work->driver);
        if (work->fx) {
            if (self->sprite.animated) {
                work->fx->MagnetRing_FollowItem(self->sprite.matrix, self->sprite.alpha);
            } else {
                work->fx->MagnetRing_FollowItem(self->sprite.matrix, 0.0f);
            }
        }
        if (work->launch) {
            if (work->fx) {
                work->fx->finished = 1;
            }
            self->FreeToPool();
        }
        break;
    }
}
