/* 0x800DF56C..0x800DFC9C: how the shell-type items (barrel, eggs, Kuppa
 * shell, blocks, ...) break into flying pieces: the piece tables,
 * Item_ShellPile_Spawn and the pieces' tick. */
#include "game/ItemFinish.h"
#include "game/types/ItemObject.h"
#include "game/ItemSpriteInline.h"
#include "game/types/HSD_JObj.h"
#include "game/types/DrawEffect.h"
#include "game/ItemTimer.h"
#include "game/GameIds.h"
#include "game/types/ItemWorkCommon.h"
#include "game/types/ShellPileConfig.h"
#include "game/types/Vec.h"
#include "game/Item.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/ItemObjectManager.h"
#include "game/KartItem.h"
#include "game/MathLib.h"
#include "game/clGame.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectHitFx.h"
#include "game/ShellPile.h"

/* How each shell-type item breaks into pieces (.data 0x8041EEC0..0x80420808). */
/* ITEM_TARU */
static ShellPilePieceDef sPieces37[18] = {
    { "item_hahen_taru_futa_joint", { -1.85f, 0.0f, 0.0f }, 0.0f },
    { "item_hahen_taru_futa_joint", { 1.85f, 0.0f, 0.0f }, 0.0f },
    { "item_hahen_taru1_joint", { 0.0722f, 1.412f, 0.3451f }, 0.0f },
    { "item_hahen_taru1_joint", { 0.0722f, -0.3451f, 1.412f }, 90.0f },
    { "item_hahen_taru1_joint", { 0.0722f, -1.412f, -0.3451f }, -180.0f },
    { "item_hahen_taru1_joint", { 0.0722f, 0.3451f, -1.412f }, -90.0f },
    { "item_hahen_taru2_joint", { 1.3688f, 0.8582f, 0.8582f }, 0.0f },
    { "item_hahen_taru2_joint", { 1.3688f, -0.8582f, 0.8582f }, 90.0f },
    { "item_hahen_taru2_joint", { 1.3688f, -0.8582f, -0.8582f }, -180.0f },
    { "item_hahen_taru2_joint", { 1.3688f, 0.8582f, -0.8582f }, -90.0f },
    { "item_hahen_taru3_joint", { -0.1078f, 0.3361f, 1.49f }, 0.0f },
    { "item_hahen_taru3_joint", { -0.1078f, -1.49f, 0.3361f }, 90.0f },
    { "item_hahen_taru3_joint", { -0.1078f, -0.3361f, -1.49f }, -180.0f },
    { "item_hahen_taru3_joint", { -0.1078f, 1.49f, -0.3361f }, -90.0f },
    { "item_hahen_taru4_joint", { -0.5562f, 1.0339f, 0.9682f }, 0.0f },
    { "item_hahen_taru4_joint", { -0.5562f, -0.9682f, 1.0339f }, 90.0f },
    { "item_hahen_taru4_joint", { -0.5562f, -1.0339f, -0.9682f }, -180.0f },
    { "item_hahen_taru4_joint", { -0.5562f, 0.9682f, -1.0339f }, -90.0f }
};
static ShellPileConfig sPile37 = { 59 /* it_r_01_taru.dat */, "item_center_taru_joint", "item_taru_joint", 18, 1, { 0 }, sPieces37, 1.0f };
/* ITEM_GOROGOR_TAMAGO */
static ShellPilePieceDef sPieces38[8] = {
    { "item_hahen_1_joint", { -0.8641f, 2.4943f, 0.349f }, 0.0f },
    { "item_hahen_2_joint", { -0.3348f, -2.3975f, -1.5395f }, 0.0f },
    { "item_hahen_3_joint", { 1.2224f, 1.9378f, 0.7083f }, 0.0f },
    { "item_hahen_4_joint", { 1.8905f, -1.0804f, 1.1595f }, 0.0f },
    { "item_hahen_5_joint", { -0.791f, 0.6837f, 1.8665f }, 0.0f },
    { "item_hahen_6_joint", { -1.6972f, -1.9877f, 0.9294f }, 0.0f },
    { "item_hahen_7_joint", { 1.1099f, 0.0561f, -1.8731f }, 0.0f },
    { "item_hahen_8_joint", { -1.5214f, 1.1684f, -0.9563f }, 0.0f }
};
static ShellPileConfig sPile38 = { 60 /* it_p_01_goro_egg.dat */, "item_center_joint", "item_goro_egg_joint", 8, 1, { 0 }, sPieces38, 1.0f };
/* ITEM_NAZO_NO_TAMAGO */
static ShellPilePieceDef sPieces77[8] = {
    { "item_hahen_1_joint", { -0.8641f, 2.4943f, 0.349f }, 0.0f },
    { "item_hahen_2_joint", { -0.3348f, -2.3975f, -1.5395f }, 0.0f },
    { "item_hahen_3_joint", { 1.2224f, 1.9378f, 0.7083f }, 0.0f },
    { "item_hahen_4_joint", { 1.8905f, -1.0804f, 1.1595f }, 0.0f },
    { "item_hahen_5_joint", { -0.791f, 0.6837f, 1.8665f }, 0.0f },
    { "item_hahen_6_joint", { -1.6972f, -1.9877f, 0.9294f }, 0.0f },
    { "item_hahen_7_joint", { 1.1099f, 0.0561f, -1.8731f }, 0.0f },
    { "item_hahen_8_joint", { 1.5214f, 1.1684f, -0.9563f }, 0.0f }
};
static ShellPileConfig sPile77 = { 114 /* it_p_03_mystery_egg.dat */, "item_center_joint", "item_mystery_egg_joint", 8, 1, { 0 }, sPieces77, 1.0f };
/* ITEM_KUPPA_NO_KOURA */
static ShellPilePieceDef sPieces41[8] = {
    { "it_n_01_model1_joint", { 0.3961f, -0.0363f, 2.7422f }, 0.0f },
    { "it_n_01_model2_joint", { -0.6787f, -1.2048f, 0.1429f }, 0.0f },
    { "it_n_01_model3_joint", { 2.1774f, -0.2606f, 0.3582f }, 0.0f },
    { "it_n_01_model4_joint", { -1.3047f, 0.4231f, -1.9023f }, 0.0f },
    { "it_n_01_model5_joint", { 0.9834f, 0.8135f, -2.0628f }, 0.0f },
    { "it_n_01_model6_joint", { -2.1133f, 1.0669f, 1.1196f }, 0.0f },
    { "it_n_01_model7_joint", { 1.5395f, 1.5687f, 1.4008f }, 0.0f },
    { "it_n_01_model8_joint", { 0.0417f, 2.2928f, 0.9503f }, 0.0f }
};
static ShellPileConfig sPile41 = { 69 /* it_n_01_koopa_shell.dat */, "it_n_01_center_joint", "it_n_01_model_joint", 8, 1, { 0 }, sPieces41, 1.0f };
/* ITEM_BLOCK_L */
static ShellPilePieceDef sPieces43[11] = {
    { "item2_block_hahen1_joint", { 1.02f, 0.55f, -1.5637f }, 0.0f },
    { "item2_block_hahen2_joint", { -1.775f, 0.55f, -0.5313f }, 0.0f },
    { "item2_block_hahen3_joint", { 0.3f, 1.7f, 1.785f }, 0.0f },
    { "item2_block_hahen4_joint", { 0.12f, 1.7f, -1.805f }, 0.0f },
    { "item2_block_hahen5_joint", { -0.12f, 0.8937f, -0.085f }, 0.0f },
    { "item2_block_hahen6_joint", { -1.6925f, 2.905f, -0.375f }, 0.0f },
    { "item2_block_hahen7joint", { 1.775f, 0.55f, 1.4162f }, 0.0f },
    { "item2_block_hahen8_joint", { -1.785f, 1.7f, 0.3163f }, 0.0f },
    { "item2_block_hahen9_joint", { 1.18f, 2.85f, -1.5437f }, 0.0f },
    { "item2_block_hahen10_joint", { -1.53f, 4.0f, -0.0139f }, 0.0f },
    { "item2_block_hahen11_joint", { -1.2763f, 0.55f, 1.78f }, 0.0f }
};
static ShellPileConfig sPile43 = { 71 /* it_l_03_l_block.dat */, "item2_l_center_joint", "item2_l_block_joint", 11, 0, { 0 }, sPieces43, 1.0f };
/* ITEM_BLOCK_M */
static ShellPilePieceDef sPieces44[11] = {
    { "item_block_hahen1_joint", { 1.02f, 0.55f, -1.5637f }, 0.0f },
    { "item_block_hahen2_joint", { -1.775f, 0.55f, -0.5313f }, 0.0f },
    { "item_block_hahen3_joint", { 0.3f, 1.7f, 1.785f }, 0.0f },
    { "item_block_hahen4_joint", { 0.12f, 1.7f, -1.805f }, 0.0f },
    { "item_block_hahen5_joint", { -0.12f, 0.8937f, -0.085f }, 0.0f },
    { "item_block_hahen6_joint", { -1.6925f, 2.905f, -0.375f }, 0.0f },
    { "item_block_hahen7_joint", { 1.775f, 0.55f, 1.4162f }, 0.0f },
    { "item_block_hahen8_joint", { -1.785f, 1.7f, 0.3163f }, 0.0f },
    { "item_block_hahen9_joint", { 1.18f, 2.85f, -1.5437f }, 0.0f },
    { "item_block_hahen10_joint", { -1.53f, 4.0f, -0.0139f }, 0.0f },
    { "item_block_hahen11_joint", { -1.2763f, 0.55f, 1.78f }, 0.0f }
};
static ShellPileConfig sPile44 = { 72 /* it_l_03_m_block.dat */, "item_m_center_joint", "item_m_block_joint", 11, 0, { 0 }, sPieces44, 1.0f };

/* Defined below. */
void Item_ShellPilePiece_Tick(ItemObject *self);

/* Item_ShellPile_Spawn (0x800DF974): breaks a shell-type item (by its kind)
 * into its configured pieces (Item_ShellPilePiece_Tick). Each piece starts at
 * its rest pose in the item's (or a named joint's) matrix and is flung away
 * from the item's center. Not used in game mode 2. */
void Item_ShellPile_Spawn(ItemObject *item, ItemWorkCommon *owner) {
    float root[4][4];
    float m[4][4];
    float scale[4][4];
    Vec center;
    ShellPileConfig *cfg;
    ItemObject *e;
    DrawEffect *fx;
    int i;

    if (item == 0) {
        return;
    }
    if (g_gameMode == GAMEMODE_VS) {
        return;
    }
    switch (item->kind) {
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_KUPPA_NO_KOURA:
    case ITEM_BLOCK_L:
    case ITEM_BLOCK_M:
    case ITEM_NAZO_NO_TAMAGO:
        break;
    default:
        return;
    }
    switch (item->kind) {
    case ITEM_TARU:
        cfg = &sPile37;
        break;
    case ITEM_GOROGOR_TAMAGO:
        cfg = &sPile38;
        break;
    case ITEM_NAZO_NO_TAMAGO:
        cfg = &sPile77;
        break;
    case ITEM_KUPPA_NO_KOURA:
        cfg = &sPile41;
        break;
    case ITEM_BLOCK_L:
        cfg = &sPile43;
        break;
    case ITEM_BLOCK_M:
        cfg = &sPile44;
        break;
    case ITEM_HEART:
        break;
    }
    if (cfg->fromJoint) {
        JointByName_GetMatrix4x4Transposed(root, &item->sprite, cfg->rootJoint);
    } else {
        Mtx_TransposeToMtx44(root, item->sprite.matrix);
    }
    Mtx44_GetTranslation_ColMajor(&center, root);
    for (i = 0; i < cfg->count; i++) {
        e = ItemObject_AllocFromPool(Item_ShellPilePiece_Tick);
        if (e != 0) {
            e->common.u00.kind = item->kind;
            e->variant = (unsigned char)i;
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotX(0.017453289f * cfg->pieces[i].rotX, m, m);
            Mtx44_Translate(m, m, cfg->pieces[i].offset);
            Matrix4_Multiply(m, m, root);
            Mtx44_GetTranslation_ColMajor(&e->position, m);
            Matrix4_Identity(scale);
            Mtx44_Scale_Uniform(cfg->scale, scale, scale);
            Matrix4_Multiply(m, scale, m);
            Mtx_TransposeFromMtx44(e->sprite.matrix, m);
            Vec3_Subtract_DestFirst(&e->velocity, &e->position, &center);
            e->scale = item->scale;
            e->common.target = owner->target;
        }
    }
    for (i = 0; i < 0; i++) {
        fx = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
        if (fx != 0) {
            Vec3_Copy(&fx->pos, &item->position);
            Vec3_Set(&fx->vel, 0.0f, 0.0f, Rand_RangeFloat(0.7f, 1.3f));
            Vec2_RotateX(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            Vec2_RotateY(&fx->vel, &fx->vel, 0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
            fx->work.flags[0] = 0;
            fx->work.flags[1] = 3;
            fx->work.flags[2] = 0;
            fx->work.driver = owner->target;
            Vec3_Set(&fx->work.offset, 1.0f, 1.0f, 1.0f);
            fx->work.flags[3] = 0;
        }
    }
}

/* Item_ShellPilePiece_Tick (0x800DF56C): one shell fragment from a shell pile.
 * The model (per item kind in the work area) shows only this piece's joint. The
 * piece is flung outward and tumbles while dropping, rides along with the
 * owning kart's motion, and fades out after 30 frames. */
void Item_ShellPilePiece_Tick(ItemObject *self) {
    ItemWorkCommon *w = &self->common;
    float m[4][4];
    Vec cur;
    Vec delta;
    Vec half;
    ShellPileConfig *cfg;
    int i;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (w->u00.kind) {
        case ITEM_TARU:
            cfg = &sPile37;
            break;
        case ITEM_GOROGOR_TAMAGO:
            cfg = &sPile38;
            break;
        case ITEM_NAZO_NO_TAMAGO:
            cfg = &sPile77;
            break;
        case ITEM_KUPPA_NO_KOURA:
            cfg = &sPile41;
            break;
        case ITEM_BLOCK_L:
            cfg = &sPile43;
            break;
        case ITEM_BLOCK_M:
            cfg = &sPile44;
            break;
        case ITEM_HEART:
            break;
        }
        self->sprite.Init(cfg->modelIndex);
        self->sprite.SetJointVisibilityByName(cfg->mainJoint, JOBJ_HIDDEN, 1);
        for (i = 0; i < cfg->count; i++) {
            self->sprite.SetJointVisibilityByName(cfg->pieces[i].joint, JOBJ_HIDDEN, 1);
        }
        self->sprite.SetJointVisibilityByName(cfg->pieces[self->variant].joint, JOBJ_HIDDEN, 0);
        self->sprite.SetMatrixSourceEnabled(1);
        Vec2_RotateY(&self->velocity, &self->velocity, 0.017453289f * Rand_RangeFloat(-15.0f, 15.0f));
        w->u14.spin = Vec3_Magnitude(&self->velocity);
        w->u18.angle = Vec3_ToYaw(&self->velocity);
        Vec3_Scale(0.2f * Rand_RangeFloat(0.7f, 1.3f), &self->velocity, &self->velocity);
        self->velocity.y = FAbs_FloatAsDouble(self->velocity.y);
        w->timers[0] = 30;
        if (w->target != 0) {
            Mtx44_GetTranslation_RowMajor(&w->anchor, w->target->GetKartRootMtx());
        }
        self->state++;
    case ITEM_STATE_ACTIVE:
        break;
    }

    Item_HideInFirstPerson(self, w->target);
    self->velocity.y -= 0.01f * w->u14.spin;
    if (w->timers[0] == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            ItemObject_FreeToPool(self);
            return;
        }
    }
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    Mtx44_Translate(m, m, self->velocity);
    if (w->target != 0) {
        Mtx44_GetTranslation_RowMajor(&cur, w->target->GetKartRootMtx());
        Vec3_Subtract_DestFirst(&delta, &cur, &w->anchor);
        Mtx44_Translate(m, m, delta);
        Vec3_Copy(&w->anchor, &cur);
    }
    Mtx44_GetTranslation_ColMajor(&self->position, m);
    Vec3_Scale(-1.0f, &half, &self->position);
    Mtx44_Translate(m, m, half);
    Matrix4_PreMultiplyRotY(-w->u18.angle, m, m);
    Matrix4_PreMultiplyRotX(0.005235987f * w->u14.spin, m, m);
    Matrix4_PreMultiplyRotY(w->u18.angle, m, m);
    Mtx44_Translate(m, m, self->position);
    Mtx_TransposeFromMtx44(self->sprite.matrix, m);
    ItemObject_TickTimers(w->timers);
}
