#ifndef GAME_BOOTDISPATCHER_H
#define GAME_BOOTDISPATCHER_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clCallback;

extern "C" {

void BootDispatcher(unsigned char *serviceMode);
void Frame_Begin(void);
void Frame_PostDrawOverlay(void);
void Frame_PostDraw_BackupBuffer(void);
void Frame_SetClearColor(int r, int g, int b, int a);
void Frame_UpdatePerFrameState(void);
void Game_Shutdown(void);
unsigned char CameraAvailable_Get(void);
int HeapStats_DumpForTag(const char *,int);
unsigned char CardRwAvailable_Get(void);
void CardRwAvailable_Set(unsigned char enable);
unsigned char CardRw_IsOn(void);
unsigned char CardRwOff_Get(void);
void CardRwOff_Set(int);
struct clCallback *Frame_SetHook(int idx, struct clCallback *hook);
unsigned char CameraOff_Get(void);
void CameraOff_Set(int);
int isEnglishVersion(void);
unsigned char ServiceButton_Handler(void);
unsigned char BootDeviceCheck_Get(void);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
extern unsigned char g_memoryManagerReady;
void *BootStateStruct_Get(void);
void DebugLog_LvIdMsg(int lv, int id, const char *msg);
unsigned char ServiceMenuOpen_Get(void);
void ServiceMenuOpen_Set(unsigned char value);
void CameraAvailable_Set(unsigned char enable);

}

#endif /* GAME_BOOTDISPATCHER_H */
