/*
 * In-race item banner @ 0x8024F618..0x802506F8, for the local player's
 * kart only: TornadoEffect_Tick passes itemBus->heldItemType through
 * KartItem_BroadcastParamToCarAndISE to Show, and the banner appears for a
 * time bomb (ITEM_JIGEN_BAKUDAN_SMALL / _BIG), ITEM_HANDLE_KIN or
 * ITEM_MEMAI_KIN. Not a result screen banner.
 *
 * clRubDisp (vtable __vt__9clRubDisp) owns a clRubMark (vtable __vt__9clRubMark,
 * four sprites) and a clRubBack (vtable __vt__9clRubBack, one sprite).
 */

#include "game/FlowCountdown.h"
#include "game/SpriteHandle.h"

extern "C" {
extern const int kItemBannerResIds[4][2];
extern const float kItemBannerOffsets[4][2];
const int kItemBannerResIds[4][2] = {
    { 5464, 3448 }, { 5465, 3449 }, { 5466, 3450 }, { 5467, 3451 },
};
const float kItemBannerOffsets[4][2] = {
    { 81.0f, 9.0f }, { 84.0f, 10.0f }, { 81.0f, 16.0f }, { 86.0f, 4.0f },
};
/* Not from ItemAlias.h, which takes unsigned char *: this caller's out value is an int. */
int ItemAlias_DestToSource(int item, int *out);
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
        : active(0), x(320.0f), y(118.0f), frame(0), loop(0), loops(6), scale(new clFloatCounter(0.0f)),
          fade(new clIntCounter) {
        scale->Set(0.0f, 1.4f, 0xD);
        fade->Set(0, 0xFF, 0xD);
        {
            ResCtrl rc;
            rc.resId = isEnglishVersion() == 0 ? 0x155C : 0xD7C;
            rc.SetColor(0xFFFFFF00);
            sprite = SpriteHandle_CreateDefault(&rc, 3);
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

#include "game/types/clRubDisp.h"

clRubMark::clRubMark()
    : active(0), x(320.0f), y(118.0f), item(0), kind(-1), frame(0), loop(0), scale(new clFloatCounter(0.0f)),
      fade0(new clIntCounter), fade1(new clIntCounter) {
    int i;
    scale->Set(3.5f, 1.0f, 0xD);
    fade0->Set(0, 0xFF, 0xD);
    fade1->Set(0, 0, 9);
    {
        ResCtrl rc;
        ResCtrl_Clear(&rc);
        rc.SetColor(0xFFFFFF00);
        rc.resId = isEnglishVersion() == 0 ? 0x1557 : 0xD77;
        sprites[0] = SpriteHandle_CreateDefault(&rc, 3);
        sprites[2] = SpriteHandle_CreateDefault(&rc, 3);
        rc.mode = 3;
        sprites[1] = SpriteHandle_CreateDefault(&rc, 3);
        sprites[3] = SpriteHandle_CreateDefault(&rc, 3);
        for (i = 0; i < 4; i++) {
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

void clRubMark::Show(int id) {
    int tmp;
    int src = ItemAlias_DestToSource((unsigned char)id, &tmp);
    if (src != 0x2E && src != 0x2F && src != 0x30 && src != 0x31) {
        for (int i = 0; i < 4; i++) {
            SpriteHandle_SetActiveFlag(sprites[i], 0);
            SpriteHandle_RecomputeCull(sprites[i]);
        }
        active = 0;
    } else if (!active) {
        int vis;
        active = 1;
        item = src;
        frame = 0;
        loop = 0;
        scale->Set(3.5f, 1.0f, 0xD);
        fade0->Set(0, 0xFF, 0xD);
        fade1->Set(0, 0, 9);
        kind = -1;
        switch (item) {
        case 0x2E:
            kind = 0;
            break;
        case 0x2F:
            kind = 1;
            break;
        case 0x30:
            kind = 3;
            break;
        case 0x31:
            kind = 2;
            break;
        case 0xB9:
            kind = 0;
            break;
        case 0xBA:
            kind = 1;
            break;
        case 0xBB:
            kind = 3;
            break;
        case 0xBC:
            kind = 2;
            break;
        }
        vis = 0;
        if (kind >= 0) {
            int english;
            vis = 1;
            english = isEnglishVersion() != 0;
            SpriteLayer_SetResource(sprites[2], kItemBannerResIds[kind][english]);
            SpriteLayer_SetResource(sprites[3], kItemBannerResIds[kind][english]);
        }
        SpriteHandle_SetActiveFlag(sprites[2], vis);
        SpriteHandle_SetActiveFlag(sprites[3], vis);
    }
}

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
        float py, px, t;
        t = scale->Value();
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
            float qy, qx;
            qx = t * kItemBannerOffsets[kind][0] + x;
            qy = t * kItemBannerOffsets[kind][1] + y;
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
        PreloadResource(0x1557);
    } else {
        PreloadResource(0xD77);
    }
}

clRubDisp::~clRubDisp() {
    if (isEnglishVersion() == 0) {
        ReleaseResource(0x1557);
    } else {
        ReleaseResource(0xD77);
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
