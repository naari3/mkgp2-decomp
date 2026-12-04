/* ---- SceneLists.cpp ---- */
/*
 * 0x80157940..0x80157DE0: std::list helpers (erase range, erase, insert, init)
 * for the object, cache and set lists of the attract / card browse scenes.
 */
#include "game/types/size_t.h"

#include "game/types/ListNode.h"

#include "game/types/ListIter.h"

#include "game/types/List.h"

extern "C" {
void MemoryManager_TimedFree(void *p);
void *Alloc(unsigned long size);
}

inline void *operator new(size_t, void *p) { return p; }
inline void operator delete(void *, void *) {}

/* Iterator passed and returned by value (copy ctor: hidden pointer ABI). */
struct ListPos {
    ListNode *n;
    ListPos(ListNode *p) : n(p) {}
    ListPos(const ListPos &p) : n(p.n) {}
};

struct ListValue {
    int a, b, c;
    ListValue(const ListValue &v) : a(v.a), b(v.b), c(v.c) {}
};

struct ListValueNode {
    ListNode link;
    ListValue value;
};

struct ListNodeGuard {
    ListNode **allocator;
    ListValueNode *node;
    ListNodeGuard(ListNode **a, ListValueNode *n) : allocator(a), node(n) {}
    ~ListNodeGuard() { if (node) MemoryManager_TimedFree(node); }
    ListValueNode *Release() {
        ListValueNode *p = node;
        node = 0;
        return p;
    }
};

#include "game/types/DataBuf.h"

#include "game/types/DrawObj.h"

#include "game/types/DrawScene.h"

#include "game/types/InputState.h"



/* TOP-END */

extern "C" {
void MemoryManager_TimedFree(void *p);
extern void __throw();
extern void LBuf_ctor();
void HSD_StateInvalidate(int state);
void SpriteHandle_DrawSingleLayer(int i);
void PreviewModel_RenderLayer(int i);
extern void GetInputManager();
extern void InputMgr_GetPlayer();
extern void RumbleUpdate();
extern void SetRumbleMode();
extern void SetSyncTarget();
int WeatherSystem_PickVariant(int sel);
void clStream_setVolume(int ch, int vol);
extern void CardBrowse_DrawBasicData();
extern void DrawScreenFill();
extern void Draw2D_Sprite();
unsigned char clStream_IsPlaying(int ch);
extern void ClSound_GetBgmVolume();
extern void UiSE_CountdownTick();
extern void UiSE_Decide2();
extern void UiSE_SelectChange();
extern void clMnTimeSprTask_SetTimer();
extern unsigned int lbl_806D8390;
extern const float lbl_806D8394;
extern const float lbl_806D8398;
extern const float lbl_806D839C;
extern unsigned int lbl_806D83A0;
extern unsigned int lbl_806D83A4;
extern unsigned int lbl_806D83A8;
extern unsigned int lbl_806D83AC;
extern const float lbl_806D83B0;
extern unsigned int lbl_806D83B4;
extern unsigned int lbl_806D83B8;
extern unsigned int lbl_806D83BC;
extern unsigned int lbl_806D83C0;
void UiSE_CursorMove(void);
extern struct InputState *g_pInputState;
extern const float lbl_806D83C4;
extern const float lbl_806D83C8;
extern void GetTextureByIdAndLang();
extern void Time_GetClockDigit();
extern void Draw2D_TextF1Alpha();
extern void Draw2D_TextF0Alpha();
extern void Draw2D_SpriteScaledAlpha();
extern void Draw2D_SpriteAlpha();
extern void isJapanese();
extern unsigned int lbl_806D83CC;
extern unsigned int lbl_806D83D0;
extern unsigned int lbl_806D83D4;
extern unsigned int lbl_806D83DC;
extern unsigned int lbl_806D83E0;
extern unsigned int lbl_806D83EC;
extern unsigned int lbl_806D83F8;
extern unsigned int lbl_806D83FC;
extern unsigned int lbl_806D8400;
extern unsigned int lbl_806D8404;
extern unsigned int lbl_806D8408;
extern unsigned int lbl_806D840C;
extern unsigned int lbl_806D8410;
extern unsigned int lbl_806D8414;
extern unsigned int lbl_806D8418;
extern unsigned int lbl_806D841C;
extern unsigned int lbl_806D8420;
extern unsigned int lbl_806D8424;
extern unsigned int lbl_806D8428;
extern unsigned int lbl_806D842C;
extern unsigned int lbl_806D8430;
extern unsigned int lbl_806D8434;
extern unsigned int lbl_806D843C;
extern unsigned int lbl_806D8448;
extern unsigned int lbl_80367E24[];
extern unsigned int lbl_80367E38[];
extern void Draw2D_TextF1ScaledAlpha();
extern unsigned int lbl_806D8454;
extern unsigned int lbl_806D8458;
extern unsigned int lbl_806D845C;
extern unsigned int lbl_806D8460;
extern unsigned int lbl_806D8464;
extern unsigned int lbl_806D8470;
extern unsigned int lbl_806D8484;
extern unsigned int lbl_806D8488;
extern unsigned int lbl_806D848C;
extern unsigned int lbl_806D8490;
extern unsigned int lbl_806D8494;
extern unsigned int lbl_806D84A0;
extern unsigned int clCSSceneCardBrowse_rodata_803678D8[];
extern unsigned int lbl_806D84B0;
extern unsigned int lbl_806D84B4;
extern unsigned int lbl_806D84B8;
extern unsigned int lbl_806D84BC;
extern unsigned int lbl_806D84C0;
extern unsigned int lbl_806D84C4;
extern unsigned int lbl_806D84C8;
extern unsigned int lbl_806D84CC;
extern unsigned int lbl_806D84D0;
extern unsigned int lbl_806D84D4;
extern void Item_GetDescriptorField0();
extern void Item_GetDescriptorField8();
extern void Item_GetDescriptorFieldC();
extern void PlayerData_GetUnlockedItemIdByIndex_U8();
extern void ItemClass_GetColor();
extern void Draw2D_TextF0RGBA();
extern void Draw2D_SpriteScaledRGBA();
extern void Item_GetLocalizedVariantText();
extern void Item_GetLocalizedName();
extern unsigned int lbl_806D84DC;
extern unsigned int lbl_806D84E0;
extern unsigned int lbl_806D84E4;
extern unsigned int lbl_806D84E8;
extern unsigned int lbl_806D84EC;
extern unsigned int lbl_806D84F0;
extern unsigned int lbl_806D84F4;
extern unsigned int lbl_806D84F8;
extern unsigned int lbl_806D84FC;
extern unsigned int lbl_806D8500;
extern unsigned int lbl_806D8504;
extern unsigned int lbl_806D8508;
extern unsigned int lbl_806D850C;
extern unsigned int lbl_806D8510;
extern unsigned int lbl_806D8514;
extern unsigned int lbl_806D8518;
extern unsigned int lbl_806D851C;
extern unsigned int lbl_806D8520;
extern unsigned int lbl_806D8524;
extern unsigned int lbl_806D8528;
extern unsigned int lbl_806D852C;
extern unsigned int lbl_806D8530;
extern unsigned int lbl_806D8534;
extern unsigned int lbl_806D8538;
extern unsigned int lbl_806D853C;
extern unsigned int lbl_806D8540;
extern unsigned int lbl_806D8544;
extern unsigned int lbl_806D8548;
extern unsigned int lbl_806D854C;
extern unsigned int lbl_806D8550;
extern unsigned int lbl_806D8554;
extern unsigned int lbl_806D8558;
extern unsigned int lbl_806D855C;
extern unsigned int lbl_806D8560;
extern unsigned int lbl_806D8564;
extern unsigned int lbl_806D8568;
extern unsigned int lbl_806D856C;
extern unsigned int lbl_806D8570;
ListPos ObjList_EraseRange(List *l, ListPos first, ListPos last);
void ObjList_Erase(ListIter *ret, List *l, ListIter *it);
ListPos ObjList_Insert(List *l, const ListPos &pos, const ListValue &value);
void ObjList_Init(List *l);
ListPos CacheList_EraseRange(List *l, ListPos first, ListPos last);
void CacheList_Erase(ListIter *ret, List *l, ListIter *it);
ListPos CacheList_Insert(List *l, const ListPos &pos, const ListValue &value);
void CacheList_Init(List *l);
ListPos SetSubList_EraseRange(List *l, ListPos first, ListPos last);
void CardBrowseList_Init(List *l);
DataBuf *dtor_80157EC0(DataBuf *self, short flag);
void clCSSceneCardBrowse_Draw(DrawScene *self);
void clCSSceneCardBrowse_Update(void);
void CardBrowse_DrawTimeAttackData(void);
void CardBrowse_DrawVersusData(void);
void CardBrowse_DrawGrandPrixData(void);
void CardBrowse_DrawItemData(void);

}

static inline void UnlinkRange(ListNode *head, ListNode *last)
{
    ListNode *tail = last->prev;
    head->prev->next = tail->next;
    tail->next->prev = head->prev;
}

static inline ListPos InsertNode(List *l, ListNode *at, ListValueNode *node)
{
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    ++l->size;
    return ListPos(&node->link);
}

static inline InputState *input_state(void)
{
    if (g_pInputState == 0) {
        return 0;
    }
    return g_pInputState;
}



extern "C" ListPos ObjList_EraseRange(List *l, ListPos first, ListPos last)
{
    if (first.n == last.n) {
        return last;
    }
    UnlinkRange(first.n, last.n);
    while (first.n != last.n) {
        ListNode *p = first.n;
        first.n = p->next;
        MemoryManager_TimedFree(p);
        --l->size;
    }
    return last;
}

extern "C" void ObjList_Erase(ListIter *ret, List *l, ListIter *it)
{
    ListNode *p = it->n;
    ListNode *next = p->next;
    ListNode *prev = p->prev;
    it->n = next;
    prev->next = next;
    p->next->prev = p->prev;
    MemoryManager_TimedFree(p);
    ListNode *r = it->n;
    int s = l->size;
    l->size = --s;
    ret->n = r;
}

extern "C" ListPos ObjList_Insert(List *l, const ListPos &pos, const ListValue &value)
{
    ListNodeGuard guard(&l->head.prev, (ListValueNode *)Alloc(sizeof(ListValueNode)));
    new (&guard.node->value) ListValue(value);
    return InsertNode(l, pos.n, guard.Release());
}

extern "C" void ObjList_Init(List *l)
{
    ListNode *h = &l->head;
    l->size = 0;
    h->next = h;
    h->prev = h;
}

extern "C" ListPos CacheList_EraseRange(List *l, ListPos first, ListPos last)
{
    if (first.n == last.n) {
        return last;
    }
    UnlinkRange(first.n, last.n);
    while (first.n != last.n) {
        ListNode *p = first.n;
        first.n = p->next;
        MemoryManager_TimedFree(p);
        --l->size;
    }
    return last;
}

extern "C" void CacheList_Erase(ListIter *ret, List *l, ListIter *it)
{
    ListNode *p = it->n;
    ListNode *next = p->next;
    ListNode *prev = p->prev;
    it->n = next;
    prev->next = next;
    p->next->prev = p->prev;
    MemoryManager_TimedFree(p);
    ListNode *r = it->n;
    int s = l->size;
    l->size = --s;
    ret->n = r;
}

extern "C" ListPos CacheList_Insert(List *l, const ListPos &pos, const ListValue &value)
{
    ListNodeGuard guard(&l->head.prev, (ListValueNode *)Alloc(sizeof(ListValueNode)));
    new (&guard.node->value) ListValue(value);
    return InsertNode(l, pos.n, guard.Release());
}

extern "C" void CacheList_Init(List *l)
{
    ListNode *h = &l->head;
    l->size = 0;
    h->next = h;
    h->prev = h;
}

extern "C" ListPos SetSubList_EraseRange(List *l, ListPos first, ListPos last)
{
    if (first.n == last.n) {
        return last;
    }
    UnlinkRange(first.n, last.n);
    while (first.n != last.n) {
        ListNode *p = first.n;
        first.n = p->next;
        MemoryManager_TimedFree(p);
        --l->size;
    }
    return last;
}

/* LList_Insert: the insert of the other list type (LList, 0x94-byte values). */
#include "game/types/LNode.h"
#include "game/types/LList.h"
struct LPos { LNode *n; LPos(LNode *p) : n(p) {} LPos(const LPos &p) : n(p.n) {} };
struct LBuf {
    int pad0;
    void *data;
    char rest[0x94 - 8];
    LBuf(const LBuf &o); /* LBuf_ctor */
};
struct LValue {
    int a;
    LBuf b;
    LValue(const LValue &v) : a(v.a), b(v.b) {}
};
struct LValueNode { LNode link; LValue value; };
struct LGuard {
    LNode **allocator;
    LValueNode *node;
    LGuard(LNode **a, LValueNode *n) : allocator(a), node(n) {}
    ~LGuard() { if (node) MemoryManager_TimedFree(node); } /* weak copy = dtor_80157EC0 */
    LValueNode *Release() { LValueNode *p = node; node = 0; return p; }
};

static inline LPos LInsert(LList *l, LNode *at, LValueNode *node)
{
    at->prev->next = &node->link;
    node->link.prev = at->prev;
    at->prev = &node->link;
    node->link.next = at;
    ++l->count;
    return LPos(&node->link);
}

extern "C" LPos LList_Insert(LList *l, const LPos &pos, const LValue &value)
{
    LGuard guard(&l->end.prev, (LValueNode *)Alloc(sizeof(LValueNode)));
    new (&guard.node->value) LValue(value);
    return LInsert(l, pos.n, guard.Release());
}
