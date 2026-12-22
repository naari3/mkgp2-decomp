/*
 * fakematch (stand-in function): a unit that includes this had, in the
 * original, an ordinary global function in a file it includes, read before
 * every other function, which the unit did not use and the linker stripped.
 * Which function and which file is not known; only its effect is visible.
 *
 * Under -inline deferred the first function read is generated last, and
 * what the compiler writes at the end of a unit (a destructor thunk, the
 * static initializer) goes into the section of the function generated
 * last. With -sym on that is this file's section, created last and so
 * behind every other header's, which is where the target has them:
 *   HudFlow, HudResultFlow, HudAlternate: the @8@ thunk behind Destroy;
 *   clGame.c: __sinit_clGame_c behind ~teSingleton<clGame>.
 *   resultscene.cpp: __sinit behind ~SpriteHolder.
 * Without it they land at the end of the main file's .text, in front of
 * the header functions.
 *
 * The function has to be global: MWLD strips an unreferenced global
 * function and keeps a static one. So each unit names its own before the
 * include (#define STRIPPED_HEADER_FUNCTION <name>), and the unit's object
 * must keep its .comment section.
 * natural: the real file and function.
 */
#ifndef STRIPPED_HEADER_FUNCTION
#error define STRIPPED_HEADER_FUNCTION before including this file
#endif
void STRIPPED_HEADER_FUNCTION(void) {}
