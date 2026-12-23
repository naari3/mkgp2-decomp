#ifndef GAME_CLITEMBOXMANAGER_H
#define GAME_CLITEMBOXMANAGER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void DoublyLinkedList_Init(void *list);
void SoundDriver_GetOrCreate(int arg);
void clItemBoxManager_Draw(void *mgr);
void clItemBoxManager_Update(void *mgr);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLITEMBOXMANAGER_H */
