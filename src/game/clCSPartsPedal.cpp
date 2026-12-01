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
 * FAKEMATCH: in the original the base's members and the two derived
 * destructors at the end of the code look like inline functions generated
 * last (their exception-table entries are in generation order, see
 * tools/extab_order.json), and clCSSceneTest.cpp needs clCSPartsInerface
 * to be keyless (all members in the class body). Written that way here the
 * compiler puts Start/M2/Draw in front of the code, so this file defines
 * them out of line at the top instead.
 */
#include "game/types/size_t.h"

extern "C" {
#ifdef __MWERKS__
extern void fn_80169468(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_80169468(void *, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a) { fn_80169468(obj, id, x, y, sx, sy, sz, a, flag); }
#define fn_80169468 fn_80169468_Reordered
#endif
#ifdef __MWERKS__
extern void fn_8016918C(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_8016918C(void *, int, float, float, float, float, float, float, float, float, int);
static inline void fn_8016918C_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a) { fn_8016918C(obj, id, x, y, sx, sy, r, g, b, a, flag); }
#define fn_8016918C fn_8016918C_Reordered
#endif
}

void *operator new(size_t size);
void operator delete(void *p);

class clCSPartsInerface {
public:
    void *obj;
    unsigned char finished;
    float x, y;
    float alpha;
    clCSPartsInerface() {
        obj = 0;
        finished = 0;
        x = 0.0f;
        y = 0.0f;
        alpha = 1.0f;
    }
    virtual ~clCSPartsInerface();
    virtual void Start();
    virtual void M2();
    virtual void Update();
    virtual void Animate();
    virtual void Draw();
protected:
    void DrawSprite(int id, float a) {
        fn_80169468(obj, id, 0, x, y, 1.0f, 1.0f, 1.0f, a);
    }
};

class clCSPartsPedal : public clCSPartsInerface {
public:
    clCSPartsPedal();
    virtual ~clCSPartsPedal();
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x44 - 0x20];
};

class clCSPartsHandle : public clCSPartsInerface {
public:
    clCSPartsHandle(int mode);
    virtual ~clCSPartsHandle();
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x84 - 0x20];
};

class clCSPartsPageChange : public clCSPartsInerface {
public:
    clCSPartsPageChange();
    virtual ~clCSPartsPageChange();
    virtual void Update();
    virtual void Animate();
private:
    unsigned int flags;
    float timer;
    char pad20[0x48 - 0x20];
};

clCSPartsPageChange::~clCSPartsPageChange() {}

clCSPartsHandle::~clCSPartsHandle() {}

void clCSPartsInerface::Animate() {}

void clCSPartsInerface::Update() {}

#pragma auto_inline on
clCSPartsInerface::~clCSPartsInerface() {}
#pragma auto_inline reset

void clCSPartsInerface::Draw() {}

void clCSPartsInerface::M2() {}

void clCSPartsInerface::Start() {}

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
    fn_8016918C(obj, 0x8A8, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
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
    fn_8016918C(obj, 0x8A2, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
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
    fn_8016918C(obj, 0x8A2, 0, x + dx, y + dy, sx, sx, 1.0f, 1.0f, 1.0f, a * alpha);
}

clCSPartsPedal::~clCSPartsPedal() {}
