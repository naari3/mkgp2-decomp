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
#include "game/types/size_t.h"

extern "C" {
#ifdef __MWERKS__
extern void Draw2D_SpriteRGBA(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteRGBA(void *, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a) { Draw2D_SpriteRGBA(obj, id, x, y, sx, sy, sz, a, flag); }
#define Draw2D_SpriteRGBA fn_80169468_Reordered
#endif
#ifdef __MWERKS__
extern void Draw2D_SpriteScaledRGBA(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void Draw2D_SpriteScaledRGBA(void *, int, float, float, float, float, float, float, float, float, int);
static inline void fn_8016918C_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a) { Draw2D_SpriteScaledRGBA(obj, id, x, y, sx, sy, r, g, b, a, flag); }
#define Draw2D_SpriteScaledRGBA fn_8016918C_Reordered
#endif
}

void *operator new(size_t size);
void operator delete(void *p);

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

void clCSPartsPageChange::Animate() {
    float t;
    float u;
    float dx;
    float dy;
    float sx;
    float a;

    t = timer;
    if (t < 10.0f) {
        DrawSprite( 0x896, alpha);
    } else if (t < 15.0f) {
        DrawSprite( 0x897, alpha);
    } else if (t < 25.0f) {
        DrawSprite( 0x898, alpha);
        u = (t - 15.0f) / 10.0f;
        DrawSprite( 0x899, u * alpha);
    } else if (t < 35.0f) {
        DrawSprite( 0x898, alpha);
        u = (t - 25.0f) / 10.0f;
        DrawSprite( 0x899, (1.0f - u) * alpha);
    } else if (t < 40.0f) {
        DrawSprite( 0x897, alpha);
    } else if (t < 45.0f) {
        DrawSprite( 0x896, alpha);
    } else {
        DrawSprite( 0x896, alpha);
    }

    t = timer;
    if (t < 10.0f) {
        u = t / 10.0f;
        sx = 0.8f - 0.1f * u;
        a = 0.8f;
        dx = 71.0f - 7.0f * u;
        dy = -4.0f;
    } else if (t < 26.0f) {
        u = (t - 10.0f) / 16.0f;
        sx = 0.5f * u + 0.7f;
        a = 0.2f * u + 0.8f;
        dx = 32.0f * u + 64.0f;
        dy = -4.0f;
    } else if (t < 40.0f) {
        u = (t - 26.0f) / 14.0f;
        sx = 1.2f - 0.5f * u;
        a = 1.0f - 0.2f * u;
        dx = 96.0f - 32.0f * u;
        dy = -4.0f;
    } else if (t < 50.0f) {
        u = (t - 40.0f) / 10.0f;
        sx = 0.1f * u + 0.7f;
        dx = 7.0f * u + 64.0f;
        a = 0.8f;
        dy = -4.0f;
    } else {
        sx = 0.8f;
        dx = 71.0f;
        a = sx;
        dy = -4.0f;
    }
    Draw2D_SpriteScaledRGBA(obj, 0x8A8, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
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

void clCSPartsHandle::Animate() {
    float t;
    float u;
    float dx;
    float dy;
    float sx;
    float a;

    t = timer;
    if (t < 24.0f) {
        DrawSprite( 0x89D, alpha);
    } else if (t < 28.0f) {
        DrawSprite( 0x89E, alpha);
    } else if (t < 32.0f) {
        DrawSprite( 0x89F, alpha);
    } else if (t < 45.0f) {
        DrawSprite( 0x8A0, alpha);
    } else if (t < 50.0f) {
        DrawSprite( 0x89F, alpha);
    } else if (t < 58.0f) {
        DrawSprite( 0x89E, alpha);
    } else if (t < 84.0f) {
        DrawSprite( 0x89D, alpha);
    } else if (t < 88.0f) {
        DrawSprite( 0x89C, alpha);
    } else if (t < 92.0f) {
        DrawSprite( 0x89B, alpha);
    } else if (t < 105.0f) {
        DrawSprite( 0x8A1, alpha);
    } else if (t < 110.0f) {
        DrawSprite( 0x89B, alpha);
    } else if (t < 116.0f) {
        DrawSprite( 0x89C, alpha);
    } else {
        DrawSprite( 0x89D, alpha);
    }

    t = timer;
    if (t >= 60.0f) {
        t -= 60.0f;
    }
    if ((flags & 4) == 4) {
        if (t < 10.0f) {
            u = t / 10.0f;
            sx = 0.8f - 0.1f * u;
            a = 0.8f;
        } else if (t < 26.0f) {
            u = (t - 10.0f) / 16.0f;
            sx = 0.5f * u + 0.7f;
            a = 0.2f * u + 0.8f;
        } else if (t < 40.0f) {
            u = (t - 26.0f) / 14.0f;
            sx = 1.2f - 0.5f * u;
            a = 1.0f - 0.2f * u;
        } else if (t < 50.0f) {
            u = (t - 40.0f) / 10.0f;
            sx = 0.1f * u + 0.7f;
            a = 0.8f;
        } else {
            sx = 0.8f;
            a = sx;
        }
        dx = 1.0f;
        dy = 41.0f;
    } else {
        if (t < 10.0f) {
            u = t / 10.0f;
            sx = 0.8f - 0.1f * u;
            a = 0.8f;
            dx = 51.0f - 7.0f * u;
            dy = 0.0f;
        } else if (t < 26.0f) {
            u = (t - 10.0f) / 16.0f;
            sx = 0.5f * u + 0.7f;
            a = 0.2f * u + 0.8f;
            dx = 27.0f * u + 44.0f;
            dy = 0.0f;
        } else if (t < 40.0f) {
            u = (t - 26.0f) / 14.0f;
            sx = 1.2f - 0.5f * u;
            a = 1.0f - 0.2f * u;
            dx = 71.0f - 27.0f * u;
            dy = 0.0f;
        } else if (t < 50.0f) {
            u = (t - 40.0f) / 10.0f;
            sx = 0.1f * u + 0.7f;
            dx = 7.0f * u + 44.0f;
            a = 0.8f;
            dy = 0.0f;
        } else {
            sx = 0.8f;
            dx = 51.0f;
            a = sx;
            dy = 0.0f;
        }
    }
    Draw2D_SpriteScaledRGBA(obj, 0x8A2, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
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

void clCSPartsPedal::Animate() {
    float s;
    float t;
    float sx;
    float a;
    float dx;
    float dy;
    float u;

    t = timer;
    if (t < 10.0f) {
        DrawSprite( 0x883, alpha);
    } else if (t < 14.0f) {
        DrawSprite( 0x884, alpha);
    } else if (t < 18.0f) {
        DrawSprite( 0x885, alpha);
    } else if (t < 40.0f) {
        DrawSprite( 0x886, alpha);
    } else if (t < 44.0f) {
        DrawSprite( 0x885, alpha);
    } else if (t < 50.0f) {
        DrawSprite( 0x884, alpha);
    } else {
        DrawSprite( 0x883, alpha);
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
        DrawSprite( 0x88A, s * alpha);
    }

    t = timer;
    if (t < 10.0f) {
        u = t / 10.0f;
        a = 0.8f;
        sx = a - 0.1f * u;
        dx = 7.0f * u + -54.0f;
        dy = -2.0f;
    } else if (t < 26.0f) {
        u = (t - 10.0f) / 16.0f;
        sx = 0.5f * u + 0.7f;
        a = 0.2f * u + 0.8f;
        dx = -47.0f - 27.0f * u;
        dy = -2.0f;
    } else if (t < 40.0f) {
        u = (t - 26.0f) / 14.0f;
        sx = 1.2f - 0.5f * u;
        a = 1.0f - 0.2f * u;
        dx = 27.0f * u + -74.0f;
        dy = -2.0f;
    } else if (t < 50.0f) {
        u = (t - 40.0f) / 10.0f;
        sx = 0.1f * u + 0.7f;
        a = 0.8f;
        dx = -47.0f - 7.0f * u;
        dy = -2.0f;
    } else {
        sx = 0.8f;
        a = sx;
        dx = -54.0f;
        dy = -2.0f;
    }
    Draw2D_SpriteScaledRGBA(obj, 0x8A2, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
}

clCSPartsPedal::~clCSPartsPedal() {}
