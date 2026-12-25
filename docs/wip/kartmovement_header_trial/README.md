Superseded 2026-12-25: the unit is done in the tree (docs/thread_tips.md, "Header inline functions: the caller sets the limit").

# KartMovement without the size knob: trial state (12-23, lane 1)

Apply with `git apply docs/wip/kartmovement_header_trial/trial.patch` and copy
`km_speed.h` and `km_curve.h` to `include/game/kartmove/`. The patch builds
the unit with `-inline noauto -sym on` (no global `inline_max_size`) and
drops the unit's entry from `tools/extab_order.json`.

Result: the linked `.text` order and the extab order equal the target with no
declared order, and every function but `KartMovement_PhysicsStep` is
byte-identical. PhysicsStep differs in 8 words: two float registers swapped
in the ground projection (the old ProjectOntoGround, now written in the
body), see below.

What the layout says about the original:

- The helpers are inline functions in four files, generated behind
  PhysicsStep, their only caller (none is expanded there). The extab order
  is that generation order: UpdateSpeedCap, then what it calls
  (LookupFromProgress, EvalCatmullRomInverse, LookupFromSpeed,
  EvalCatmullRom), then Length, PreRotateY, Normalize.
- Under `-sym on` each file has its own `.text`, in the order of the file's
  first generated function. The vector functions (Cross, Length, Normalize,
  ~CarTrivial) must share a file with something generated early, and so do
  the matrix functions: the trial puts them in `game/types/Vec3c.h` (behind
  `KM_VEC_FUNCS`; Vec3c's destructor is generated at SetRotation) and
  `game/kartmove/rotation_private.h` (behind `KM_MTX_FUNCS`; MovementQuat's
  destructor is generated before PhysicsStep). The speed functions and the
  curve functions are two more files, in that order.
- None of them may be expanded into its caller:
  - PhysicsStep's limit falls to 128 by itself (its total), so Length,
    Normalize, TransformPoint, PreRotateY and UpdateSpeedCap are out of
    line already. Cross was 107: written with the accessors VX/VY/VZ it is
    131, same code.
  - Both curve functions must be above 512, or the lookups take them in and
    UpdateSpeedCap takes the lookups in. The weight functions take the keys
    by reference (`CurveHead(p[0], p[1], p[2], u)`) and the head case names
    its `u`: 513 each, same code.
- ApplyYaw: Turn's estimate is about 760, far above 512. The function is
  inside `#pragma push` / `#pragma inline_max_size(10000)` / `#pragma pop`,
  like clEnemyThink.cpp and BootDispatcher.cpp; every other way tried
  (the matrix part or the quaternion part as their own inlines, Turn written
  out) leaves 9 to 30 words of float registers.
- PhysicsStep: ProjectOntoGround (about 300) and ApplyLift (171) cannot be
  inline helpers there, since Cross (131) must stay out of line at the same
  limit. Written in the body, the closest form is the natural one now in the
  patch (Sub, Dot, ProjectScale, ProjectAdd): the z product of the dot and
  the projected copy's x swap f3 and f4, and the negated dot takes f3
  instead of f9. About 1000 shapes of that block were compiled
  (`Vec3c delta(...)` or Set, Sub or a loop or three subtractions, Dot or
  ProjectionDot or written out, the old pre-evaluated z product with and
  without volatile, Scale or ProjectScale, Add or ProjectAdd); none is
  closer than 8 words. tools/helpers/cperm.py on that block and the two
  Project helpers (about 10,000 rewrites) found nothing better either.

## PhysicsStep: what the 8 words are (12-23, fable thread)

Read with `python3 -I tools/mwtrace.py game/kartmove/KartMovement
KartMovement_PhysicsStep --only COLOR,PCODE,VREG`, once on the trial and once
on main (whose marked ProjectOntoGround gives the target's allocation).

- Colouring takes the float registers in falling register number: first the
  fresh ones (f690 and up), then the named temporaries (inline arguments and
  locals, numbered below them). A node gets the lowest volatile register none
  of its coloured neighbours has.
- Trial: the copy's x load is f700 and the dot's z product is f703 (Dot's
  locals are folded into `z + (x + y)`, z first). f703 is coloured first and
  takes f3, f700 takes f4, and the negated dot (a named temporary, coloured
  last) finds f3 free. Target: the x load has f3, the z product f4, and the
  negated dot f9 because f3 to f8 are all in use.
- So the target needs one of two things, and nothing else in the block has
  to change:
  1. the copy's x load is created after the z product (any higher number
     works, also above the whole dot), with the normal still loaded twice; or
  2. the z product is a named temporary that survives. On main it is the
     local `zProduct` of the inline function, numbered just above the
     argument temporaries (zProduct f110, x f109, y f108, z f107, normalY
     f106, normalZ f105, scale f102). Then pos.x must be named too and
     numbered below the product: with a fresh pos.x and a named product,
     pos.x takes f4 and the product f5.
- Why the obvious forms fail:
  - Dot before the copy (a local `scale`, a helper taking the scale and the
    components, a constructor taking both, in either argument order): the
    compiler merges the loads of the normal, 3 instructions fewer. The
    normal is loaded twice only when the copy (direct loads, then stores
    through `this`) comes before a Dot that reads through its reference
    parameters. Direct products after the copy (`delta.x *
    k->supportNormal.x`, Sum3 of three products) are merged as well.
  - A z product kept in an argument or local of a small helper
    (`AddZ(x + y, a.z*b.z)`, `DotD(a, b, MulZ(a, b))`, `float z` declared
    first in Dot): with no store between its definition and its use it is
    folded back, f703 stays fresh, same 8 words (9 with one more elsewhere).
  - `float z = MulZ(delta, normal)` before the copy: stays named but the
    normal's z is loaded once (1309 instructions), with ny/nz loaded ahead of
    delta as well. This is what the `volatile` on main is for.
  - The marked form of main written in the body, with py, pz, ny, nz as
    locals in any order: 11 or 17 words. Locals of PhysicsStep itself are
    numbered f36 to f40, below every inline temporary, so the product is
    coloured last and takes f12.
  - The marked form in a helper that ends at the scale, or at the copy and
    returns the product: not expanded (1288 and 1303 instructions), the
    limit of 128 again.
  - A helper taking the six components, the normal by reference, or all
    three vectors by reference: not expanded either.
- Shapes compiled for this: about 50, the lists are in the thread's scratch
  (`kmv1.py` to `kmv13.py`); the ones above are the informative ones.

Open idea not tried: an order of statements in which a store through a
reference sits between the dot's z product and the rest of the sum for a
reason of its own (for instance the product formed while delta is still being
written), which would keep the product named without a helper.

## PhysicsStep matches with main's two helpers; what is left is how the library functions stay out (12-23, fable thread)

The six named temporaries on main are one inline function's local
(`zProduct`) and its five float arguments, which statements in the body
cannot produce. So the helpers were put back and the limit looked at instead.

How the limit works (CInline_Expand, CInline_InlineFunctionCheck; trace with
`tools/inltrace.py game/kartmove/KartMovement 'INLMAX|INLCHK'`):

- For each function the limit starts at `inline_max_size` and is halved until
  the estimated expanded total is at most `inline_max_total_size` (7000 here).
  PhysicsStep: 512, 256, 128 (total 5188 at 128). From 10000 the steps are
  5000, 2500, 1250, 625, 312, 156.
- The value used is the one in force when the function is expanded. A
  function with dependencies is deferred (DEFERPUSH/DEFERPOP in the trace)
  and expanded after the parser has read the next token, so a
  `#pragma pop` on the line after PhysicsStep is seen first and the pragma
  does nothing for it (ApplyYaw is generated at once, which is why the same
  lines work there). The pop has to come after the next declaration.
- Only functions declared `inline` whose body has been seen are candidates;
  every candidate at or under the limit counts toward the total. A function
  of statement form is expanded only where the call is a statement or an
  initializer of its own.

Tried on top of the trial (ProjectOntoGround and ApplyLift called as on main,
`#pragma inline_max_size(10000)` from before PhysicsStep to after the
following includes):

1. Library functions declared `inline` ahead of PhysicsStep and defined
   behind it (the three definition includes moved): limit 10000, total 5498,
   both helpers expanded, and **every function of the unit is identical and
   in the target's order** (checked function by function against
   build/GNLJ82/asm; only the keys had to be re-placed). What differs is the
   extab order: the library functions are then generated in definition order
   (Cross, Length, Normalize, TransformPoint, PreRotateY, UpdateSpeedCap,
   LookupFromProgress, LookupFromSpeed, the two curve functions), while the
   target has the order of generation on demand (UpdateSpeedCap,
   LookupFromProgress, EvalCatmullRomInverse, LookupFromSpeed,
   EvalCatmullRom, Length, PreRotateY, Normalize).
2. Definitions ahead of PhysicsStep as in the trial: they are candidates,
   the total passes 7000 at 312 and the limit ends at 156, so Length and
   TransformPoint are expanded and the helpers are not (1583 instructions).
3. The library functions as function templates (`template <int N> inline`):
   instances are made when the call is parsed and are candidates like any
   inline function; same result as 2.

So the target needs both at once: the library functions generated on demand
right after PhysicsStep (bodies known by then) and not counted as candidates
while PhysicsStep is expanded with a limit of at least 314. Neither size
(Cross is 107 written plainly) nor templates give that. Not tried: the
library functions without `inline` under `#pragma defer_codegen` (functions
defined in that state are kept back and generated last in, first out), and
by-value class parameters or results (a class with a destructor makes a
function not expandable at all).

Also tried around PhysicsStep in layout 2, with the helpers: `inline_bottom_up
off` (everything inline is expanded, 2298 instructions),
`inline_max_total_size(100000)` (limit 512, the library functions go in,
2323), `inline_depth(1)` (limit 128, 1218). The trial patch's configure.py
hunk no longer applies since 12-24; apply with `--exclude=configure.py` and
change the unit's flags by hand.

Numbers for whoever goes on: PhysicsStep calls Length 13 times and Normalize
10 times, and each call of a candidate counts toward the total, which is why
the limit collapses as soon as they are candidates. Generation on demand
exists only for functions that are `inline` (or auto-inline): a plain or
`static` function is generated where it is defined, so "not inline" does not
explain the target's order either.

The target's order is exactly the reverse of the first references in
PhysicsStep (Normalize, PreRotateY, TransformPoint, Length, Cross,
UpdateSpeedCap in source order), each followed by what it calls. That is
generation on demand of inline functions whose bodies are known, as in the
trial, so in the original the bodies were known and still not candidates
next to two helpers of 314 and 171. With form 1 the same order can be had
only by including the definitions behind PhysicsStep in the order curve,
speed, Cross and Length, the two matrix functions, Normalize, which is an
order table written as includes.

If form 1 is acceptable with an extab order entry, it already removes the
unit-wide `-pragma "inline_max_size(100000)"` and the size tricks on Cross
and the curve functions; the mark on ProjectOntoGround stays as on main.

12-24, tried on top of the above: Length and Normalize as static members of a
class template first named in PhysicsStep (`KmVec<0>::Length`). The members
are instantiated before PhysicsStep is expanded and get the same estimates
(130 and 157), so they are candidates exactly like the plain inline
functions; a template does not delay the body.

What the compiler source says can keep an inline function with a known body
from being expanded (CInline.c, `CInline_InlineFunctionCheck`,
`CInline_CanInline`, `CInline_InlineFunctionExpression`), for whoever goes on:

- the estimate is over the limit. The estimate includes the inline functions
  the callee itself calls, down to the remaining depth, and counts
  expressions before dead code is removed, so a body can cost more than the
  code it leaves;
- the result is a class with a destructor, a parameter is such a class by
  value, or there is `...` (never expandable);
- it is virtual and the call is not qualified (`A::f()`);
- it has control flow (anything but expression statements and one final
  `return`) and the call sits in a conditionally evaluated part of an
  expression, or is the seventeenth such call in one statement, or the
  function returns early and the call is in an `if`/`return`/`switch`
  expression.

None of these fits all thirteen calls of Length by itself; the first one
with a larger body than the code shows is the only one not tested.

## Top-down expansion fits PhysicsStep with the helpers (12-24, fable thread)

`#pragma inline_bottom_up off` selects the compiler's older expansion
(`CInline_Expand`, `CInline_InlineFunctionCheck`): no size estimate at all.
Pass 0 expands every inline call written in the function; pass 1 expands the
calls those bodies brought in if the callee has at most 10 statements, pass 2
at most 7, pass 3 at most 3, and then it stops.

With the two helpers back (ProjectOntoGround, ApplyLift as inline functions,
the form that gives the target's float registers on main) and PhysicsStep
inside `#pragma push` / `#pragma inline_bottom_up off` / `#pragma pop`:

- library functions called directly: everything is expanded (2298
  instructions, as noted above);
- each library function behind one inline wrapper (so it is met in pass 1):
  Normalize, PreRotateY and UpdateSpeedCap stay calls, as in the target;
  Length, TransformPoint and Cross are expanded (1643);
- Length behind two wrappers (pass 2, limit 7), TransformPoint and Cross
  behind three (pass 3, limit 3): 1310 instructions against the target's
  1310, the same calls, and 7 words differ, all of them the float register
  a wrapper's result passes through (two places after a Length call).

`wrappers.txt` here is the block that was put in front of PhysicsStep. So the
measured statement counts are: Length 8 to 10, TransformPoint and Cross 4 to
7, the other three above 10, and the target's picture (two big helpers in,
small library functions out) is what this mode gives when the library is
reached through the game's own inline layer, for example Vec3c methods that
call the C functions, inside inline steps of PhysicsStep. No size knob is
involved.

Open:

- The on-demand functions are expanded with the options in force right after
  PhysicsStep (the front-end options are not saved per function, only the
  back-end ones, `CMach_GetBackEndOptions`), so UpdateSpeedCap is expanded
  top-down too and takes both lookups in (120 instructions against 97). In
  the target the lookups are calls. In this mode a call written in the
  function is left alone only if the callee's body is not known yet or its
  form cannot be expanded there, so either UpdateSpeedCap is expanded under
  other options than PhysicsStep or the lookups are written differently.
- The real nesting: which calls sit at which depth. The wrappers only show
  that a consistent assignment exists.

## Non-inline function templates fit everything at once (12-24, fable thread)

Later the same day, and better than the top-down reading above (which stays
true as a measurement but is not needed): the library functions as function
templates that are **not** declared `inline`.

An instance of such a template is generated on demand, right behind the
function that names it and in the `.text` of the template's own file, exactly
like an inline function; but it is not `inline`, so under `-inline noauto`
it is never a candidate and does not count toward the caller's total.

Tried with Length, Normalize, Cross, TransformPoint and PreRotateY written as
`template <int K> float Car_Vec3LengthT(const Vec3 *v) {...}` and called as
`Car_Vec3LengthT<0>(...)`, the helpers ProjectOntoGround and ApplyLift as
inline functions, and no pragma around PhysicsStep:

- PhysicsStep's limit stays at 512 (total 5505), both helpers are expanded,
  the five library functions are calls: 1310 instructions against 1310, and
  the only differing words are the 25 calls whose symbol now has the
  template's name;
- UpdateSpeedCap keeps both lookups as calls (its estimate is 516, as in the
  first trial).

When and in which order the instances come (measured, and
`CTempl_Instantiate` in CTemplateNew.c, called from the end-of-unit loop in
CParser.c):

- instances of non-inline templates are generated at the end of the unit,
  not behind their first user: function templates in the reverse order of
  the templates' first declarations, and before that the referenced members
  of class template instances, class by class. An instance goes to the
  `.text` of the file that first declared its template;
- an instance that names an inline function still to be generated is kept
  back and comes out after the others (PreRotateY in the trial);
- `inline` templates behave like plain inline functions here: the scan
  before the caller is expanded instantiates them, so the body is known and
  they are candidates again (tried with class template members and with
  function templates behind a template wrapper).

The target's order is PhysicsStep, UpdateSpeedCap with its lookups and curve
functions, then (Cross,) Length, (TransformPoint,) PreRotateY, Normalize,
then ~KartMovement and Init. With the instances at the end of the unit that
needs ~KartMovement and Init to come out after the templates, which is what
happens if they are generated from the end-of-unit class work (an inline
virtual destructor named by the class's table is put on the deferred list
there and the templates are instantiated before that list is emptied). Not
tried yet. The template declarations would be in the order Normalize,
PreRotateY, TransformPoint, Length, Cross, or PreRotateY, TransformPoint,
Normalize, Length, Cross if Normalize is kept back like PreRotateY.

Still to do before this can replace the unit: that order, ~KartMovement and
Init behind the instances, the symbol names, and whether the speed and curve
functions want the same form instead of the 513 estimates.

### Where this leaves the unit (12-24)

The target's order behind PhysicsStep (UpdateSpeedCap and what it calls, then
Length, PreRotateY, Normalize, and only then ~KartMovement and Init) is the
deferred list filled while PhysicsStep's code is written
(`CInline_ObjectAddrRef`: an `inline` function with a known body, pushed at
its first call, popped last in first out). End-of-unit template instances
cannot stand in front of ~KartMovement and Init, and their order would have
to be declared across two files in exactly the order of the first calls, so
the non-inline templates give the right PhysicsStep for the wrong reason.

That list only takes `inline` functions whose bodies are known, so at the
moment PhysicsStep was expanded the library bodies were known, small, and
still left as calls while the two helpers went in. Bottom-up cannot do that
(Cross, 107, is under any limit that lets ProjectOntoGround, 314, in).
Top-down can, when the library calls sit one to three levels below
PhysicsStep, but the functions generated right behind PhysicsStep are then
expanded top-down as well (front-end options are not kept per function), and
UpdateSpeedCap takes its lookups in; RotateByYaw and ApplyYaw also change
when the whole unit is top-down (Multiply is no longer expanded two levels
down). Every other function of the unit is the same in both modes.

Not tried: the whole unit top-down with RotateByYaw and ApplyYaw calling
Multiply directly, and a form of the two lookups that cannot be expanded
where UpdateSpeedCap calls them.

## 12-24 04:30Z (lane 1): the colouring trace of the 8 words

Traced on the trial tree (`MWCC_TRACE`, thread_tips "Reading the colouring
trace"). Only the order of two fresh values is wrong: the projected copy's x
load (f700, created at the copy) is below the dot's z product (f703). 703 is
coloured first and takes f3, 700 gets f4, and the negated dot (temporary
f104, neighbours f0..f8 minus f3, f11, f12) takes f3. With 700 above 703 the
rest follows: 700 f3, 703 f4, f104 f9, the target. The copy's y and z are the
constructor's named temporaries (f106, f105); x is fresh. Tried on the trial
(all 16 lines or worse): the copy written as a loop after or before the dot
(52), `Set` after a default constructor (16), `Vec3c projected =
Vec3c(...)` (377), copy constructor from the Vec3 (53), a `const Vec3 &n`
alias (61), Dot's arguments swapped (20), the dot in a local after the copy
(16), Dot against the copy (61), a helper taking the normal by value with the
scale before or after it (75), the scale as an extra constructor argument
between x and y (53).

## 12-24 06:35Z (lane 1): permuter seeded with inline Dot / ProjectScale / ProjectAdd

cperm (text permuter, -sym on, no inline_max_size pragma) on the ground
projection block and the three inline vector helpers, 3 workers for 120
minutes from 04:33Z: about 43,600 candidates, best score 8 throughout (the
seed's own score). No rewrite of statement order, temporaries, inline
argument order or helper bodies moved the copy's x load (fresh f700) after
the dot's z product (f703). The same shape, a member-by-member copy whose
loads must be created in an order other than x, y, z, is in
clMrrDisp2::CalcCenter (x, z, y member assigns give every register there)
and CarBodyDamage's arm copy; see docs/thread_tips.md, "Reading the
colouring trace", item 7.
