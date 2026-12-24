# KartPreview.cpp: the eight preview layers as std::list (trial, 12-24)

`trial.patch` (against main at 0044c428f) turns the hand-written
`ListBase` / `ListMid` / `PreviewList` / `CIter` view in
src/game/KartPreview.cpp into `std::list<clCSModel *>` and makes the unit an
MSL unit. With it main.dol differs in 20 bytes only, all inside
`PreviewModel_RenderLayer` (0x8013D9C8..0x8013D9DC): two instructions in
the other order. Everything else, section sizes included, is identical.
Not landed; the view stays on main until that function is solved.

## What the trial shows

- `__dt__11PreviewListFv` and `__ct__11PreviewListFv` are not members of a
  class of the game: they are `std::list<clCSModel *>::~list()` and the
  list's default constructor, byte for byte (30 and 12 instructions). So
  "PreviewList" is the library list itself, not a class derived from it (a
  derived class gives a destructor with four nested null checks, the
  target has three).
- The constructor is last in the unit because it is the compiler's own
  default-constructor function for the array (`lists[8]`), an implicit
  function, which lands in the `.text` current at the end of the unit.
- The destructor is in the file's own `.text`, in front of
  `PreviewModel_RenderLayer`. A template member is generated right after
  the function that first names it, and under `-inline deferred` the last
  defined function is generated first. With `PreviewLists`' constructor and
  destructor written in the class body the list destructor comes out behind
  `PreviewModel_FreeLists` (the first generated function that names it).
  It comes out in front of RenderLayer when `PreviewLists::PreviewLists()`
  and `PreviewLists::~PreviewLists()` are **ordinary functions defined
  after RenderLayer**: they are generated first, the list destructor
  follows the holder's destructor, the two are expanded into InitLists and
  FreeLists by `-inline auto`, and **the linker removes their own unused
  copies** (checked: section sizes equal, no trace in main.dol). A
  `static` helper defined there does the same but stays in the image; an
  `inline` definition is never generated, so it moves nothing.
  This is a second way a function can shape a unit and leave no code
  behind (compare the `STRIPPED_HEADER_FUNCTION` stand-ins).
- `PreviewModel_RenderAll` matches with the plain form
  `RenderRange(l.begin(), l.end()); l.clear();` inside the loop.

## What is left: PreviewModel_RenderLayer

Target, after the draw loop: `stw r30,0x10(r1)` (the end iterator into the
argument slot) comes first and `lwz r0,4(r30)` (the first node, read
through the end node) comes after `addi r5`. Every form with the real
iterator type gives the load first and the store behind `addi r5`. The
hand-written view matches because its iterator has a constructor from a
node pointer, so both arguments are temporaries built in place, right to
left: `l.erase(iterator(e->next), iterator(e))`. The library iterator's
constructor from a node is private.

In the target the end node is computed once (`addi r30,r31,4`, before the
first node is read), used as the loop bound and reused for the erase;
RenderAll's copy computes it twice. So RenderLayer was written differently
from RenderAll's body.

Forms tried for the body (inside an inline helper taking `ModelList &l`,
which gives the right registers; written directly in the function the list
and the end node swap r30/r31):

| form | result |
| --- | --- |
| `RenderRange(l.begin(), l.end()); l.clear();` | 49 instructions (end node computed twice) |
| `e = l.end(); RenderRange(l.begin(), e); l.erase(l.begin(), e);` | 48; first node read before `addi`, and from the list at the erase |
| `e = l.end(); RenderRange(++iterator(e), e); l.erase(++iterator(e), e);` (in the patch) | 48; only the two instructions above |
| same with `l.erase(l.begin(), e)`, `l.erase(++iterator(e), iterator(e))`, `iterator b = e; l.erase(++b, e)`, `l.erase(++l.end(), e)`, a `Next(e)` helper, an `EraseTo(l, e)` helper (by value, by reference) | same two instructions |
| `l.clear()` or `l.erase(X, l.end())` after a named `e` | 49 (end node computed again) |
| a named `const_iterator b = l.begin()` | slot order of the two iterator copies flips |
| a `for` loop written in place instead of RenderRange | 44 or 45 (iterators stay in registers) |

Open question: which expression of the library's public interface builds
the first-node argument in place (after the end argument) instead of ahead
of the call.

## Applying

`git apply --exclude=configure.py trial.patch`, then make the unit an MSL
unit by hand in configure.py (`MslObject(...)` and `*cflags_msl_cpp` at the
end of its flags), reconfigure, build. The patch carries the unit's block
of tools/extab_user_renames.json.
