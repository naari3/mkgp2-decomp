# The game uses the real Metrowerks MSL C++ library (2026-11-09)

Found by the n3 structure thread while working on `game/fn_801DEF94.cpp`.

## What

main.dol contains the MSL C++ error strings (`deque::push_front length error`,
`cdeque::reserve length error`, `vector::insert length error`, ...).  The
containers in the game are not hand-written: they are `std::deque`,
`Metrowerks::cdeque`, `std::vector`, `std::length_error` ... from MSL C++
(`__MSL_CPP__ 0x7200`), the library shipped with CodeWarrior for GameCube 2.5
(the 2.7 release has byte-identical headers).

Compiling the genuine headers with GC/2.6 reproduces the target code exactly.
Checked on the waypoint queue (`std::deque<{int,int}>`, 0x801E2BD0..0x801E5A18):
every function is identical except for the names of the callees, including
seven functions that had been stuck at 71-99.8% as hand-written C++
(fn_801E2FD4, fn_801E32C8, fn_801E35FC, fn_801E36A8, fn_801E435C,
fn_801E4AF4, fn_801E5454).

| address | MSL function |
| --- | --- |
| dtor_801E2BD0 | `std::deque<T>::~deque` |
| fn_801E2C40 / 2DF0 / 2F28 / 2FD4 | `deque::tear_down` / `clear` / `pop_front` / `push_front` |
| dtor_801E3200 | `Metrowerks::cdeque<T*>::~cdeque` |
| fn_801E3260 | `deque::deque(size_type)` (the `T()` temp is the 8-byte .sbss object at 0x806D1904) |
| fn_801E32C8 / 35FC / 36A8 / 3848 / 3A4C | `grow_buf_front` / `make_iterator` / `destroy` / `init` / `init_buf` |
| fn_801E40C0 / 40E8 / 411C / 435C | `cdeque<const void*>::operator[]` / `pop_front` / `reserve` / `resize` |
| fn_801E4504 / 4524 | `cdeque<T*>::reserve` / `resize` |
| fn_801E4544 / 4824 / 4AF4 / 5454 / 5724 / 5A00 | `cdeque<const void*>::do_assign` / `erase` / `insert` / `push_back` / `push_front` / `max_size` |
| lbl_806DA360 | `deque<T>::default_bufsize_s` |
| ClStrPcb_Dtor / ClStrPcb_Mid_Dtor / __dt__Q23std9exceptionFv | `std::length_error` / `logic_error` / `exception` destructors |
| SharedPtr_Init / dtor_80038E30 | `std::_RefCountedPtr<char, _Array<char>>` ctor / dtor |
| FUN_8003b120 / MemoryManager_Free / Alloc / MemoryManager_TimedFree | `operator new[]` / `delete[]` / `new` / `delete` |

### std::list and std::vector (same day)

| address | MSL function |
| --- | --- |
| DoublyLinkedList_Init | `std::__list_deleter<const void*>::__list_deleter()` |
| DoublyLinkedList_PushBefore | `__list_deleter<const void*>::insert(iterator, const T&)` (what `push_back` calls) |
| fn_8012215C | `__list_deleter<const void*>::erase(iterator)` |
| PtrVec_InsertFill | `std::__vector_pod<unsigned long>::insert(pointer, size_type, const T&)` (every `vector<T*>::push_back`) |
| PtrVec_At | `__vector_pod<unsigned long>::at(size_type)` |
| __dt__Q23std12out_of_rangeFv | `std::out_of_range::~out_of_range` |
| dtor_80145F9C | `std::vector<FadeObj*>::~vector` |
| fn_801C1964 / 1AA8 / 1BD8, dtor_801C1B78 / 1CE8 | `__vector_imp<KeyGroup,...,0>::init` / `at`, `__vector_deleter::clear` / dtor, `vector<KeyGroup>` dtor |
| Bitset_Dtor / TestBit / SetBit / Init / MaxSize (car.cpp) | `std::vector<bool>` dtor / `test_bit` / `set` / `init(n, const bool&)` / `max_size` |
| StlList_RemoveByValueField / EraseRange / InsertBefore / InitEmpty (car.cpp) | `__list_imp<const void*>::remove_if<binder2nd<equal_to<const void*>>>` / `__list_deleter<const void*>::erase(first, last)` / `insert` / ctor |

Matched with the real headers after long hand sweeps had failed:

- `it = list.erase(it)` loops (clMnTaskManager_Draw (now `clMnTaskManager::Draw`), Draw__14clCTaskManagerFv, about 300 hand-written
  forms tried): the list<void const*> iterator is converted back to the
  list<T*> iterator, which is where the extra stack copies come from.
- `std::vector<KeyGroup> groups(5)` + `for (int i = 0; i < groups.size(); i++)
  groups.at(i) = table[i];` (fn_801BF644).  `T()` for a POD is copied from a
  zero .bss/.sbss object (`NameEntry_ctor_bss_806792B8`), and the `int` index is what moves
  the `mr r4, r30` copy into the loop test.
- A ctor that `push_back`s panels into a `std::list` (clFlowGpPlease_Init):
  the hand-written `End()` sentinel caused an r0/r7 exchange; with the real
  list and the natural `table[i]`, `118 + i * 202` loop it matches.

Rule of thumb: once the container is real, write the user code in the most
ordinary way (`int i`, `operator[]`, `push_back`); the odd pointer/offset
loops in our sources were compensating for the hand-written container.

## Getting the headers

The headers are Metrowerks copyright and are **not** in the repository.

    python3 tools/fetch_msl.py        # archive.org -> build/msl_cw25/

A unit that uses them adds `*cflags_msl_cpp` (and normally `-rostr`,
`-Cpp_exceptions on`) to its `extra_cflags` in configure.py.  Whether main may
depend on the fetched headers is being decided by naari3; until then use them
as a reference and for local experiments only.

## Rules learned

- Inlining inside template members depends on what was instantiated before:
  `deque::push_front` is 0x22C bytes (target) only when `cdeque::operator[]`
  was already instantiated (a `front()` call earlier in the TU); otherwise it
  is 0x294 with a live catch block.  Reproduce the uses of the original TU in
  their order (the natural order `clear, push_front, pop_front, size, front,
  ~T, T(1)` gives all target sizes).
- Include `<deque>` after the existing code of a unit: the header consumes
  `@N` numbers, so including it at the top shifts every number-based rename in
  `tools/extab_user_renames.json`.
- A unit can own a single instantiated function: put never-referenced users in
  it, rename the instantiation to the `fn_` name and let the linker strip the
  rest (weak copies renamed to names that have a strong definition elsewhere
  are dropped).  Literal strings are referenced with `"@N": "extern:lbl_X"`.
- `extab_padding` is consumed per padding slot across the whole object; with
  many template functions use a long repeat (`b"\x02\x55" * 40`).
- The MSL headers are not UTF-8; `fetch_msl.py` replaces the few non-ASCII
  comment bytes so sjiswrap accepts them.
- Resolved 2026-12-01 (game/clEnemyHitPosture.cpp, the M8 merge of the 15
  units 0x801DE848..0x801E5A84; Matching, 118 functions): in the target
  every weak function (deque<DriveStep> members, the eleven SteerPtr
  destructors, the cdeque members) sits after all normal functions of the
  TU, grouped in an order that is not the order the original compiler
  generated them in. The target's own extab proves it: the SteerPtr
  destructors' extab entries follow SteeringMgr_Init's (generated right
  after their first user, as ours are), while their code follows the deque
  members. So no source arrangement reproduces the .text order, and MWCC
  2.6 has no per-member explicit instantiation (`template X<T>::~X();` is
  "illegal explicit template instantiation"; a class instantiation puts
  every member in the first pass). The unit therefore uses a marked
  fakematch post-process, `tools/reorder_text.py` (removed 12-27: no unit needs reordering after compiling, 077e71947): it moves whole functions
  of the compiled object into the order declared in `tools/text_order.json` (removed 12-27: no unit needs reordering after compiling, 077e71947)
  (bytes of every function untouched; relocations, symbol values and
  unrelocated cross-function branches remapped). It runs from
  `tools/postprocess_extab_user.py` before `reorder_extab.py`.
  Superseded 2026-12-02: the order is natural under `-sym on`. That
  option gives every source file its own .text section (the unit's own file
  first, then each header in the order its first function is generated), so
  the weak functions are generated in the extab order yet land in their
  header's section: this file, `<deque>`, `game/SteerPtr.h` (SteerPtr moved
  there), `<cdeque>`; `__sinit` follows the last generated function. The
  text_order entry is gone.
  Other things this unit needed:
  - `SteerPtr` (a stand-in for MSL `auto_ptr`) with an in-class `throw()`
    destructor; an out-of-class one makes the manager destructor 0x2D0
    instead of 0x2CC.
  - The fifteen tuning floats in .sbss are `extern const float x = <sdata2
    value>;` (dynamic initialisation in `__sinit`). As plain `float` the
    scheduler keeps their loads below byte stores (they may alias), and four
    functions differ by a swapped load.
  - std RTTI records, their base lists and name strings live in another TU:
    `"extern:"` renames (`exception_RTTI_806CED60/68/70`, `lbl_803F56D0/DC`,
    `lbl_802E9898..98D0`), plus `"#preserve_comment"` because globalising
    them reorders the ELF symbols (without it MWLD read the wrong alignment
    from `.comment` and the linked extabindex gained 4 bytes).
  - Weak copies that only their own extabindex entry references
    (`cdeque<const void *>::~cdeque`, `swap`, `_MSLstring::~_MSLstring`) are
    dead-stripped by MWLD; list them last in `tools/extab_order.json`.
  - The rename table, extab order and text order were generated from the
    compiled object and the DOL (by position per section, sdata2 literals by
    value); the script is kept in docs/wip/clEnemyHitPosture/genmap.py.

### Card flow keyboard storage and linker attributes

In `game/clFlowCard_Update (now `clFlowCard::Update`).cpp`, the keyboard owns five key groups. Under GC/2.6,
using the MSL vector storage as the base gives its destructor one allocation
check. Deriving from the public vector adds another null check. Defining the
wrapper destructor out of class after the four panel owners, with
`-inline deferred,noauto` and local `auto_inline on`, retains the 88-byte
destructor between the key-group destructor and the choice-panel owner.

Globalizing the card flow's local data symbols changes ELF symbol indexes.
MWLD reads eight bytes of linker attributes per symbol from `.comment`.
The `#preserve_comment` option in `tools/extab_user_renames.json` moves the
original attributes with their symbols before applying force-active or
external ownership changes. Without it the linked DOL grows by 32 bytes.

## Where else to look

Any near miss around an error string from MSL, or with hand-written
`Ring` / `Vector` / `SharedPtr` / `length_error` helpers: clMnTaskManager_Draw (now `clMnTaskManager::Draw`)
(iterator temps), fn_801BF644 / NameEntry_Update (`vector::at`), WarpZoneVector,
the list code in clItemBoxManager.  Compile the real header with the element
size of the target and compare (see the mangled-name mapping above).

## Revision differences

The fetched headers are CodeWarrior for GameCube 2.5's; the game was built
with the GC 2.6 compiler and its MSL is a slightly later revision that is not
available. Where real MSL code matches the image except for a line of the
library itself, that line goes into `REVISION_FIXES` in `tools/fetch_msl.py`
(file, anchor, old text, new text, and a comment naming the unit that shows
it). The fetch applies the list, and so does every `configure.py` run, in
place under `build/msl_cw25` (never committed).

- `<vector>`, `__vector_imp<T, Allocator, false>::insert(iterator, size_type,
  const value_type&)`: the grow branch computes the new capacity from
  `capacity()`, not `base::cap()`. With `cap()` the compiler loads the
  capacity a second time after the temporary `__vector_deleter` is set up;
  the image keeps the value loaded for the `size_ + n <= capacity()` test
  (insert at 0x800A9D84 is 0x700 bytes, 0x704 with the 2.5 text). Shown by
  `std::vector<WarpZone>` in game/WarpDashMgr.cpp; reserve, clear, the
  deleter's destructor, fill_n, both copy_backward functions and the vector
  destructor of that unit match the 2.5 text as it is. The same line in the
  range insert below it is left alone: nothing in the image shows it yet.
