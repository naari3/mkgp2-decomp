/* 0x8005F5CC..0x8005FFBC: clItemBoxManager, the teSingleton that owns the
 * course's item boxes, and the spawn-table helpers. One TU (the class data
 * follows clItemBox.cpp's); five units merged by tools/merge_tus.py, names
 * suffixed _pN and mapped back in tools/extab_user_renames.json.
 * -inline deferred: the parts are in reverse address order. */
/* ==== game/clItemBoxManager_nm1.cpp (0x8005f868) ==== */
#include "game/types/clItemBox.h"
#include "game/types/size_t.h"

typedef struct ItemBoxSpawnEntry {
    float x, y, z;
    unsigned int flags;
} ItemBoxSpawnEntry;
void *operator new(size_t size);
void operator delete(void *ptr);
inline void *operator new(size_t, void *p) { return p; }
extern "C" {
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
extern const float lbl_806D2A10;
extern const float lbl_806D2A20;
int clItemBox_IsPickedUp(clItemBox *box);
void clItemBox_ResetTimer(clItemBox *box);
clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry);
unsigned char IsSpawnTableTerminator(const ItemBoxSpawnEntry *entry);
float *clItemBoxResponder_GetBoundPosVec3(void *responder);
unsigned char clItemBoxResponder_IsCmdSlotFree(void *responder);
void clItemBoxResponder_CmdGetWorldPos(void *responder, float *x, float *y, float *z);
void clItemBoxResponder_CmdSlotCountdown(void *responder);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
void clItemboxCheck_Destroy(void);
void clItemboxCheck_Create(void *table);
}
class ScopedTimer_p5 {
public:
ScopedTimer_p5(int slot) { m_slot = slot; m_startTick = OSGetTick(); }
~ScopedTimer_p5() {
Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / lbl_806D2A10);
}
private:
unsigned int m_startTick;
int m_slot;
};
template <class T> struct equal_to_p5 {
bool operator()(const T &a, const T &b) const { return a == b; }
};
template <class Op, class T> struct binder2nd_p5 {
Op op;
T value;
binder2nd_p5(const Op &o, const T &v) : op(o), value(v) {}
bool operator()(const T &x) const { return op(x, value); }
};
template <class Op, class T> inline binder2nd_p5<Op, T> bind2nd(const Op &o, const T &v)
{
return binder2nd_p5<Op, T>(o, v);
}
template <class T> struct NodeHolder_p5;
template <class T> struct ListValueCopy {
T value;
ListValueCopy(const T &v, NodeHolder_p5<T> &h);
operator T &() { return value; }
operator const T &() const { return value; }
};
template <class T> struct ListNode_p5 {
ListNode_p5 *prev;
ListNode_p5 *next;
ListValueCopy<T> value;
};
template <class T> struct ListIter_p5 {
ListNode_p5<T> *node;
ListIter_p5() {}
ListIter_p5(ListNode_p5<T> *n) : node(n) {}
T &operator*() const { return node->value; }
ListIter_p5 &operator++() { node = node->next; return *this; }
ListIter_p5 operator++(int) { ListIter_p5 tmp = *this; node = node->next; return tmp; }
bool operator==(const ListIter_p5 &o) const { return node == o.node; }
bool operator!=(const ListIter_p5 &o) const { return node != o.node; }
};
struct ListHead_p5;
template <class T> struct NodeHolder_p5 {
ListHead_p5 *owner;
ListNode_p5<T> *p;
NodeHolder_p5(ListHead_p5 *o, ListNode_p5<T> *n) : owner(o), p(n) {}
ListNode_p5<T> *release() { ListNode_p5<T> *n = p; p = 0; return n; }
};
struct ListHead_p5 {
ListHead_p5 *prev;
ListHead_p5 *next;
};
template <class T> struct ListImpl {
typedef ListNode_p5<T> Node;
typedef ListIter_p5<T> iterator;
unsigned long size;
ListHead_p5 head;
ListImpl();
~ListImpl() { erase(begin(), end()); }
iterator begin() { return iterator(((Node *)&head)->next); }
iterator end() { return iterator((Node *)&head); }
iterator erase(const iterator &first, const iterator &last);
iterator insert(const iterator &pos, const T &v);
void push_back(const T &v) { Node *n = (Node *)&head; insert(iterator(n), v); }
template <class Pred> void remove_if_p5(Pred pred);
};
template <> ListImpl<void *>::ListImpl();
template <> ListIter_p5<void *> ListImpl<void *>::insert(const ListIter_p5<void *> &pos, void * const &v);
template <> ListIter_p5<void *> ListImpl<void *>::erase(const ListIter_p5<void *> &first, const ListIter_p5<void *> &last);
template <class T> struct ListBase_p5 : ListImpl<T> {
~ListBase_p5() {}
};
struct ResponderList_p5 : ListBase_p5<void *> {
~ResponderList_p5() {}
};
struct BoxList_p5 : ListBase_p5<void *> {
~BoxList_p5() {}
};
class clItemBoxManager;
/* One instance, registered by the constructor (g_itemBoxManager). */
template <class T> class teSingleton {
public:
teSingleton();
virtual ~teSingleton();
};
template <> teSingleton<clItemBoxManager>::~teSingleton();
extern "C" teSingleton<clItemBoxManager> *lbl_806D10D0_p5;
template <class T> inline teSingleton<T>::teSingleton() { lbl_806D10D0_p5 = this; }
/* The item boxes of a course and the karts that can pick them up. */
class clItemBoxManager : public teSingleton<clItemBoxManager> {
public:
clItemBoxManager(void *table);
virtual ~clItemBoxManager();
ResponderList_p5 responders;
BoxList_p5 boxes;
unsigned char active;
};
template <> struct NodeHolder_p5<void *> {
ListHead_p5 *owner;
ListNode_p5<void *> *p;
NodeHolder_p5(ListHead_p5 *o, ListNode_p5<void *> *n) : owner(o), p(n) {}
~NodeHolder_p5() { if (p) operator delete(p); }
ListNode_p5<void *> *release() {
ListNode_p5<void *> *n = p;
p = 0;
return n;
}
};
extern "C" void clItemBoxManager_Update_Inner(clItemBoxManager *self);
extern "C" void clItemBoxManager_Draw_Inner(clItemBoxManager *self);


struct BoxVec3 {
float x, y, z;
BoxVec3(float a, float b, float c) : x(a), y(b), z(c) {}
~BoxVec3() {}
};
template <class T> inline ListNode_p5<T> *EraseListNodes(ListImpl<T> *self, ListNode_p5<T> *first, ListNode_p5<T> *last)
{
if (first == last) {
return last;
}
ListNode_p5<T> *lp = last->prev;
first->prev->next = lp->next;
lp->next->prev = first->prev;
while (first != last) {
ListNode_p5<T> *n = first;
first = first->next;
delete n;
self->size--;
}
return last;
}
template <class T> struct EraseIter {
ListNode_p5<T> *node;
EraseIter(ListNode_p5<T> *n) : node(n) {}
EraseIter(const EraseIter &o) : node(o.node) {}
};
template <class T> inline EraseIter<T> EraseListIters(ListImpl<T> *self, EraseIter<T> first, EraseIter<T> last)
{
if (first.node == last.node) {
return last;
}
ListNode_p5<T> *lp = last.node->prev;
first.node->prev->next = lp->next;
lp->next->prev = first.node->prev;
while (first.node != last.node) {
ListNode_p5<T> *n = first.node;
first.node = n->next;
delete n;
self->size--;
}
return last;
}
template <class T>
inline ListValueCopy<T>::ListValueCopy(const T &v, NodeHolder_p5<T> &h) try : value(v)
{
}
catch (...) {
operator delete(h.release());
}
static inline clItemBoxManager *clItemBoxManager_Get(void)
{
return (clItemBoxManager *)((lbl_806D10D0_p5) == 0 ? 0 : (lbl_806D10D0_p5)) ;
}
inline clItemBoxManager::clItemBoxManager(void *table)
{
active = 1;
if (table != 0) {
const ItemBoxSpawnEntry *entry;
clItemBoxManager_LoadAssets();
for (entry = static_cast<const ItemBoxSpawnEntry *>(table); !IsSpawnTableTerminator(entry); ++entry) {
boxes.push_back(clItemBox_FactoryCreate(entry));
}
clItemboxCheck_Create(table);
}
}
template <> teSingleton<clItemBoxManager>::~teSingleton() {}
#pragma auto_inline off
template <> ListImpl<void *>::ListImpl()
{
ListHead_p5 *h = &head;
size = 0;
h->next = h;
h->prev = h;
}
template <> ListIter_p5<void *> ListImpl<void *>::insert(const iterator &pos, void * const &v)
{
NodeHolder_p5<void *> h(&head, (Node *)operator new(sizeof(Node)));
new (&h.p->value) ListValueCopy<void *>(v, h);
Node *n = h.release();
pos.node->prev->next = n;
n->prev = pos.node->prev;
pos.node->prev = n;
n->next = pos.node;
size++;
return iterator(n);
}
template <> ListIter_p5<void *> ListImpl<void *>::erase(const iterator &first_, const iterator &last_)
{
iterator &first = (iterator &)first_;
iterator &last = (iterator &)last_;
if (first == last) {
return last;
}
Node *f = first.node;
Node *lp = last.node->prev;
f->prev->next = lp->next;
lp->next->prev = f->prev;
while (first != last) {
Node *n = first.node;
++first;
delete n;
size--;
}
return last;
}
template <> template <> void ListImpl<void *>::remove_if_p5<binder2nd_p5<equal_to_p5<void *>, void *> >(binder2nd_p5<equal_to_p5<void *>, void *> pred)
{
EraseIter<void *> e((ListNode_p5<void *> *)&head);
EraseIter<void *> i(e.node->next);
for (; i.node != e.node; i.node = i.node->next) {
if (pred(i.node->value)) {
EraseIter<void *> j(i);
j.node = j.node->next;
for (; j.node != e.node; j.node = j.node->next) {
if (!pred(j.node->value)) {
break;
}
}
i = EraseListIters(this, i, j);
if (i.node == e.node) {
break;
}
}
}
}
extern "C" clItemBoxManager *clItemBoxManager_GetOrCreate(void *table)
{
if (clItemBoxManager_Get() == 0) {
new clItemBoxManager(table);
}
return clItemBoxManager_Get();
}
extern "C" void clItemBoxManager_Update(clItemBoxManager *self)
{
ScopedTimer_p5 timer(0x24);
clItemBoxManager_Update_Inner(self);
}
extern "C" void clItemBoxManager_Update_Inner(clItemBoxManager *self)
{
ListIter_p5<void *> it;
ListIter_p5<void *> rt;
ListNode_p5<void *> *boxEnd;
ListNode_p5<void *> *responderEnd;
if (!self->active) {
return;
}
if (self->boxes.size == 0) {
return;
}
boxEnd = (ListNode_p5<void *> *)&self->boxes.head;
responderEnd = (ListNode_p5<void *> *)&self->responders.head;
for (it.node = (ListNode_p5<void *> *)self->boxes.head.next; it.node != boxEnd; ++it) {
clItemBox *box = static_cast<clItemBox *>(*it);
if (static_cast<unsigned char>(box->Tick()) != 1) {
continue;
}
for (rt.node = (ListNode_p5<void *> *)self->responders.head.next; rt.node != responderEnd; ++rt) {
void *responder = *rt;
float *p = clItemBoxResponder_GetBoundPosVec3(responder);
BoxVec3 d(p[0], p[1], p[2]);
d.x -= box->position.x;
d.y -= box->position.y;
d.z -= box->position.z;
if (d.x * d.x + d.y * d.y + d.z * d.z < lbl_806D2A20) {
if (static_cast<unsigned char>(clItemBox_IsPickedUp(box)) == 1) {
clItemBox_ResetTimer(box);
} else if (clItemBoxResponder_IsCmdSlotFree(responder) == 1) {
float x, y, z;
clItemBoxResponder_CmdGetWorldPos(responder, &x, &y, &z);
box->TransitionToDebris(x, y, z);
}
break;
}
}
}
for (rt.node = responderEnd->next; rt.node != responderEnd; ++rt) {
clItemBoxResponder_CmdSlotCountdown(*rt);
}
}
extern "C" void clItemBoxManager_Draw(clItemBoxManager *self)
{
ScopedTimer_p5 timer(0x24);
clItemBoxManager_Draw_Inner(self);
}
extern "C" void clItemBoxManager_Draw_Inner(clItemBoxManager *self)
{
ListNode_p5<void *> *it;
ListNode_p5<void *> *e;
if (self->boxes.size == 0) {
return;
}
e = (ListNode_p5<void *> *)&self->boxes.head;
clItemBoxManager_Bind(0);
for (it = e->next; it != e; it = it->next) {
static_cast<clItemBox *>(it->value.value)->Draw();
}
clItemBoxManager_UnbindCurrent();
clItemBoxManager_Bind(1);
for (it = e->next; it != e; it = it->next) {
static_cast<clItemBox *>(it->value.value)->Draw();
}
clItemBoxManager_UnbindCurrent();
clItemBoxManager_Bind(2);
for (it = e->next; it != e; it = it->next) {
static_cast<clItemBox *>(it->value.value)->Draw();
}
clItemBoxManager_UnbindCurrent();
}
extern "C" void clItemBoxManager_RegisterResponder(clItemBoxManager *self, void *responder)
{
self->responders.push_back(responder);
}
extern "C" void clItemBoxManager_UnregisterResponder(clItemBoxManager *self, void *responder)
{
equal_to_p5<void *> equal;
binder2nd_p5<equal_to_p5<void *>, void *> pred(equal, responder);
self->responders.remove_if_p5(pred);
}
#pragma auto_inline reset

/* ==== game/clItemBoxManager_ListDtors.cpp (0x8005f778) ==== */
void operator delete(void *ptr);
struct ItemBoxListNode {
ItemBoxListNode *prev;
ItemBoxListNode *next;
void *value;
};
struct ItemBoxListIter {
ItemBoxListNode *node;
ItemBoxListIter(ItemBoxListNode *p) : node(p) {}
};
extern "C" ItemBoxListIter DoublyLinkedList_EraseRange(
void *self, const ItemBoxListIter &first, const ItemBoxListIter &last);
struct ItemBoxListStorage {
unsigned long size;
ItemBoxListNode *prev;
ItemBoxListNode *next;
~ItemBoxListStorage() {
DoublyLinkedList_EraseRange(this, ItemBoxListIter(next),
ItemBoxListIter((ItemBoxListNode *)&prev));
}
};
struct ItemBoxListBase : ItemBoxListStorage {
~ItemBoxListBase() {}
};
struct ItemBoxBoxes : ItemBoxListBase {
~ItemBoxBoxes();
};
struct ItemBoxResponders : ItemBoxListBase {
~ItemBoxResponders();
};
ItemBoxResponders::~ItemBoxResponders() {}
ItemBoxBoxes::~ItemBoxBoxes() {}

/* ==== game/clItemBoxManager.cpp (0x8005f65c) ==== */
void *operator new(size_t size);
void operator delete(void *ptr);
extern "C" {
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
float *clItemBoxResponder_GetBoundPosVec3(void *responder);
unsigned char clItemBoxResponder_IsCmdSlotFree(void *responder);
void clItemBoxResponder_CmdGetWorldPos(void *responder, float *x, float *y, float *z);
void clItemBoxResponder_CmdSlotCountdown(void *responder);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
void clItemboxCheck_Destroy(void);
void clItemboxCheck_Create(void *table);
}
class ScopedTimer {
public:
ScopedTimer(int slot) { m_slot = slot; m_startTick = OSGetTick(); }
~ScopedTimer() {
Profiler_RecordFrame(m_slot, (float)(((OSGetTick() - m_startTick) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / lbl_806D2A10);
}
private:
unsigned int m_startTick;
int m_slot;
};
template <class T> struct equal_to {
bool operator()(const T &a, const T &b) const { return a == b; }
};
template <class Op, class T> struct binder2nd {
Op op;
T value;
binder2nd(const Op &o, const T &v) : op(o), value(v) {}
bool operator()(const T &x) const { return op(x, value); }
};
template <class Op, class T> inline binder2nd<Op, T> bind2nd(const Op &o, const T &v)
{
return binder2nd<Op, T>(o, v);
}
template <class T> struct ListNode {
ListNode *prev;
ListNode *next;
T value;
};
template <class T> struct ListIter {
ListNode<T> *node;
ListIter() {}
ListIter(ListNode<T> *n) : node(n) {}
T &operator*() const { return node->value; }
ListIter &operator++() { node = node->next; return *this; }
ListIter operator++(int) { ListIter tmp = *this; node = node->next; return tmp; }
bool operator==(const ListIter &o) const { return node == o.node; }
bool operator!=(const ListIter &o) const { return node != o.node; }
};
struct ListHead;
template <class T> struct NodeHolder {
ListHead *owner;
ListNode<T> *p;
NodeHolder(ListHead *o, ListNode<T> *n) : owner(o), p(n) {}
ListNode<T> *release() { ListNode<T> *n = p; p = 0; return n; }
};
struct ListHead {
ListHead *prev;
ListHead *next;
};
template <class T> struct ListImpl_p3 {
typedef ListNode<T> Node;
typedef ListIter<T> iterator;
unsigned long size;
ListHead head;
ListImpl_p3();
~ListImpl_p3() { erase(begin(), end()); }
iterator begin() { return iterator(((Node *)&head)->next); }
iterator end() { return iterator((Node *)&head); }
iterator erase(const iterator &first, const iterator &last);
iterator insert(const iterator &pos, const T &v);
void push_back(const T &v) { insert(end(), v); }
template <class Pred> void remove_if(Pred pred);
};
template <class T> struct ListBase : ListImpl_p3<T> {
~ListBase() {}
};
struct ResponderList : ListBase<void *> {
~ResponderList() {}
};
struct BoxList : ListBase<void *> {
~BoxList() {}
};
clItemBoxManager::~clItemBoxManager()
{
ListIter_p5<void *> it;
for (it = boxes.begin(); it != boxes.end(); ++it) {
delete static_cast<clItemBox *>(*it);
}
clItemBoxManager_TeardownAssets();
clItemboxCheck_Destroy();
}

/* ==== game/clItemBox_FactoryCreate.cpp (0x8005f5d8) ==== */
void *operator new(size_t size);
void operator delete(void *p);
#pragma auto_inline off
extern "C" clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry) {
if (entry->flags & 1) {
return new clItemBox(entry->x, entry->z);
}
return new clItemBox(entry->x, entry->y, entry->z);
}

/* ==== game/SpawnTable.c (0x8005f5cc) ==== */
/* One spawn table row, as ItemBoxSpawnEntry above: flags bit 0 = no height,
 * bit 1 = end of table. */
unsigned char IsSpawnTableTerminator(const ItemBoxSpawnEntry *entry) {
return (entry->flags >> 1) & 1;
}

