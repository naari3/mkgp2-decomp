/* Included by RaceHud_80147470_tail.cpp (-sym on). Delete is the first
 * function generated; HText's inline constructor is generated after the
 * HudResSet constructor that needs it. Both are .text after the main file's. */
void clCSResultChallenge::Delete() { delete this; }

inline HText::HText() { TexMgr_Init(this); }
