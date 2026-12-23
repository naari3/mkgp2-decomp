/*
 * The message fade length of clMnCardRenew (CardCreditFlow.cpp), read there
 * across stores.
 *
 * All that the target has here is a static initializer that copies another
 * unit's constant into .sbss, with its .ctors entry: a constant initialised
 * from a constant the compiler could not see. Same shape as
 * clMnCardFadeLength.cpp; its own unit for the same reason (the initializer
 * follows the previous unit's header functions, see docs/open_work.md).
 */
extern const int g_mnFadeFrames;

extern const int g_cardRenewFadeLength = g_mnFadeFrames;
