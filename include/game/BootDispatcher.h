#ifndef GAME_BOOTDISPATCHER_H
#define GAME_BOOTDISPATCHER_H

struct clCallback;

void Frame_Begin(void);
void Frame_UpdatePerFrameState(void);
int HeapStats_DumpForTag(const char *,int);
struct clCallback *Frame_SetHook(int idx, struct clCallback *hook);
unsigned char BootDeviceCheck_Get(void);
void DebugLog_LvIdMsg(int lv, int id, const char *msg);
void ServiceMenuOpen_Set(unsigned char value);
void BootDispatcher(unsigned char *serviceMode);
void Frame_PostDrawOverlay(void);
void Frame_PostDraw_BackupBuffer(void);
void Game_Shutdown(void);
unsigned char ServiceButton_Handler(void);
int isEnglishVersion(void);
extern "C" {

void Frame_SetClearColor(int r, int g, int b, int a);
unsigned char CameraAvailable_Get(void);
unsigned char CardRwAvailable_Get(void);
void CardRwAvailable_Set(unsigned char enable);
unsigned char CardRw_IsOn(void);
unsigned char CardRwOff_Get(void);
void CardRwOff_Set(int);
unsigned char CameraOff_Get(void);
void CameraOff_Set(int);

extern unsigned char g_memoryManagerReady;
void *BootStateStruct_Get(void);
unsigned char ServiceMenuOpen_Get(void);
void CameraAvailable_Set(unsigned char enable);

}

#endif /* GAME_BOOTDISPATCHER_H */
