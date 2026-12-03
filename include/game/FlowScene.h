#ifndef GAME_FLOWSCENE_H
#define GAME_FLOWSCENE_H
#include "game/types/size_t.h"

/*
 * Card / continue / result flow scene hierarchy (0x801FC1E0..0x80207324).
 *
 *   clYTaskInterface, clMnTaskInterface (game/types/clYTaskInterface.h)
 *     clMnCardT0Interface (ctor __ct__19clMnCardT0InterfaceFi, dtor __dt__19clMnCardT0InterfaceFv, __vt__9clCGameKP __vt__19clMnCardT0Interface)
 *
 * The faders carry an undefined `_key` virtual so CW never emits their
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

/* The menu task bases. */
#include "game/types/clYTaskInterface.h"

/* 0x230-byte text manager (ctor fn_80149214, dtor dtor_800869D0). */
#define TEXTMANAGER_EXTERN_DTOR
#include "game/types/TextManager.h"

extern "C" {
int isJapanese(void);
void TexMgr_SetTexture(TextManager *tm, const char *fmt, ...);
void TexMgr_SetPos(TextManager *tm, float x, float y);
void TexMgr_SetAlign(TextManager *tm, int mode);
void TexMgr_ApplyAlign(TextManager *tm);
void CreditMgr_SetActiveSlot(int slot);
int CreditMgr_GetCoinCount(int slot, int mode);
}

/* Scene list owned by clMnCardT0Interface+0x10 (dtor dtor_801F4B10). */
struct ListNode {
    ListNode *prev;
    ListNode *next;
    clMnTaskInterface *task;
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

/* clMnTaskManager (RTTI): the menus' task list. Seen here as a
 * FlowSceneList child; game/NamCamFlow_private.h has the
 * clYTaskManager<clMnTaskInterface> form and defines
 * FLOWSCENE_NO_TASKMANAGER. */
#ifndef FLOWSCENE_NO_TASKMANAGER
struct clMnTaskManager : FlowSceneList {
    clMnTaskManager() {}
#ifdef CLMNTASKMANAGER_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    virtual void Update();
    virtual void Draw();
#ifndef CLMNTASKMANAGER_EXTERNAL_VTABLE
    virtual void _key2();
#endif
    void Sort();
    void Kill(unsigned int id);
    ListIter Remove(ListIter it) { return entries.Erase(it); }
};
#endif /* FLOWSCENE_NO_TASKMANAGER */

extern "C" {
clMnTaskInterface *MnTaskManager_Find(FlowSceneList *list, int id);
void MnTaskManager_Add(FlowSceneList *list, clMnTaskInterface *task, int mode);
void MnTaskManager_KillAll(FlowSceneList *list);
}

/* The counters: clCounterInterface and its float / int children. A unit
 * that sees another declaration of them (game/NamCamCounters.h) defines
 * FLOWSCENE_NO_COUNTERS and gets only the names here. */
#ifdef FLOWSCENE_NO_COUNTERS
class clCounterInterface;
class clFloatCounter;
class clIntCounter;
#else
#include "game/types/clCounters.h"
#endif /* FLOWSCENE_NO_COUNTERS */

/* Base of the card / continue flow scenes; ctor and the key destructor are
 * in game/clMnCardT0Interface.cpp. */
struct clMnCardT0Interface : clMnTaskInterface {
    virtual ~clMnCardT0Interface();
    VHolder<FlowSceneList> list;
    VHolder<clIntCounter> fader;
    int state;
    int subState;
    int timer;
    int cursor;
    clMnCardT0Interface(int id);
};

#include "game/types/ResCtrl.h"

#endif
