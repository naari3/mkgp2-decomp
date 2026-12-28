#ifndef GAME_DEBUGCARDNAMES_H
#define GAME_DEBUGCARDNAMES_H
/* What the debug menus that write a made-up card list: clMiyoshi's
 * (clMiyoshiCardCreate.cpp) and the card page of the test menu
 * (CardCreate_Page.cpp). Each has its own copy of the tables. BootDispatcher.cpp
 * uses none of them, and only the strings of more than eight characters are
 * left of its copy. The header's name is ours. */
static const char *sDebugCard50ccNames[3] = { "Non", "50cc", "50cc URA" };
static const char *sDebugCard100ccNames[3] = { "Non", "100cc", "100cc URA" };
static const char *sDebugCard150ccNames[3] = { "Non", "150cc", "150cc URA" };
static const char *sDebugCardUsedNames[2] = { "50", "1" };
static const char *sDebugCardGoldNames[2] = { "take RANDOM", "take GOLD" };
static const char *sDebugCardLocTestNames[2] = { "MASTER", "LOCATION TEST" };
static const char *sDebugCardCharacterNames[13] = {
    "MARIO", "LUIGI", "WARIO", "PEACH", "BOWSER", "TOAD", "DONKEY KONG", "YOSHI",
    "PAC-MAN", "Ms.PAC-MAN", "BLINKY", "WALUIGI", "MAMETCH",
};
static const char *sDebugCardItemNames[2] = { "Take Standard", "Take All" };
/* The wins to choose from. */
static int sDebugCardWins[16] = {
    0, 4, 9, 14, 19, 24, 29, 34, 39, 44, 49, 59, 69, 79, 89, 99,
};
#endif
