/*
 * clCSPartsPedal, clCSPartsHandle and clCSPartsPageChange: the three
 * animated input pictures of the test-mode model page (clCSPartsTest in
 * clCSSceneTest.cpp). Each draws a frame picked from its timer and a scaled,
 * offset overlay (Animate), and advances the timer (Update).
 *
 * `-inline deferred`: definitions are in reverse address order. The class
 * tables come out Pedal, Inerface, Handle, PageChange, i.e. in reverse
 * order of the key functions (each class's destructor); Pedal's is defined
 * last, so its table is in front.
 *
 * Built with -sym on like the original. The classes live in
 * game/types/clCSPartsPedal.h with clCSPartsInerface keyless (all members in
 * the class body, as clCSSceneTest.cpp needs) and the Handle/PageChange
 * destructors inline; those are generated into the header's own .text
 * section, after this file's functions, while their exception-table entries
 * stay in generation order.
 */
#include "game/GameIds.h"
#include "game/misc3d/Draw2D.h"
#include "game/types/size_t.h"


#include "game/types/operator_new.h"

#include "game/types/clCSPartsPedal.h"

clCSPartsPageChange::clCSPartsPageChange() {
    flags = 2;
    timer = 0.0f;
}

void clCSPartsPageChange::Update() {
    if (flags & 2) {
        flags &= ~2;
        return;
    }
    timer += 1.0f;
    if (timer >= 60.0f) {
        timer = 0.0f;
    }
}

/* The red button being pressed and let go (frames 0..45 of the timer,
 * the lit frame fading in and out), and the PAGE caption beside it pulsing
 * in size and opacity. */
void clCSPartsPageChange::Draw() {
    float t;
    float u;
    float dx;
    float dy;
    float sx;
    float opacity;

    t = timer;
    if (t < 10.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0, alpha);
    } else if (t < 15.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 1, alpha);
    } else if (t < 25.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 2, alpha);
        u = (t - 15.0f) / 10.0f;
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 3, u * alpha);
    } else if (t < 35.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 2, alpha);
        u = (t - 25.0f) / 10.0f;
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 3, (1.0f - u) * alpha);
    } else if (t < 40.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0 + 1, alpha);
    } else if (t < 45.0f) {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0, alpha);
    } else {
        DrawPartSprite(this, RES_SEL_RED_BUTTON_0, alpha);
    }

    t = timer;
    if (t < 10.0f) {
        u = t / 10.0f;
        sx = 0.8f - 0.1f * u;
        opacity = 0.8f;
        dx = 71.0f - 7.0f * u;
        dy = -4.0f;
    } else if (t < 26.0f) {
        u = (t - 10.0f) / 16.0f;
        sx = 0.5f * u + 0.7f;
        opacity = 0.2f * u + 0.8f;
        dx = 32.0f * u + 64.0f;
        dy = -4.0f;
    } else if (t < 40.0f) {
        u = (t - 26.0f) / 14.0f;
        sx = 1.2f - 0.5f * u;
        opacity = 1.0f - 0.2f * u;
        dx = 96.0f - 32.0f * u;
        dy = -4.0f;
    } else if (t < 50.0f) {
        u = (t - 40.0f) / 10.0f;
        sx = 0.1f * u + 0.7f;
        dx = 7.0f * u + 64.0f;
        opacity = 0.8f;
        dy = -4.0f;
    } else {
        sx = 0.8f;
        dx = 71.0f;
        opacity = sx;
        dy = -4.0f;
    }
    Draw2D_SpriteScaledRGBA(obj, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, opacity * alpha,
                            RES_SEL_CAPTION_PAGE, 0);
}

clCSPartsHandle::clCSPartsHandle(int mode) {
    flags = ((mode << 2) & 4) | 2;
    timer = 0.0f;
}

void clCSPartsHandle::Update() {
    if (flags & 2) {
        flags &= ~2;
        return;
    }
    float t = (timer += 1.0f);
    if (t >= 120.0f) {
        timer = 0.0f;
    }
}

/* The wheel turned one way and back, then the other way and back, over 120
 * frames, and the SELECT caption pulsing every 60 frames on the side flag 4
 * picks. */
void clCSPartsHandle::Draw() {
    float t;
    float u;
    float dx;
    float dy;
    float sx;
    float opacity;

    t = timer;
    if (t < 24.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 2, alpha);
    } else if (t < 28.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 3, alpha);
    } else if (t < 32.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 4, alpha);
    } else if (t < 45.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 5, alpha);
    } else if (t < 50.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 4, alpha);
    } else if (t < 58.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 3, alpha);
    } else if (t < 84.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 2, alpha);
    } else if (t < 88.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 1, alpha);
    } else if (t < 92.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0, alpha);
    } else if (t < 105.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 6, alpha);
    } else if (t < 110.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0, alpha);
    } else if (t < 116.0f) {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 1, alpha);
    } else {
        DrawPartSprite(this, RES_SEL_WHEEL_0 + 2, alpha);
    }

    t = timer;
    if (t >= 60.0f) {
        t -= 60.0f;
    }
    if ((flags & 4) == 4) {
        if (t < 10.0f) {
            u = t / 10.0f;
            sx = 0.8f - 0.1f * u;
            opacity = 0.8f;
        } else if (t < 26.0f) {
            u = (t - 10.0f) / 16.0f;
            sx = 0.5f * u + 0.7f;
            opacity = 0.2f * u + 0.8f;
        } else if (t < 40.0f) {
            u = (t - 26.0f) / 14.0f;
            sx = 1.2f - 0.5f * u;
            opacity = 1.0f - 0.2f * u;
        } else if (t < 50.0f) {
            u = (t - 40.0f) / 10.0f;
            sx = 0.1f * u + 0.7f;
            opacity = 0.8f;
        } else {
            sx = 0.8f;
            opacity = sx;
        }
        dx = 1.0f;
        dy = 41.0f;
    } else {
        if (t < 10.0f) {
            u = t / 10.0f;
            sx = 0.8f - 0.1f * u;
            opacity = 0.8f;
            dx = 51.0f - 7.0f * u;
            dy = 0.0f;
        } else if (t < 26.0f) {
            u = (t - 10.0f) / 16.0f;
            sx = 0.5f * u + 0.7f;
            opacity = 0.2f * u + 0.8f;
            dx = 27.0f * u + 44.0f;
            dy = 0.0f;
        } else if (t < 40.0f) {
            u = (t - 26.0f) / 14.0f;
            sx = 1.2f - 0.5f * u;
            opacity = 1.0f - 0.2f * u;
            dx = 71.0f - 27.0f * u;
            dy = 0.0f;
        } else if (t < 50.0f) {
            u = (t - 40.0f) / 10.0f;
            sx = 0.1f * u + 0.7f;
            dx = 7.0f * u + 44.0f;
            opacity = 0.8f;
            dy = 0.0f;
        } else {
            sx = 0.8f;
            dx = 51.0f;
            opacity = sx;
            dy = 0.0f;
        }
    }
    Draw2D_SpriteScaledRGBA(obj, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, opacity * alpha,
                            RES_SEL_CAPTION_SELECT, 0);
}

clCSPartsPedal::clCSPartsPedal() {
    flags = 2;
    timer = 0.0f;
}

void clCSPartsPedal::Update() {
    if (flags & 2) {
        flags &= ~2;
        return;
    }
    float t = (timer += 1.0f);
    if (t >= 60.0f) {
        timer = 0.0f;
    }
}

/* The pedal pressed down and let go (frames 0..50), with the brake pedal's
 * lit picture fading in and out over it, and its caption pulsing. */
void clCSPartsPedal::Draw() {
    float s;
    float t;
    float sx;
    float opacity;
    float dx;
    float dy;
    float u;

    t = timer;
    if (t < 10.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0, alpha);
    } else if (t < 14.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0 + 1, alpha);
    } else if (t < 18.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0 + 2, alpha);
    } else if (t < 40.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0 + 3, alpha);
    } else if (t < 44.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0 + 2, alpha);
    } else if (t < 50.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_0 + 1, alpha);
    } else {
        DrawPartSprite(this, RES_SEL_PEDALS_0, alpha);
    }

    t = timer;
    if (t < 18.0f) {
        s = 0.0f;
    } else if (t < 30.0f) {
        s = (t - 18.0f) / 12.0f;
    } else if (t < 44.0f) {
        s = 1.0f - (t - 30.0f) / 14.0f;
    } else {
        s = 0.0f;
    }
    if (s > 0.0f) {
        DrawPartSprite(this, RES_SEL_PEDALS_BRAKE_LIT, s * alpha);
    }

    t = timer;
    if (t < 10.0f) {
        u = t / 10.0f;
        opacity = 0.8f;
        sx = opacity - 0.1f * u;
        dx = 7.0f * u + -54.0f;
        dy = -2.0f;
    } else if (t < 26.0f) {
        u = (t - 10.0f) / 16.0f;
        sx = 0.5f * u + 0.7f;
        opacity = 0.2f * u + 0.8f;
        dx = -47.0f - 27.0f * u;
        dy = -2.0f;
    } else if (t < 40.0f) {
        u = (t - 26.0f) / 14.0f;
        sx = 1.2f - 0.5f * u;
        opacity = 1.0f - 0.2f * u;
        dx = 27.0f * u + -74.0f;
        dy = -2.0f;
    } else if (t < 50.0f) {
        u = (t - 40.0f) / 10.0f;
        sx = 0.1f * u + 0.7f;
        opacity = 0.8f;
        dx = -47.0f - 7.0f * u;
        dy = -2.0f;
    } else {
        sx = 0.8f;
        opacity = sx;
        dx = -54.0f;
        dy = -2.0f;
    }
    Draw2D_SpriteScaledRGBA(obj, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, opacity * alpha,
                            RES_SEL_CAPTION_SELECT, 0);
}

clCSPartsPedal::~clCSPartsPedal() {}
