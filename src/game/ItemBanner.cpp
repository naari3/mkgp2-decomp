/*
 * Result item banner @ 0x8024F618..0x802506F8.
 *
 * clRubDisp (vtable __vt__9clRubDisp) owns a clRubMark (vtable __vt__9clRubMark,
 * four sprites) and a clRubBack (vtable __vt__9clRubBack, one sprite).
 */

#include "game/FlowCountdown.h"

extern "C" {
extern const float lbl_806DC088;
extern const float lbl_806DC08C;
extern const float lbl_806DC090;
extern const float lbl_806DC094;
extern const float lbl_806DC098;
extern const float lbl_806DC09C;
extern const float lbl_806DC0A0;
extern const float lbl_806DC0A4;
extern const int ItemBanner_rodata_803F0A70[4][2];
extern const float ItemBanner_rodata_803F0A90[4][2];
const int ItemBanner_rodata_803F0A70[4][2] = {
    { 5464, 3448 }, { 5465, 3449 }, { 5466, 3450 }, { 5467, 3451 },
};
const float ItemBanner_rodata_803F0A90[4][2] = {
    { 81.0f, 9.0f }, { 84.0f, 10.0f }, { 81.0f, 16.0f }, { 86.0f, 4.0f },
};
void *SpriteHandle_CreateDefault(ResCtrl *ctrl, int layer);
void SpriteHandle_Destroy(void *sprite);
void SpriteHandle_SetActiveFlag(void *sprite, int active);
void SpriteHandle_RecomputeCull(void *sprite);
void SpriteHandle_SetCornerAlpha(void *sprite, unsigned char alpha);
void SpriteLayer_SetResource(void *sprite, int id);
void SpriteHandle_SetPos(void *sprite, float x, float y);
void SpriteHandle_SetScale(void *sprite, float sx, float sy);
int ItemAlias_DestToSource(int item, int *out);
void ReleaseResource(int id);
}

struct clRubBack {
    virtual ~clRubBack();
    unsigned char active;
    float x;
    float y;
    void *sprite;
    int frame;
    int loop;
    int loops;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade;
    clRubBack()
        : active(0), x(lbl_806DC090), y(lbl_806DC094), frame(0), loop(0), loops(6),
          scale(new clFloatCounter(lbl_806DC088)), fade(new clIntCounter) {
        Tween_Set(scale.p, 0xD, lbl_806DC088, lbl_806DC08C);
        TweenI_Set(fade.p, 0, 0xFF, 0xD);
        {
            ResCtrl rc;
            rc.resId = isJapanese() == 0 ? 0x155C : 0xD7C;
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
    void *sprites[4];
    int item;
    int kind;
    int frame;
    int loop;
    VHolder<clFloatCounter> scale;
    VHolder<clIntCounter> fade0;
    VHolder<clIntCounter> fade1;
    clRubMark();
    void Update();
    void Show(int item);
};

struct clRubDisp {
    virtual ~clRubDisp();
    VHolder<clRubMark> icon;
    VHolder<clRubBack> flash;
    clRubDisp();
    void Update();
    void Show(int item);
};

clRubMark::clRubMark()
    : active(0), x(lbl_806DC090), y(lbl_806DC094), item(0), kind(-1), frame(0), loop(0),
      scale(new clFloatCounter(lbl_806DC088)), fade0(new clIntCounter), fade1(new clIntCounter) {
    int i;
    Tween_Set(scale.p, 0xD, lbl_806DC0A4, lbl_806DC098);
    TweenI_Set(fade0.p, 0, 0xFF, 0xD);
    TweenI_Set(fade1.p, 0, 0, 9);
    {
        ResCtrl rc;
        ResCtrl_Clear(&rc);
        rc.SetColor(0xFFFFFF00);
        rc.resId = isJapanese() == 0 ? 0x1557 : 0xD77;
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
        Tween_Set(scale.p, 0xD, lbl_806DC0A4, lbl_806DC098);
        TweenI_Set(fade0.p, 0, 0xFF, 0xD);
        TweenI_Set(fade1.p, 0, 0, 9);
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
            int jp;
            vis = 1;
            jp = isJapanese() != 0;
            SpriteLayer_SetResource(sprites[2], ItemBanner_rodata_803F0A70[kind][jp]);
            SpriteLayer_SetResource(sprites[3], ItemBanner_rodata_803F0A70[kind][jp]);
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
        t = Tween_GetValue(scale.p);
        px = lbl_806DC09C * t + x;
        py = lbl_806DC0A0 * t + y;
        unsigned char alpha[2] = {0, 0};
        alpha[0] = TweenI_GetValue(fade0.p);
        alpha[1] = TweenI_GetValue(fade1.p);
        for (i = 0; i <= 1; i++) {
            SpriteHandle_SetPos(sprites[i], px, py);
            SpriteHandle_SetScale(sprites[i], t, t);
            SpriteHandle_SetCornerAlpha(sprites[i], alpha[i]);
            SpriteHandle_SetActiveFlag(sprites[i], 1);
        }
        if (kind >= 0) {
            float qy, qx;
            qx = t * ItemBanner_rodata_803F0A90[kind][0] + x;
            qy = t * ItemBanner_rodata_803F0A90[kind][1] + y;
            for (i = 2; i <= 3; i++) {
                SpriteHandle_SetPos(sprites[i], qx, qy);
                SpriteHandle_SetScale(sprites[i], t, t);
                SpriteHandle_SetCornerAlpha(sprites[i], alpha[i - 2]);
            }
        }
    }
    scale.p->Step();
    fade0.p->Step();
    fade1.p->Step();
    if (loop == 0) {
        if (fade1.p->Done()) {
            if (frame == 9) {
                TweenI_Set(fade1.p, 0, 0xFF, 4);
            } else if (frame == 0xD) {
                TweenI_Set(fade1.p, 0xFF, 0, 4);
            }
        }
        frame++;
        if (frame >= 0x18) {
            frame = 0;
            loop++;
        }
    } else {
        if (fade1.p->Done()) {
            if (frame == 3) {
                TweenI_Set(fade1.p, 0, 0xFF, 5);
            } else if (frame == 8) {
                TweenI_Set(fade1.p, 0xFF, 0, 4);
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

clRubBack::~clRubBack() {
    SpriteHandle_Destroy(sprite);
}

void clRubBack::Update() {
    if (active) {
        float px = x;
        float py = y;
        float s = Tween_GetValue(scale.p);
        SpriteHandle_SetPos(sprite, px, py);
        SpriteHandle_SetScale(sprite, s, s);
        SpriteHandle_SetCornerAlpha(sprite, TweenI_GetValue(fade.p));
        scale.p->Step();
        fade.p->Step();
        if (loop == 0) {
            if (frame == 0xD) {
                Tween_Set(scale.p, 7, lbl_806DC08C, lbl_806DC098);
            } else if (frame == 0x14) {
                TweenI_Set(fade.p, 0xFF, 0, 4);
            }
            frame++;
            if (frame >= 0x18) {
                frame = 0;
                loop++;
            }
        } else {
            if (frame == 0) {
                Tween_Set(scale.p, 7, lbl_806DC098, lbl_806DC08C);
                TweenI_Set(fade.p, 0, 0xFF, 7);
            } else if (frame == 7) {
                Tween_Set(scale.p, 7, lbl_806DC08C, lbl_806DC098);
                TweenI_Set(fade.p, 0xFF, 0, 4);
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
    if (isJapanese() == 0) {
        PreloadResource(0x1557);
    } else {
        PreloadResource(0xD77);
    }
}

clRubDisp::~clRubDisp() {
    if (isJapanese() == 0) {
        ReleaseResource(0x1557);
    } else {
        ReleaseResource(0xD77);
    }
}

void clRubDisp::Show(int id) {
    clRubBack *f = flash.p;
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
            Tween_Set(f->scale.p, 0xD, lbl_806DC088, lbl_806DC08C);
            TweenI_Set(f->fade.p, 0, 0xFF, 0xD);
        }
        SpriteHandle_SetActiveFlag(f->sprite, f->active);
    }
    icon.p->Show(id);
}

void clRubDisp::Update() {
    flash.p->Update();
    icon.p->Update();
}
