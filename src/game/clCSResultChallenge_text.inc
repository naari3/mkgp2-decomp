/* Included by clCSResultChallenge.cpp (-sym on). Delete is the first
 * function generated; TextManager's inline constructor (its out-of-line
 * copy is __ct__11TextManagerFv) is generated after the HudResSet constructor that
 * needs it. Both are .text after the main file's: the constructor is
 * defined here, not in types/TextManager.h (TEXTMANAGER_EXTERN_CTOR), so
 * that it lands in this file's section. */
void clCSResultChallenge::Finish() { delete this; }

inline TextManager::TextManager() { TexMgr_Init(this); }
