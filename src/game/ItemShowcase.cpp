/*
 * Item showcase (spinning item model / shell effect with a sparkle animation
 * set) shown on the item get screen.
 */

#include "game/DegToRad.h"
#include "game/misc3d/Draw2D.h"
#include "game/GameIds.h"
#include "game/CreditHud.h"
#include "game/types/operator_new.h"
#include "game/types/clCSModel.h"
#include "game/types/ItemHolders.h"
#include "game/types/clCSAnim.h"
#include "game/types/CSAnimKey.h"
#include "game/types/stCSItemData.h"
#include "game/types/ItemShowcase.h"
#include "game/SpriteHandle.h"
#include "game/PreviewModel.h"
#include "game/clGame.h"
#include "game/CourseTables.h"
#include "game/ItemPoseInline.h"
#include "game/FloatStep.h"

/* Separate programs share the compiler-generated section base. */
static const CSAnimKey sparkleA[9] = {
    { CSANIM_WAIT, 45, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 241.0f, 156.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 241.0f, 156.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 241.0f, 156.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 10, 241.0f, 156.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 368.0f, 166.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_END, 0, 368.0f, 166.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
};

static const CSAnimKey sparkleB[19] = {
    { CSANIM_WAIT, 55, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 438.0f, 60.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 438.0f, 60.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 438.0f, 60.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 30, 438.0f, 60.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_LABEL, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 350.0f, 100.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 30, 350.0f, 100.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 350.0f, 100.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 360.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 360.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 13, 360.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 278.0f, 60.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 278.0f, 60.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 3, 278.0f, 60.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 10, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 4, 368.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_GOTO, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};

static const CSAnimKey sparkleC[11] = {
    { CSANIM_WAIT, 65, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 241.0f, 130.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 5, 241.0f, 130.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_TWEEN, 15, 241.0f, 130.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f },
    { CSANIM_WAIT, 20, 241.0f, 130.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_LABEL, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_WAIT, 15, 241.0f, 130.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_TWEEN, 10, 270.0f, 176.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f },
    { CSANIM_TWEEN, 30, 270.0f, 176.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f },
    { CSANIM_WAIT, 20, 270.0f, 176.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f },
    { CSANIM_GOTO, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f },
};

/* The item's model; the banana train and the pump are several. */
inline void ItemShowcase::CreateModel() {
    if (itemId == ITEM_BANANA_TRAIN) {
        triple = new TripleHolder(7, 320.0f, 150.0f, 0.028f);
        triple->SetAlpha(alpha);
    } else if (itemId == ITEM_PUMP) {
        pair = new PairHolder(7, 320.0f, 150.0f, 0.028f);
        pair->SetAlpha(alpha);
    } else {
        stCSItemData *xform = Item_GetDisplayXform(itemId);
        Item_ShowModel(model, itemId, xform, 320.0f, 150.0f, 0.028f);
        if (itemId == ITEM_TRIPLE_TERESA) {
            model->SetColor(1.3f, 1.3f, 1.3f, alpha);
        } else {
            model->SetAlpha(alpha);
        }
    }
}

/* Shows the item won this race (g_raceRewardItem) as a turning 3D model
 * with sparkles for t frames; nothing if no item was won. Banana train and
 * pump have their own multi-model holders. */
ItemShowcase::ItemShowcase(int t) {
    timer = 0;
    itemId = 0;
    model = 0;
    loaded = false;
    glow = 0.0f;
    alpha = 0.0f;
    triple = 0;
    pair = 0;
    anim = 0;
    itemId = g_raceRewardItem;
    if (itemId <= 0) {
        return;
    }
    timer = t;
    glow = 0.0f;
    PreviewModel_InitLists();
    CreateModel();
    PreloadResource(RES_CP_DEMO_PRIZE);
    loaded = true;
    PreloadResource(RES_RESULT_SPARKLE);
    anim = new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sparkleA, 0);
    anim->Append(new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sparkleB, 0));
    anim->Append(new clCSAnim(RES_RESULT_SPARKLE, 0, 1, sparkleC, 0));
    anim->PlayTrack(-1);
}

/* Fades in, then out over the last 20 frames. Returns true once the time is
 * up (or there was nothing to show). SetAlpha keeps the triple Boo's
 * brighter colour from the constructor. */
bool ItemShowcase::Update() {
    if (timer == 0) {
        return true;
    }
    timer--;
    if (timer < 20.0f) {
        anim->ResetTrack(-1);
        Float_StepDown(&glow, 0.05f, 0.0f);
        Float_StepDown(&alpha, 0.05f, 0.0f);
    } else {
        Float_StepUp(&glow, 0.05f, 1.0f);
        Float_StepUp(&alpha, 0.05f, 1.0f);
    }
    if (loaded) {
        Draw2D_SpriteScaledAlpha(0, 320.0f, 166.0f, 0.9f, 0.9f, glow, RES_CP_DEMO_PRIZE);
    }
    if (model != 0) {
        model->SetAlpha(alpha);
        PreviewModel_Queue(model, 7);
    }
    if (triple != 0) {
        triple->SetAlpha(alpha);
        triple->Update();
    }
    if (pair != 0) {
        pair->SetAlpha(alpha);
        pair->Update();
    }
    if (anim != 0) {
        anim->update(0.0f, 0.0f, alpha);
    }
    return false;
}

/* While shown: the sprites, then whichever model set is loaded (one, three
 * or two models) in layer 7, then the animation track, and the sprites once
 * more. */
void ItemShowcase::Draw() {
    if (timer != 0) {
        if (loaded) {
            SpriteHandle_DrawAllLayersThunk2();
        }
        if (model != 0) {
            PreviewModel_RenderLayer(7);
        }
        if (triple != 0) {
            triple->Queue();
            PreviewModel_RenderLayer(7);
        }
        if (pair != 0) {
            pair->Queue();
            PreviewModel_RenderLayer(7);
        }
        PreviewModel_RenderAll();
        if (anim != 0) {
            anim->DrawTrack(4, -1);
        }
        SpriteHandle_DrawAllLayersThunk2();
    }
}

ItemShowcase::~ItemShowcase() {
    if (model != 0) {
        delete model;
    }
    if (triple != 0) {
        delete triple;
    }
    if (pair != 0) {
        delete pair;
    }
    PreviewModel_FreeLists();
    if (loaded) {
        ReleaseResource(RES_CP_DEMO_PRIZE);
    }
    ReleaseResource(RES_RESULT_SPARKLE);
    if (anim != 0) {
        delete anim;
    }
}
