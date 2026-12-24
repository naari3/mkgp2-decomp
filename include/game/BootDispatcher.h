#ifndef GAME_BOOTDISPATCHER_H
#define GAME_BOOTDISPATCHER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clCallback;

#ifdef __cplusplus
extern "C" {
#endif

void Frame_Begin(void);
void Frame_PostDrawOverlay(void);
void Frame_PostDraw_BackupBuffer(void);
void Frame_SetClearColor(int, int, int, int);
void Frame_UpdatePerFrameState(void);
void Game_Shutdown(void);
unsigned char GetVBlankFlag(void);
int HeapStats_DumpForTag(const char *,int);
unsigned char ServiceEnable_Get(void);
unsigned char ServiceLatch_CheckTriggered(void);
unsigned char ServiceValue_Get(void);
void ServiceValue_Set(int);
struct clCallback *SetActiveCamera(int idx, struct clCallback *hook);
unsigned char VBlankValue_Get(void);
int isJapanese(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_BOOTDISPATCHER_H */
