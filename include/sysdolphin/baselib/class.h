#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_CLASS_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_CLASS_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct MObjClassView;

#ifdef __cplusplus
extern "C" {
#endif

void hsdInitClassInfo(struct MObjClassView *, struct MObjClassView *, const char *, const char *, unsigned int, unsigned int);
int hsdObjIsDescendantOf(void *obj, void *info);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_CLASS_H */
