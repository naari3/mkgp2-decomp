/*
 * 0x8020AF08..0x8020B4F8: item showcase (spinning item model / shell
 * effect with a sparkle animation set) shown on the item get screen.
 */

#include "game/DegToRad.h"
#include "game/ItemShowcase.h"
#include "game/misc3d/Draw2D.h"
#include "game/GameIds.h"
#include "game/types/size_t.h"
#include "game/CreditHud.h"
#include "game/types/operator_new.h"
#include "game/types/clCSModel.h"
#include "game/types/ItemHolders.h"
#include "game/types/clCSAnim.h"
#include "game/types/stCSItemData.h"
#include "game/types/ItemShowcase.h"
#include "game/SpriteHandle.h"
#include "game/PreviewModel.h"
#include "game/ItemTables.h"
#include "game/clGame.h"
#include "game/csAnim.h"
#include "game/CourseTables.h"

struct ShowAnimCommand {
    int op, frames;
    float x, y, sx, sy, angle, r, g, b, alpha;
};

/* Separate programs share the compiler-generated section base. */
static const ShowAnimCommand sparkleA[9] = {
    {1, 45, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 241.0f, 156.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 241.0f, 156.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 241.0f, 156.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 10, 241.0f, 156.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 368.0f, 166.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {5, 0, 368.0f, 166.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
};

static const ShowAnimCommand sparkleB[19] = {
    {1, 55, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 438.0f, 60.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 438.0f, 60.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 438.0f, 60.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 30, 438.0f, 60.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {0, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 350.0f, 100.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 30, 350.0f, 100.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 20, 350.0f, 100.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 360.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 360.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 13, 360.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 278.0f, 60.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 278.0f, 60.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 3, 278.0f, 60.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 368.0f, 166.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 368.0f, 166.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 4, 368.0f, 166.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {3, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

static const ShowAnimCommand sparkleC[11] = {
    {1, 65, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 241.0f, 130.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 241.0f, 130.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 241.0f, 130.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 20, 241.0f, 130.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {0, 0, 0.0f, 0.0f, 0.0f, 0.0f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {1, 15, 241.0f, 130.0f, 1.5f, 1.5f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 270.0f, 176.0f, 0.3f, 0.3f, MTXDegToRad(-90.0f), 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 30, 270.0f, 176.0f, 1.0f, 1.0f, MTXDegToRad(-30.0f), 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 20, 270.0f, 176.0f, 2.0f, 2.0f, MTXDegToRad(90.0f), 1.0f, 1.0f, 1.0f, 0.0f},
    {3, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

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
    int id = itemId;
    if (id == ITEM_BANANA_TRAIN) {
        triple = new TripleHolder(7, 320.0f, 150.0f, 0.028f);
        triple->SetAlpha(alpha);
    } else if (id == ITEM_PUMP) {
        pair = new PairHolder(7, 320.0f, 150.0f, 0.028f);
        pair->SetAlpha(alpha);
    } else {
        stCSItemData *xf = Item_GetDisplayXform(id);
        model = new clCSModel(ItemRes_GetModelPathByKey(itemId), 1);
        model->SetScreenScale(0.0f, 1.0f);
        model->SetScreenPos(320.0f, 150.0f);
        model->SetPos(0.028f * xf->pos.x, 0.028f * xf->pos.y, 0.028f * xf->pos.z);
        model->SetRotation(MTXDegToRad(xf->rot.x), MTXDegToRad(xf->rot.y), MTXDegToRad(xf->rot.z));
        float s = 0.028f * xf->scale;
        model->SetScale(s, s, s);
        if (itemId == ITEM_TRIPLE_TERESA) {
            model->SetColor(1.3f, 1.3f, 1.3f, alpha);
        } else {
            model->SetAlpha(alpha);
        }
    }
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
        glow -= 0.05f;
        if (glow < 0.0f) {
            glow = 0.0f;
        }
        alpha -= 0.05f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    } else {
        glow += 0.05f;
        if (1.0f < glow) {
            glow = 1.0f;
        }
        alpha += 0.05f;
        if (1.0f < alpha) {
            alpha = 1.0f;
        }
    }
    if (loaded) {
        Draw2D_SpriteScaledAlpha(0, 320.0f, 166.0f, 0.9f, 0.9f, glow, RES_CP_DEMO_PRIZE, 0);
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
