#ifndef GAME_COBJLINEBUFFER_H
#define GAME_COBJLINEBUFFER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct ProjParams;

#ifdef __cplusplus
extern "C" {
#endif

struct ProjParams *CObj_GetLineBufferPtr(void *);
int Object_SetByte10_Return1(void *, int);

#ifdef __cplusplus
}
#endif

#endif /* GAME_COBJLINEBUFFER_H */
