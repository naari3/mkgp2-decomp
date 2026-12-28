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
#include "game/types/CameraView.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/ItemSpriteInline.h"
#include "game/DrawEffectPool.h"
#include "game/ItemTicks.h"

/* The magnet (ITEM_MAGNET, it_w_07_magnet.dat) while held: it stays in the
 * hand, turned to the camera, with its ring effect (Effect_MagnetRing_Update);
 * used, it goes with the ring. */
void Item_Tick_Magnet(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    float m[4][4];
    Vec *cam;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_W_07_MAGNET);
        Item_ShowFadingIn(self);
        w->fx = DrawEffect_SpawnDirect(Effect_MagnetRing_Update);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        Item_BuildLocalTransformFromHandJoint(1.0f, 0.0f, 1.0f, self, 1);
        cam = &g_drawEffectCamera.eye;
        self->rotation.x = Vec3_PitchTo(cam, &self->position);
        self->rotation.y = Vec3_HorizontalYawTo(cam, &self->position);
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(self->scale, m, m);
        Matrix4_PreMultiplyRotX(self->rotation.x, m, m);
        Matrix4_PreMultiplyRotY(self->rotation.y, m, m);
        Mtx44_Translate(m, m, self->position);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
        Item_HideInFirstPerson(self, w->driver);
        if (w->fx) {
            if (self->sprite.animated) {
                Effect_MagnetRing_FollowItem(w->fx, self->sprite.matrix, self->sprite.alpha);
            } else {
                Effect_MagnetRing_FollowItem(w->fx, self->sprite.matrix, 0.0f);
            }
        }
        if (w->launch) {
            if (w->fx) {
                w->fx->finished = 1;
            }
            ItemObject_FreeToPool(self);
        }
        break;
    }
}
