/*
 * The countdown length of the continue scene (ContinueScene.cpp,
 * ContinueSceneTick.cpp read it + 1).
 *
 * All that the target has here is a static initializer that copies another
 * unit's constant into .sbss, with its .ctors entry: a constant initialised
 * from a constant the compiler could not see. Same shape as
 * clMnCardFadeLength.cpp; its own unit for the same reason (the initializer
 * follows the previous unit's header functions, see docs/open_work.md).
 */
extern const int lbl_806DA85C;

extern const int g_continueTimerStart = lbl_806DA85C;
