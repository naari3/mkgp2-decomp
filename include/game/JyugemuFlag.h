#ifndef GAME_JYUGEMUFLAG_H
#define GAME_JYUGEMUFLAG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void Jyugemu_Flag_Render(void *p);
void Jyugemu_Flag_SetKartDriver(void *flag, void *render);
void Jyugemu_Flag_Tick(void *flag);

#ifdef __cplusplus
}
#endif

#endif /* GAME_JYUGEMUFLAG_H */
