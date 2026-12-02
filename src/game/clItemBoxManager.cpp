/* 0x8005F5CC..0x8005FFBC: clItemBoxManager, the teSingleton that owns the
 * course's item boxes, and the spawn-table helpers. One TU (the class data
 * follows clItemBox.cpp's); five units merged by tools/merge_tus.py, names
 * suffixed _pN and mapped back in tools/extab_user_renames.json.
 * -inline deferred: the parts are in reverse address order. */
/* ==== game/clItemBoxManager_nm1.cpp (0x8005f868) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cats off
#pragma warn_notinlined off
typedef unsigned long size_t_p5;
void *operator new(size_t_p5 size_p5);
void operator delete(void *ptr_p5);
inline void *operator new(size_t_p5, void *p_p5) { return p_p5; }
extern "C"{
unsigned int OSGetTick_p5(void);
void Profiler_RecordFrame_p5(int slot_p5, float value_p5);
extern const float lbl_806D2A10_p5;
extern const float lbl_806D2A20_p5;
void clItemBox_Dtor_p5(void *box_p5, int flag_p5);
unsigned char clItemBox_Tick_p5(void *box_p5);
void clItemBox_Draw_p5(void *box_p5);
unsigned char clItemBox_IsPickedUp_p5(void *box_p5);
void clItemBox_ResetTimer_p5(void *box_p5);
void clItemBox_TransitionToDebris_p5(void *box_p5, float x_p5, float y_p5, float z_p5);
void *clItemBox_FactoryCreate_p5(void *entry_p5);
unsigned char IsSpawnTableTerminator_p5(void *entry_p5);
float *clItemBoxResponder_GetBoundPosVec3_p5(void *responder_p5);
unsigned char clItemBoxResponder_IsCmdSlotFree_p5(void *responder_p5);
void clItemBoxResponder_CmdGetWorldPos_p5(void *responder_p5, float *x_p5, float *y_p5, float *z_p5);
void clItemBoxResponder_CmdSlotCountdown_p5(void *responder_p5);
void clItemBoxManager_Bind_p5(int index_p5);
void clItemBoxManager_UnbindCurrent_p5(void);
void clItemBoxManager_TeardownAssets_p5(void);
void clItemBoxManager_LoadAssets_p5(void);
void fn_8016CB4C_p5(void);
void fn_8016CBAC_p5(void *table_p5);
}
class ScopedTimer_p5 {
public:
ScopedTimer_p5(int slot_p5) { m_slot_p5 = slot_p5; m_startTick_p5 = OSGetTick_p5(); }
~ScopedTimer_p5() {
Profiler_RecordFrame_p5(m_slot_p5, (float)(((OSGetTick_p5() - m_startTick_p5) << 3) / ((*(volatile unsigned int *)0x800000F8 >> 2) / 125000)) / lbl_806D2A10_p5);
}
private:
unsigned int m_startTick_p5;
int m_slot_p5;
};
template <class T_p5> struct equal_to_p5 {
bool operator()(const T_p5 &a_p5, const T_p5 &b_p5) const { return a_p5 == b_p5; }
};
template <class Op_p5, class T_p5> struct binder2nd_p5 {
Op_p5 op_p5;
T_p5 value_p5;
binder2nd_p5(const Op_p5 &o_p5, const T_p5 &v_p5) : op_p5(o_p5), value_p5(v_p5) {}
bool operator()(const T_p5 &x_p5) const { return op_p5(x_p5, value_p5); }
};
template <class Op_p5, class T_p5> inline binder2nd_p5<Op_p5, T_p5> bind2nd(const Op_p5 &o_p5, const T_p5 &v_p5)
{
return binder2nd_p5<Op_p5, T_p5>(o_p5, v_p5);
}
template <class T_p5> struct NodeHolder_p5;
template <class T_p5> struct ListValueCopy {
T_p5 value_p5;
ListValueCopy(const T_p5 &v_p5, NodeHolder_p5<T_p5> &h_p5);
operator T_p5 &() { return value_p5; }
operator const T_p5 &() const { return value_p5; }
};
template <class T_p5> struct ListNode_p5 {
ListNode_p5 *prev_p5;
ListNode_p5 *next_p5;
ListValueCopy<T_p5> value_p5;
};
template <class T_p5> struct ListIter_p5 {
ListNode_p5<T_p5> *node_p5;
ListIter_p5() {}
ListIter_p5(ListNode_p5<T_p5> *n_p5) : node_p5(n_p5) {}
T_p5 &operator*() const { return node_p5->value_p5; }
ListIter_p5 &operator++() { node_p5 = node_p5->next_p5; return *this; }
ListIter_p5 operator++(int) { ListIter_p5 tmp_p5 = *this; node_p5 = node_p5->next_p5; return tmp_p5; }
bool operator==(const ListIter_p5 &o_p5) const { return node_p5 == o_p5.node_p5; }
bool operator!=(const ListIter_p5 &o_p5) const { return node_p5 != o_p5.node_p5; }
};
struct ListHead_p5;
template <class T_p5> struct NodeHolder_p5 {
ListHead_p5 *owner_p5;
ListNode_p5<T_p5> *p_p5;
NodeHolder_p5(ListHead_p5 *o_p5, ListNode_p5<T_p5> *n_p5) : owner_p5(o_p5), p_p5(n_p5) {}
ListNode_p5<T_p5> *release_p5() { ListNode_p5<T_p5> *n_p5 = p_p5; p_p5 = 0; return n_p5; }
};
struct ListHead_p5 {
ListHead_p5 *prev_p5;
ListHead_p5 *next_p5;
};
template <class T_p5> struct ListImpl {
typedef ListNode_p5<T_p5> Node_p5;
typedef ListIter_p5<T_p5> iterator_p5;
unsigned long size_p5;
ListHead_p5 head_p5;
ListImpl();
~ListImpl() { erase(begin_p5(), end_p5()); }
iterator_p5 begin_p5() { return iterator_p5(((Node_p5 *)&head_p5)->next_p5); }
iterator_p5 end_p5() { return iterator_p5((Node_p5 *)&head_p5); }
iterator_p5 erase(const iterator_p5 &first_p5, const iterator_p5 &last_p5);
iterator_p5 insert(const iterator_p5 &pos_p5, const T_p5 &v_p5);
void push_back_p5(const T_p5 &v_p5) { Node_p5 *n_p5 = (Node_p5 *)&head_p5; insert(iterator_p5(n_p5), v_p5); }
template <class Pred_p5> void remove_if_p5(Pred_p5 pred_p5);
};
template <> ListImpl<void *>::ListImpl();
template <> ListIter_p5<void *> ListImpl<void *>::insert(const ListIter_p5<void *> &pos_p5, void * const &v_p5);
template <> ListIter_p5<void *> ListImpl<void *>::erase(const ListIter_p5<void *> &first_p5, const ListIter_p5<void *> &last_p5);
template <class T_p5> struct ListBase_p5 : ListImpl<T_p5> {
~ListBase_p5() {}
};
struct ResponderList_p5 : ListBase_p5<void *> {
~ResponderList_p5() {}
};
struct BoxList_p5 : ListBase_p5<void *> {
~BoxList_p5() {}
};
class clItemBoxManager;
/* One instance, registered by the constructor (lbl_806D10D0). */
template <class T> class teSingleton {
public:
teSingleton();
virtual ~teSingleton();
};
extern "C" teSingleton<clItemBoxManager> *lbl_806D10D0_p5;
template <class T> inline teSingleton<T>::teSingleton() { lbl_806D10D0_p5 = this; }
/* The item boxes of a course and the karts that can pick them up. */
class clItemBoxManager : public teSingleton<clItemBoxManager> {
public:
clItemBoxManager(void *table_p5);
virtual ~clItemBoxManager();
ResponderList_p5 responders_p5;
BoxList_p5 boxes_p5;
unsigned char active_p5;
};
template <> struct NodeHolder_p5<void *> {
ListHead_p5 *owner_p5;
ListNode_p5<void *> *p_p5;
NodeHolder_p5(ListHead_p5 *o_p5, ListNode_p5<void *> *n_p5) : owner_p5(o_p5), p_p5(n_p5) {}
~NodeHolder_p5() { if (p_p5) operator delete(p_p5); }
ListNode_p5<void *> *release_p5() {
ListNode_p5<void *> *n_p5 = p_p5;
p_p5 = 0;
return n_p5;
}
};
extern "C"void clItemBoxManager_Update_Inner(clItemBoxManager *self_p5);
extern "C"void clItemBoxManager_Draw_Inner(clItemBoxManager *self_p5);

#pragma auto_inline off

struct Vec3_p5 {
float x_p5, y_p5, z_p5;
Vec3_p5(float a_p5, float b_p5, float c_p5) : x_p5(a_p5), y_p5(b_p5), z_p5(c_p5) {}
~Vec3_p5() {}
};
template <class T_p5> inline ListNode_p5<T_p5> *EraseListNodes(ListImpl<T_p5> *self_p5, ListNode_p5<T_p5> *first_p5, ListNode_p5<T_p5> *last_p5)
{
if (first_p5 == last_p5) {
return last_p5;
}
ListNode_p5<T_p5> *lp_p5 = last_p5->prev_p5;
first_p5->prev_p5->next_p5 = lp_p5->next_p5;
lp_p5->next_p5->prev_p5 = first_p5->prev_p5;
while (first_p5 != last_p5) {
ListNode_p5<T_p5> *n_p5 = first_p5;
first_p5 = first_p5->next_p5;
delete n_p5;
self_p5->size_p5--;
}
return last_p5;
}
template <class T_p5> struct EraseIter_p5 {
ListNode_p5<T_p5> *node_p5;
EraseIter_p5(ListNode_p5<T_p5> *n_p5) : node_p5(n_p5) {}
EraseIter_p5(const EraseIter_p5 &o_p5) : node_p5(o_p5.node_p5) {}
};
template <class T_p5> inline EraseIter_p5<T_p5> EraseListIters(ListImpl<T_p5> *self_p5, EraseIter_p5<T_p5> first_p5, EraseIter_p5<T_p5> last_p5)
{
if (first_p5.node_p5 == last_p5.node_p5) {
return last_p5;
}
ListNode_p5<T_p5> *lp_p5 = last_p5.node_p5->prev_p5;
first_p5.node_p5->prev_p5->next_p5 = lp_p5->next_p5;
lp_p5->next_p5->prev_p5 = first_p5.node_p5->prev_p5;
while (first_p5.node_p5 != last_p5.node_p5) {
ListNode_p5<T_p5> *n_p5 = first_p5.node_p5;
first_p5.node_p5 = n_p5->next_p5;
delete n_p5;
self_p5->size_p5--;
}
return last_p5;
}
template <class T_p5>
inline ListValueCopy<T_p5>::ListValueCopy(const T_p5 &v_p5, NodeHolder_p5<T_p5> &h_p5) try : value_p5(v_p5)
{
}
catch (...) {
operator delete(h_p5.release_p5());
}
static inline clItemBoxManager *clItemBoxManager_Get_p5(void)
{
return (clItemBoxManager *)((lbl_806D10D0_p5) == 0 ? 0 : (lbl_806D10D0_p5)) ;
}
inline clItemBoxManager::clItemBoxManager(void *table_p5)
{
active_p5 = 1;
if (table_p5 != 0) {
char *entry_p5;
clItemBoxManager_LoadAssets_p5();
for (entry_p5 = (char *)table_p5; !IsSpawnTableTerminator_p5(entry_p5); entry_p5 += 0x10) {
boxes_p5.push_back_p5(clItemBox_FactoryCreate_p5(entry_p5));
}
fn_8016CBAC_p5(table_p5);
}
}
#pragma auto_inline on
template <> teSingleton<clItemBoxManager>::~teSingleton() {}
#pragma auto_inline off
template <> ListImpl<void *>::ListImpl()
{
ListHead_p5 *h_p5 = &head_p5;
size_p5 = 0;
h_p5->next_p5 = h_p5;
h_p5->prev_p5 = h_p5;
}
template <> ListIter_p5<void *> ListImpl<void *>::insert(const iterator_p5 &pos_p5, void * const &v_p5)
{
NodeHolder_p5<void *> h_p5(&head_p5, (Node_p5 *)operator new(sizeof(Node_p5)));
new (&h_p5.p_p5->value_p5) ListValueCopy<void *>(v_p5, h_p5);
Node_p5 *n_p5 = h_p5.release_p5();
pos_p5.node_p5->prev_p5->next_p5 = n_p5;
n_p5->prev_p5 = pos_p5.node_p5->prev_p5;
pos_p5.node_p5->prev_p5 = n_p5;
n_p5->next_p5 = pos_p5.node_p5;
size_p5++;
return iterator_p5(n_p5);
}
template <> ListIter_p5<void *> ListImpl<void *>::erase(const iterator_p5 &first__p5, const iterator_p5 &last__p5)
{
iterator_p5 &first_p5 = (iterator_p5 &)first__p5;
iterator_p5 &last_p5 = (iterator_p5 &)last__p5;
if (first_p5 == last_p5) {
return last_p5;
}
Node_p5 *f_p5 = first_p5.node_p5;
Node_p5 *lp_p5 = last_p5.node_p5->prev_p5;
f_p5->prev_p5->next_p5 = lp_p5->next_p5;
lp_p5->next_p5->prev_p5 = f_p5->prev_p5;
while (first_p5 != last_p5) {
Node_p5 *n_p5 = first_p5.node_p5;
++first_p5;
delete n_p5;
size_p5--;
}
return last_p5;
}
template <> template <> void ListImpl<void *>::remove_if_p5<binder2nd_p5<equal_to_p5<void *>, void *> >(binder2nd_p5<equal_to_p5<void *>, void *> pred_p5)
{
EraseIter_p5<void *> e_p5((ListNode_p5<void *> *)&head_p5);
EraseIter_p5<void *> i_p5(e_p5.node_p5->next_p5);
for (; i_p5.node_p5 != e_p5.node_p5; i_p5.node_p5 = i_p5.node_p5->next_p5) {
if (pred_p5(i_p5.node_p5->value_p5)) {
EraseIter_p5<void *> j_p5(i_p5);
j_p5.node_p5 = j_p5.node_p5->next_p5;
for (; j_p5.node_p5 != e_p5.node_p5; j_p5.node_p5 = j_p5.node_p5->next_p5) {
if (!pred_p5(j_p5.node_p5->value_p5)) {
break;
}
}
i_p5 = EraseListIters(this, i_p5, j_p5);
if (i_p5.node_p5 == e_p5.node_p5) {
break;
}
}
}
}
extern "C"clItemBoxManager *SoundDriver_GetOrCreate(void *table_p5)
{
if (clItemBoxManager_Get_p5() == 0) {
new clItemBoxManager(table_p5);
}
return clItemBoxManager_Get_p5();
}
extern "C"void clItemBoxManager_Update(clItemBoxManager *self_p5)
{
ScopedTimer_p5 timer_p5(0x24);
clItemBoxManager_Update_Inner(self_p5);
}
extern "C"void clItemBoxManager_Update_Inner(clItemBoxManager *self_p5)
{
ListIter_p5<void *> it_p5;
ListIter_p5<void *> rt_p5;
ListNode_p5<void *> *boxEnd_p5;
ListNode_p5<void *> *responderEnd_p5;
if (!self_p5->active_p5) {
return;
}
if (self_p5->boxes_p5.size_p5 == 0) {
return;
}
boxEnd_p5 = (ListNode_p5<void *> *)&self_p5->boxes_p5.head_p5;
responderEnd_p5 = (ListNode_p5<void *> *)&self_p5->responders_p5.head_p5;
for (it_p5.node_p5 = (ListNode_p5<void *> *)self_p5->boxes_p5.head_p5.next_p5; it_p5.node_p5 != boxEnd_p5; ++it_p5) {
void *box_p5 = *it_p5;
if (clItemBox_Tick_p5(box_p5) != 1) {
continue;
}
for (rt_p5.node_p5 = (ListNode_p5<void *> *)self_p5->responders_p5.head_p5.next_p5; rt_p5.node_p5 != responderEnd_p5; ++rt_p5) {
void *responder_p5 = *rt_p5;
float *p_p5 = clItemBoxResponder_GetBoundPosVec3_p5(responder_p5);
Vec3_p5 d_p5(p_p5[0], p_p5[1], p_p5[2]);
d_p5.x_p5 -= ((float *)box_p5)[2];
d_p5.y_p5 -= ((float *)box_p5)[3];
d_p5.z_p5 -= ((float *)box_p5)[4];
if (d_p5.x_p5 * d_p5.x_p5 + d_p5.y_p5 * d_p5.y_p5 + d_p5.z_p5 * d_p5.z_p5 < lbl_806D2A20_p5) {
if (clItemBox_IsPickedUp_p5(box_p5) == 1) {
clItemBox_ResetTimer_p5(box_p5);
} else if (clItemBoxResponder_IsCmdSlotFree_p5(responder_p5) == 1) {
float x_p5, y_p5, z_p5;
clItemBoxResponder_CmdGetWorldPos_p5(responder_p5, &x_p5, &y_p5, &z_p5);
clItemBox_TransitionToDebris_p5(box_p5, x_p5, y_p5, z_p5);
}
break;
}
}
}
for (rt_p5.node_p5 = responderEnd_p5->next_p5; rt_p5.node_p5 != responderEnd_p5; ++rt_p5) {
clItemBoxResponder_CmdSlotCountdown_p5(*rt_p5);
}
}
extern "C"void clItemBoxManager_Draw(clItemBoxManager *self_p5)
{
ScopedTimer_p5 timer_p5(0x24);
clItemBoxManager_Draw_Inner(self_p5);
}
extern "C"void clItemBoxManager_Draw_Inner(clItemBoxManager *self_p5)
{
ListNode_p5<void *> *it_p5;
ListNode_p5<void *> *e_p5;
if (self_p5->boxes_p5.size_p5 == 0) {
return;
}
e_p5 = (ListNode_p5<void *> *)&self_p5->boxes_p5.head_p5;
clItemBoxManager_Bind_p5(0);
for (it_p5 = e_p5->next_p5; it_p5 != e_p5; it_p5 = it_p5->next_p5) {
clItemBox_Draw_p5(it_p5->value_p5);
}
clItemBoxManager_UnbindCurrent_p5();
clItemBoxManager_Bind_p5(1);
for (it_p5 = e_p5->next_p5; it_p5 != e_p5; it_p5 = it_p5->next_p5) {
clItemBox_Draw_p5(it_p5->value_p5);
}
clItemBoxManager_UnbindCurrent_p5();
clItemBoxManager_Bind_p5(2);
for (it_p5 = e_p5->next_p5; it_p5 != e_p5; it_p5 = it_p5->next_p5) {
clItemBox_Draw_p5(it_p5->value_p5);
}
clItemBoxManager_UnbindCurrent_p5();
}
extern "C"void clItemBoxManager_RegisterResponder(clItemBoxManager *self_p5, void *responder_p5)
{
self_p5->responders_p5.push_back_p5(responder_p5);
}
extern "C"void clItemBoxManager_UnregisterResponder(clItemBoxManager *self_p5, void *responder_p5)
{
equal_to_p5<void *> equal_p5;
binder2nd_p5<equal_to_p5<void *>, void *> pred_p5(equal_p5, responder_p5);
self_p5->responders_p5.remove_if_p5(pred_p5);
}
#pragma auto_inline reset
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/clItemBoxManager_ListDtors.cpp (0x8005f778) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cats off
#pragma warn_notinlined off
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
extern "C"ItemBoxListIter DoublyLinkedList_EraseRange(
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
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/clItemBoxManager.cpp (0x8005f65c) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cats off
#pragma warn_notinlined off
typedef unsigned long size_t;
void *operator new(size_t size);
void operator delete(void *ptr);
extern "C"{
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
extern const float lbl_806D2A10;
extern const float lbl_806D2A20;
void clItemBox_Dtor(void *box, int flag);
unsigned char clItemBox_Tick(void *box);
void clItemBox_Draw(void *box);
unsigned char clItemBox_IsPickedUp(void *box);
void clItemBox_ResetTimer(void *box);
void clItemBox_TransitionToDebris(void *box, float x, float y, float z);
void *clItemBox_FactoryCreate_p3(void *entry);
unsigned char IsSpawnTableTerminator_p3(void *entry);
float *clItemBoxResponder_GetBoundPosVec3(void *responder);
unsigned char clItemBoxResponder_IsCmdSlotFree(void *responder);
void clItemBoxResponder_CmdGetWorldPos(void *responder, float *x, float *y, float *z);
void clItemBoxResponder_CmdSlotCountdown(void *responder);
void clItemBoxManager_Bind(int index);
void clItemBoxManager_UnbindCurrent(void);
void clItemBoxManager_TeardownAssets(void);
void clItemBoxManager_LoadAssets(void);
void fn_8016CB4C(void);
void fn_8016CBAC(void *table);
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
for (it = boxes_p5.begin_p5(); it != boxes_p5.end_p5(); ++it) {
clItemBox_Dtor(*it, 1);
}
clItemBoxManager_TeardownAssets();
fn_8016CB4C();
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/clItemBox_FactoryCreate.cpp (0x8005f5d8) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
#pragma cats off
#pragma warn_notinlined off
typedef unsigned long size_t;
void *operator new(size_t size);
void operator delete(void *p);
struct ItemBoxSpawnEntry {
float x;
float y;
float z;
unsigned int flags;
};
class clItemBox {
public:
clItemBox(float x, float z);
clItemBox(float x, float y, float z);
private:
unsigned char m_body[0x34];
};
extern "C"clItemBox *clItemBox_FactoryCreate(const ItemBoxSpawnEntry *entry) {
if (entry->flags & 1) {
return new clItemBox(entry->x, entry->z);
}
return new clItemBox(entry->x, entry->y, entry->z);
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

/* ==== game/SpawnTable.c (0x8005f5cc) ==== */
#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus off
#pragma cats off
#pragma warn_notinlined off
#pragma cplusplus off
/* One spawn table row, as ItemBoxSpawnEntry above: flags bit 0 = no height,
 * bit 1 = end of table. */
typedef struct SpawnTableEntry {
float x;
float y;
float z;
unsigned int flags;
} SpawnTableEntry;
unsigned int IsSpawnTableTerminator(SpawnTableEntry *entry) {
return (entry->flags >> 1) & 1;
}
#pragma cplusplus reset
#pragma use_lmw_stmw reset
#pragma exceptions reset

