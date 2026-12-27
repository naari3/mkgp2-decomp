#ifndef GAME_BOOTDISPATCHER_H
#define GAME_BOOTDISPATCHER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


struct clCallback;

#ifdef __cplusplus
extern "C" {
#endif

void BootDispatcher(unsigned char *serviceMode);
void Frame_Begin(void);
void Frame_PostDrawOverlay(void);
void Frame_PostDraw_BackupBuffer(void);
#ifndef BOOTDISPATCHER_OWNER /* the callers' view; BootDispatcher.cpp defines it differently */
void Frame_SetClearColor(int r, int g, int b, int a);
#endif
void Frame_UpdatePerFrameState(void);
void Game_Shutdown(void);
unsigned char GetVBlankFlag(void);
#ifndef BOOTDISPATCHER_OWNER /* the callers' view; BootDispatcher.cpp defines it differently */
int HeapStats_DumpForTag(const char *,int);
#endif
unsigned char ServiceEnable_Get(void);
void ServiceEnable_Set(unsigned char enable);
#ifndef BOOTDISPATCHER_OWNER /* the callers' view; BootDispatcher.cpp defines it differently */
unsigned char ServiceLatch_CheckTriggered(void);
#endif
unsigned char ServiceValue_Get(void);
void ServiceValue_Set(int);
struct clCallback *SetActiveCamera(int idx, struct clCallback *hook);
unsigned char VBlankValue_Get(void);
void VBlankValue_Set(int);
int isEnglishVersion(void);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern float g_flashUpAngle;
extern signed char g_flashUpAngleInit;
extern unsigned char g_memoryManagerReady;
#ifdef __cplusplus
}
#endif

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void *BootStateStruct_Get(void);
void DebugLog_LvIdMsg(int lv, int id, const char *msg);
unsigned char ServiceButtonExtra_Get(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_BOOTDISPATCHER_H */
