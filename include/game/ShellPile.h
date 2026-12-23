#ifndef GAME_SHELLPILE_H
#define GAME_SHELLPILE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ItemObject;
struct ItemWorkCommon;

#ifdef __cplusplus
extern "C" {
#endif

void ShellPile_Spawn(struct ItemObject *, struct ItemWorkCommon *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_SHELLPILE_H */
