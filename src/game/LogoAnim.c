#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * A small sprite animation object (resource 0x139F): two layers of the
 * same sprite are scaled and faded in, held, and scaled back out from a
 * frame timer: clCSPartsGoal : clCTaskInterface : clYTaskInterface. The unit
 * emits all three vtables, records and names, and the two inline base
 * destructors at its end.
 *
 * The update keeps its seven scale/alpha temps at function scope, declared
 * in the order below: MWCC numbers locals in reverse declaration order and
 * hands out f28..f31 from that (regalloc_patterns 51). The release helper
 * is C++ `delete` through the virtual destructor.
 */
C_REGION_END
#pragma cplusplus on

extern "C" {
extern char LogoAnim_data_8048ECE0[];
#ifdef __MWERKS__
extern void fn_8016918C(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_8016918C(void *, int, float, float, float, float, float, float, float, float, int);
static inline void fn_8016918C_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float r, float g, float b, float a) { fn_8016918C(obj, id, x, y, sx, sy, r, g, b, a, flag); }
#define fn_8016918C fn_8016918C_Reordered
#endif
#ifdef __MWERKS__
extern void fn_80169468(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_80169468(void *, int, float, float, float, float, float, float, int);
static inline void fn_80169468_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy, float sz, float a) { fn_80169468(obj, id, x, y, sx, sy, sz, a, flag); }
#define fn_80169468 fn_80169468_Reordered
#endif
#ifdef __MWERKS__
extern void fn_801697C0(void *obj, int id, int flag, float x, float y, float sx, float sy);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_801697C0(void *, int, float, float, float, float, int);
static inline void fn_801697C0_Reordered(void *obj, int id, int flag, float x, float y, float sx, float sy) { fn_801697C0(obj, id, x, y, sx, sy, flag); }
#define fn_801697C0 fn_801697C0_Reordered
#endif
#ifdef __MWERKS__
extern void fn_801698B4(void *obj, int id, int flag, float x, float y);
#else
/* The definition orders its int and float parameters differently; see docs/notes/port_abi.md. */
extern void fn_801698B4(void *, int, float, float, int);
static inline void fn_801698B4_Reordered(void *obj, int id, int flag, float x, float y) { fn_801698B4(obj, id, x, y, flag); }
#define fn_801698B4 fn_801698B4_Reordered
#endif
extern void PreloadResource(int resId);
extern void MemoryManager_TimedFree(void *p);
}

#include "game/types/size_t.h"
void operator delete(void *);
extern "C" void MemoryManager_TimedFree(void *p);

/* The task interfaces are keyless here: inline destructor, pure task slots.
 * Their vtables and destructors are emitted (weak) at the end of this unit,
 * the first user in link order. */
class clYTaskInterface {
public:
    virtual ~clYTaskInterface() {}
    virtual void Delete() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    int id;
    int f8;
    int fC;
    clYTaskInterface(int i) : id(i), f8(0), fC(0) {}
};

class clCTaskInterface : public clYTaskInterface {
public:
    clCTaskInterface(int i) : clYTaskInterface(i) {}
    virtual ~clCTaskInterface() {}
    virtual void Delete() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    static void operator delete(void *p) { MemoryManager_TimedFree(p); }
};
struct clCSPartsGoal : clCTaskInterface {
    void *obj;
    int done;
    float t;
    virtual void Delete();
    virtual ~clCSPartsGoal();
    virtual void Update();
    virtual void Draw();
    clCSPartsGoal(void *o, int a);
};
extern "C++" void clCSPartsGoal::Draw() {
}

extern "C++" void clCSPartsGoal::Update() {
    clCSPartsGoal *self = this;
    float t;
    float a;
    float s;
    float splitY, splitT, splitSy, splitSx, outSx, outSy, outT;

    if (self->done) {
        self->fC = 1;
        return;
    }
    t = self->t;
    if (t >= 6.0f) {
        if (t < 15.0f) {
            a = (t - 6.0f) / 9.0f;
            s = 0.7f * a + 0.3f;
            fn_8016918C(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a);
        } else if (t < 18.0f) {
            s = 0.08f * ((t - 15.0f) / 3.0f) + 1.0f;
            fn_8016918C(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f);
        } else if (t < 21.0f) {
            s = 1.08f - 0.08f * ((t - 18.0f) / 3.0f);
            fn_8016918C(self->obj, 0x139F, 2, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f);
        } else if (t < 35.0f) {
            fn_801698B4(self->obj, 0x139F, 0, 320.0f, 300.0f);
            fn_80169468(self->obj, 0x139F, 2, 320.0f, 300.0f, 1.0f, 1.0f, 1.0f, 1.0f - (t - 21.0f) / 14.0f);
        } else if (t < 100.0f) {
            fn_801698B4(self->obj, 0x139F, 0, 320.0f, 300.0f);
        } else if (t < 105.0f) {
            outT = (t - 100.0f) / 5.0f;
            outSx = 1.0f - 0.05f * outT;
            outSy = 0.15f * outT + 1.0f;
            fn_801697C0(self->obj, 0x139F, 0, 320.0f, 300.0f, outSx, outSy);
            fn_8016918C(self->obj, 0x139F, 2, 320.0f, 300.0f, outSx, outSy, 1.0f, 1.0f, 1.0f, outT);
        }
    }
    t = self->t;
    if (t < 12.0f) {
        a = t / 12.0f;
        s = 0.8f * a + 0.3f;
        fn_8016918C(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, a);
    } else if (t < 18.0f) {
        a = (t - 12.0f) / 6.0f;
        s = 0.15f * a + 1.1f;
        fn_8016918C(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 1.0f - 0.5f * a);
    } else if (t < 23.0f) {
        a = (t - 18.0f) / 5.0f;
        s = 0.25f * a + 1.25f;
        fn_8016918C(self->obj, 0x139F, 1, 320.0f, 300.0f, s, s, 1.0f, 1.0f, 1.0f, 0.5f - 0.5f * a);
    } else if (t >= 105.0f) {
        splitT = (t - 105.0f) / 10.0f;
        splitSx = 0.85f * splitT + 0.95f;
        splitSy = 1.15f - 0.75f * splitT;
        fn_8016918C(self->obj, 0x139F, 1, 320.0f - 106.0f * splitT, splitY = 300.0f - 4.0f * splitT, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT);
        fn_8016918C(self->obj, 0x139F, 1, 114.0f * splitT + 320.0f, splitY, splitSx, splitSy, 1.0f, 1.0f, 1.0f, splitT);
    }
    self->t += 1.0f;
    if (self->t > 115.0f) {
        self->done = 1;
        self->t = 115.0f;
    }
}



extern "C++" clCSPartsGoal::~clCSPartsGoal() {}

extern "C++" clCSPartsGoal::clCSPartsGoal(void *o, int a) : clCTaskInterface(a) {
    obj = o;
    done = 0;
    t = 0.0f;
}

extern "C" void fn_8014196C(void) {
    PreloadResource(0x139F);
}

extern "C++" void clCSPartsGoal::Delete() {
    delete this;
}
