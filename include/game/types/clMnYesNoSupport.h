#ifndef GAME_CLMNYESNO_SUPPORT_H
#define GAME_CLMNYESNO_SUPPORT_H
#include "game/types/size_t.h"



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

#include "game/types/clMnTaskInterface.h"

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
clMnTaskInterface *MnTaskManager_Find(FlowSceneList *list, int id);
void MnTaskManager_Add(FlowSceneList *list, clMnTaskInterface *task, int mode);
void MnTaskManager_KillAll(FlowSceneList *list);
}


#include "game/types/clCounters.h"

#include "game/types/ResCtrl.h"

#endif
