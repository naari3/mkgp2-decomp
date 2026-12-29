/*
 * In-race item banner @ 0x8024F618..0x802506F8, for the local player's
 * kart only: KartVisual::Tick passes itemBus->heldItemType through
 * KartDriver::BroadcastParamToCarAndISE to Show, and the banner appears for a
 * time bomb (ITEM_JIGEN_BAKUDAN_SMALL / _BIG), ITEM_HANDLE_KIN or
 * ITEM_MEMAI_KIN. Not a result screen banner.
 *
 * clRubDisp (vtable __vt__9clRubDisp) owns a clRubMark (vtable __vt__9clRubMark,
 * four sprites) and a clRubBack (vtable __vt__9clRubBack, one sprite).
 */

#include "game/types/Vec2.h"
#include "game/FlowCountdown.h"
#include "game/SpriteHandle.h"
#include "game/GameIds.h"
#include "game/types/clRubDisp.h"
#include "game/ItemAlias.h"

extern "C" {
/* The four items announced: the rows of the tables below. */
enum RubItemKind {
    RUBITEM_NONE = -1,
    RUBITEM_BOMB_SMALL = 0,
    RUBITEM_BOMB_BIG = 1,
    RUBITEM_MEMAI_KIN = 2,
    RUBITEM_HANDLE_KIN = 3
};

extern const int kItemBannerResIds[4][2];
extern const Vec2 kItemBannerOffsets[4];
const int kItemBannerResIds[4][2] = {
    { 5464, 3448 }, { 5465, 3449 }, { 5466, 3450 }, { 5467, 3451 },
};
const Vec2 kItemBannerOffsets[4] = {
    { 81.0f, 9.0f }, { 84.0f, 10.0f }, { 81.0f, 16.0f }, { 86.0f, 4.0f },
};
}

struct clRubBack {
    virtual ~clRubBack();
    unsigned char active;
    float x;
    float y;
    int sprite;
    int frame;
    int loop;
    int loops;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade;
    clRubBack()
        : active(0), x(320.0f), y(118.0f), frame(0), loop(0), loops(6), scale(new clFloatCounter),
          fade(new clIntCounter) {
        scale->Set(0.0f, 1.4f, 0xD);
        fade->Set(0, 0xFF, 0xD);
        {
            ResCtrl rc;
            rc.resId = isEnglishVersion() == 0 ? RES_POP_BURST : RES_POP_BURST_E;
            rc.SetColor(0xFFFFFF00);
            sprite = rc.CreateHandle(3);
        }
    }
    void Update();
};

struct clRubMark {
    virtual ~clRubMark();
    unsigned char active;
    float x;
    float y;
    int sprites[4];
    int item;
    int kind;
    int frame;
    int loop;
    std::auto_ptr<clFloatCounter> scale;
    std::auto_ptr<clIntCounter> fade0;
    std::auto_ptr<clIntCounter> fade1;
    clRubMark();
    void Update();
    void Show(int item);
};

clRubMark::clRubMark()
    : active(0), x(320.0f), y(118.0f), item(0), kind(RUBITEM_NONE), frame(0), loop(0), scale(new clFloatCounter),
      fade0(new clIntCounter), fade1(new clIntCounter) {
    scale->Set(3.5f, 1.0f, 0xD);
    fade0->Set(0, 0xFF, 0xD);
    fade1->Set(0, 0, 9);
    {
        ResCtrl rc;
        rc.Clear();
        rc.SetColor(0xFFFFFF00);
        rc.resId = isEnglishVersion() == 0 ? RES_POP_HIT_THE_RIVAL : RES_POP_HIT_THE_RIVAL_E;
        sprites[0] = rc.CreateHandle(3);
        sprites[2] = rc.CreateHandle(3);
        rc.mode = RESCTRL_TEV_TINT;
        sprites[1] = rc.CreateHandle(3);
        sprites[3] = rc.CreateHandle(3);
        for (int i = 0; i < 4; i++) {
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
    }
}

clRubMark::~clRubMark() {
    for (int i = 0; i < 4; i++) {
        SpriteHandle_Destroy(sprites[i]);
    }
}

/* Shown while the player carries an item that is passed on by bumping
 * another kart (the dimension bombs, the handle and dizzy germs): the item
 * banner zooms in from 3.5x. Any other item hides it. */
void clRubMark::Show(int id) {
    signed char found;
    int src = ItemAlias_DestToSource((unsigned char)id, &found);
    if (src != ITEM_JIGEN_BAKUDAN_SMALL && src != ITEM_JIGEN_BAKUDAN_BIG && src != ITEM_HANDLE_KIN && src != ITEM_MEMAI_KIN) {
        for (int i = 0; i < 4; i++) {
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
        active = 0;
    } else if (!active) {
        unsigned char vis;
        active = 1;
        item = src;
        frame = 0;
        loop = 0;
        scale->Set(3.5f, 1.0f, 0xD);
        fade0->Set(0, 0xFF, 0xD);
        fade1->Set(0, 0, 9);
        kind = RUBITEM_NONE;
        switch (item) {
        case ITEM_JIGEN_BAKUDAN_SMALL:
            kind = RUBITEM_BOMB_SMALL;
            break;
        case ITEM_JIGEN_BAKUDAN_BIG:
            kind = RUBITEM_BOMB_BIG;
            break;
        case ITEM_HANDLE_KIN:
            kind = RUBITEM_HANDLE_KIN;
            break;
        case ITEM_MEMAI_KIN:
            kind = RUBITEM_MEMAI_KIN;
            break;
        /* never reached: only the four items above get past the check */
        case 0xB9:
            kind = RUBITEM_BOMB_SMALL;
            break;
        case 0xBA:
            kind = RUBITEM_BOMB_BIG;
            break;
        case 0xBB:
            kind = RUBITEM_HANDLE_KIN;
            break;
        case 0xBC:
            kind = RUBITEM_MEMAI_KIN;
            break;
        }
        vis = 0;
        if (kind >= 0) {
            vis = 1;
            int english = isEnglishVersion() != 0;
            SpriteLayer_SetResource(sprites[2], kItemBannerResIds[kind][english]);
            SpriteLayer_SetResource(sprites[3], kItemBannerResIds[kind][english]);
        }
        SpriteHandle_SetActiveFlag(sprites[2], vis);
        SpriteHandle_SetActiveFlag(sprites[3], vis);
    }
}

/* Blinks the banner's highlight, a longer first cycle then 6 short ones, and
 * then hides it. */
void clRubMark::Update() {
    int i;
    if (!active) {
        for (i = 0; i < 4; i++) {
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
        return;
    }
    {
        float py, px;
        float t = scale->Value();
        px = -18.0f * t + x;
        py = -2.0f * t + y;
        unsigned char alpha[2] = {0, 0};
        alpha[0] = fade0->Value();
        alpha[1] = fade1->Value();
        for (i = 0; i <= 1; i++) {
            SpriteHandle_SetPos(sprites[i], px, py);
            SpriteHandle_SetScale(sprites[i], t, t);
            SpriteHandle_SetCornerAlpha(sprites[i], alpha[i]);
            SpriteHandle_SetActiveFlag(sprites[i], 1);
        }
        if (kind >= 0) {
            float qy;
            float qx = t * kItemBannerOffsets[kind].x + x;
            qy = t * kItemBannerOffsets[kind].y + y;
            for (i = 2; i <= 3; i++) {
                SpriteHandle_SetPos(sprites[i], qx, qy);
                SpriteHandle_SetScale(sprites[i], t, t);
                SpriteHandle_SetCornerAlpha(sprites[i], alpha[i - 2]);
            }
        }
    }
    scale->Step();
    fade0->Step();
    fade1->Step();
    if (loop == 0) {
        if (fade1->Done()) {
            if (frame == 9) {
                fade1->Set(0, 0xFF, 4);
            } else if (frame == 0xD) {
                fade1->Set(0xFF, 0, 4);
            }
        }
        frame++;
        if (frame >= 0x18) {
            frame = 0;
            loop++;
        }
    } else {
        if (fade1->Done()) {
            if (frame == 3) {
                fade1->Set(0, 0xFF, 5);
            } else if (frame == 8) {
                fade1->Set(0xFF, 0, 4);
            }
        }
        frame++;
        if (frame >= 0x14) {
            frame = 0;
            loop++;
        }
    }
    if (loop > 6) {
        active = 0;
    }
    for (int i = 0; i < 4; i++) {
        SpriteHandle_RecomputeCull(sprites[i]);
    }
}

clRubBack::~clRubBack() { SpriteHandle_Destroy(sprite); }

/* The flash behind the mark: pulses with it for loops cycles, then hides. */
void clRubBack::Update() {
    if (active) {
        float px = x;
        float py = y;
        float s = scale->Value();
        SpriteHandle_SetPos(sprite, px, py);
        SpriteHandle_SetScale(sprite, s, s);
        SpriteHandle_SetCornerAlpha(sprite, fade->Value());
        scale->Step();
        fade->Step();
        if (loop == 0) {
            if (frame == 0xD) {
                scale->Set(1.4f, 1.0f, 7);
            } else if (frame == 0x14) {
                fade->Set(0xFF, 0, 4);
            }
            frame++;
            if (frame >= 0x18) {
                frame = 0;
                loop++;
            }
        } else {
            if (frame == 0) {
                scale->Set(1.0f, 1.4f, 7);
                fade->Set(0, 0xFF, 7);
            } else if (frame == 7) {
                scale->Set(1.4f, 1.0f, 7);
                fade->Set(0xFF, 0, 4);
            }
            frame++;
            if (frame >= 0x14) {
                frame = 0;
                loop++;
            }
        }
        if (loop > loops) {
            active = 0;
            SpriteHandle_SetActiveFlag(sprite, 0);
            SpriteHandle_RecomputeCull(sprite);
        }
        SpriteHandle_RecomputeCull(sprite);
    }
}

clRubDisp::clRubDisp() : icon(new clRubMark), flash(new clRubBack) {
    if (isEnglishVersion() == 0) {
        PreloadResource(RES_POP_HIT_THE_RIVAL);
    } else {
        PreloadResource(RES_POP_HIT_THE_RIVAL_E);
    }
}

clRubDisp::~clRubDisp() {
    if (isEnglishVersion() == 0) {
        ReleaseResource(RES_POP_HIT_THE_RIVAL);
    } else {
        ReleaseResource(RES_POP_HIT_THE_RIVAL_E);
    }
}

void clRubDisp::Show(int id) {
    clRubBack *f = flash.get();
    if (id == -1) {
        f->active = 0;
        SpriteHandle_SetActiveFlag(f->sprite, 0);
        SpriteHandle_RecomputeCull(f->sprite);
    } else {
        if (!f->active) {
            f->active = 1;
            f->frame = 0;
            f->loop = 0;
            f->loops = 6;
            f->scale->Set(0.0f, 1.4f, 0xD);
            f->fade->Set(0, 0xFF, 0xD);
        }
        SpriteHandle_SetActiveFlag(f->sprite, f->active);
    }
    icon->Show(id);
}

void clRubDisp::Update() {
    flash->Update();
    icon->Update();
}
