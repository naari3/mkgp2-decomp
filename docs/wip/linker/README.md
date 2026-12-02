# Weak __vt__9clCGameKP duplicates under our mwld (lane 1, 2026-12-02)

Two TUs each emit a weak `__vt__2CI`: `a.cpp` a 3-word table (inline dtor
only), `b.cpp` a 13-word one (ten pure virtuals + inline dtor). Compile with
GC/2.6 `-RTTI on`, link with GC/1.3.2 mwldeppc (`-fp hardware -nodefaults
-lcf l.lcf -m __start`), objects `m.o n.o a.o b.o` and then `m.o n.o b.o a.o`.

Result: the copy from the first object wins whatever its size; the other copy
is removed from `.data` (no zero-filled hole, the following objects move up).
Each TU keeps its own local `__RTTI__2CI` record and its base lists. Pure
slots are 0 in the table.

What this means for the target: the original link zero-filled dropped weak
tables (rtti_classes.md, clEzTop / clFlowBtPlease), ours removes them, so every
dropped weak table in the target needs a force_active zero array (FAKEMATCH)
in our tree. A dropped copy in the target is all zero, RTTI word included; a
table with its RTTI word set was the kept copy.
