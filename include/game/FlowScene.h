#ifndef GAME_FLOWSCENE_H
#define GAME_FLOWSCENE_H
#include "game/types/size_t.h"

/*
 * Card / continue / result flow scene hierarchy (0x801FC1E0..0x80207324).
 *
 *   FlowRoot (__vt__9clCGameKP __vt__16clYTaskInterface, inline dtor)
 *     FlowTask (ctor __ct__17clMnTaskInterfaceFi, dtor __dt__17clMnTaskInterfaceFv, __vt__9clCGameKP __vt__17clMnTaskInterface)
 *       FlowScene (ctor __ct__19clMnCardT0InterfaceFi, dtor __dt__19clMnCardT0InterfaceFv, __vt__9clCGameKP __vt__19clMnCardT0Interface)
 *
 * Every class carries an undefined `_key` virtual so CW never emits the
 * vtables here; the vptr stores resolve to the real lbl_* tables through
 * tools/extab_user_renames.json.
 */

void *operator new(size_t size);
void operator delete(void *p) throw();
void *operator new[](size_t size);
void operator delete[](void *p) throw();

#include "game/types/VObject.h"

#include "game/types/InputState.h"

extern "C" InputState *g_pInputState;

static inline InputState *GetInput() {
    return g_pInputState == 0 ? (InputState *)0 : g_pInputState;
}

/* Owning pointer whose dtor deletes through the virtual dtor. */
template <class T> struct VHolder {
    T *p;
    VHolder() : p(0) {}
    VHolder(T *q) : p(q) {}
    ~VHolder() throw() { delete p; }
    void Reset(T *q) throw() {
        if (p != q) {
            delete p;
            p = q;
        }
    }
};

struct FlowRoot {
    virtual void _key();
    int id;
    int wait;
    int finishState;
    FlowRoot(int id_) : id(id_), wait(0), finishState(0) {}
    ~FlowRoot() {}
};

struct FlowTask : FlowRoot {
    FlowTask(int id);
    ~FlowTask();
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    bool CanUpdate() {
        if (wait > 0) {
            return 0;
        }
        return finishState <= 0;
    }
};

/* 0x230-byte text manager (ctor fn_80149214, dtor dtor_800869D0). */
struct TextManager {
    float x, y;          /* TexMgr_SetPos */
    float cursorX;
    float scaleX, scaleY;  /* TexMgr_SetScale */
    float angle;         /* TexMgr_SetAngle */
    int visible;
    char pad01C[4];
    unsigned int color;
    char pad024[0x22C - 0x24];
    float scale;
    TextManager();
    ~TextManager();
};

extern "C" {
int isJapanese(void);
void TexMgr_SetTexture(TextManager *tm, const char *fmt, ...);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void TexMgr_SetAlign(TextManager *tm, int mode);
void TexMgr_ApplyAlign(TextManager *tm);
void CreditMgr_SetActiveSlot(int slot);
int CreditMgr_GetCoinCount(int slot, int mode);
}

/* Scene list owned by FlowScene+0x10 (dtor dtor_801F4B10). */
struct ListNode {
    ListNode *prev;
    ListNode *next;
    FlowTask *task;
};

struct ListIter {
    ListNode *node;
    ListIter() {}
    ListIter(ListNode *n) : node(n) {}
    ListIter &operator=(const ListIter &o) {
        node = o.node;
        return *this;
    }
};

/* count + sentinel node {prev = last, next = first}. */
struct DoublyLinkedList {
    int count;
    ListNode *last;
    ListNode *first;
    DoublyLinkedList();
    ListIter Erase(ListIter it);
    ListNode *End() { return (ListNode *)&last; }
};

struct FlowSceneList {
    virtual ~FlowSceneList();
    virtual void Update();
    virtual void Draw();
    DoublyLinkedList entries;
    FlowSceneList() {}
};

struct SceneListImpl : FlowSceneList {
    SceneListImpl() {}
#ifdef SCENELISTIMPL_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    virtual void Update();
    virtual void Draw();
#ifndef SCENELISTIMPL_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    void Sort();
    void Kill(unsigned int id);
    ListIter Remove(ListIter it) { return entries.Erase(it); }
};

extern "C" {
FlowTask *MnTaskManager_Find(FlowSceneList *list, int id);
void MnTaskManager_Add(FlowSceneList *list, FlowTask *task, int mode);
void MnTaskManager_KillAll(FlowSceneList *list);
}

/* Fade helper owned by FlowScene+0x14 (dtor dtor_801F2724). */
struct FlowFader {
    virtual ~FlowFader();
    short a;
    short b;
    FlowFader() : a(0), b(0) {}
    void Step() {
        b++;
        short lim = a;
        if (b >= lim) {
            b = lim;
        }
    }
    bool Done() { return b >= a; }
};

extern "C" const float lbl_806DA880;

/* Fade helper variant with three floats (__vt__9clCGameKP __vt__14clFloatCounter). */
struct FlowFaderF : FlowFader {
    float x;
    float y;
    float z;
    FlowFaderF(float v) : x(v), y(v), z(v) {}
#ifdef GAME_FLOWFADERF_DEFAULT_CTOR_OUT_OF_LINE
    FlowFaderF();
#else
    FlowFaderF() : x(lbl_806DA880), y(lbl_806DA880), z(lbl_806DA880) {}
#endif
    virtual void _key2();
    float Value();                       /* Tween_GetValue */
    void Set(float from, float to, short dur); /* Tween_Set */
};

struct FlowFaderI : FlowFader {
    int x;
    int y;
    int z;
#ifdef GAME_FLOWFADERI_CTOR_OUT_OF_LINE
    FlowFaderI();                        /* FlowFaderI_ctor */
#else
    FlowFaderI() : x(0), y(0), z(0) {}
#endif
    virtual void _key2();
    int Value();                         /* TweenI_GetValue */
    void Set(int from, int to, short dur); /* TweenI_Set */
};

struct FlowScene : FlowTask {
    VHolder<FlowSceneList> list;
    VHolder<FlowFaderI> fader;
    int state;
    int subState;
    int timer;
    int cursor;
    FlowScene(int id);
    ~FlowScene();
    virtual void _key3();
};

struct ResCtrl {
    int resId;
    int pad_4, mode, textMode;
    unsigned char flag, pad11[3];
    float x, y, z, width, height, rotation, scaleX, scaleY;
    unsigned int colors[4];
    bool flipX;
    bool flipY;
    char pad46[2];
    int tail[4];
    ResCtrl();
    ~ResCtrl() {}
    void Show(float px, float py, float pz) {
        flag = 1;
        x = px;
        y = py;
        z = pz;
    }
    void SetScale(float s) {
        scaleX = s;
        scaleY = s;
    }
    void SetScaleXY(float sx, float sy) {
        scaleX = sx;
        scaleY = sy;
    }
    void SetSize(float w, float h) {
        width = w;
        height = h;
    }
    void SetColor(unsigned int c) {
        colors[0] = c;
        colors[1] = c;
        colors[2] = c;
        colors[3] = c;
    }
    void SetPos(float px, float py, float pz) {
        x = px;
        y = py;
        z = pz;
    }
};

#endif
