/*
 * A countdown length after BattleContinueScene.cpp; nothing in C reads it yet.
 *
 * All that the target has here is a static initializer that copies another
 * unit's constant into .sbss, with its .ctors entry: a constant initialised
 * from a constant the compiler could not see. Same shape as
 * clMnCardFadeLength.cpp; its own unit for the same reason (the initializer
 * follows the previous unit's header functions, see docs/open_work.md).
 */
extern const int lbl_806DA85C;

/* Nothing in the game reads this copy, so the linker would drop it together
 * with its initializer; the original kept it (probably a constant defined in
 * a header that BattleContinueScene.cpp includes without using it). */
#pragma force_active on
extern const int lbl_806D1AC0 = lbl_806DA85C;
#pragma force_active reset
