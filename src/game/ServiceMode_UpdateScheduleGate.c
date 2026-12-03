#include "game/types/OSCalendarTime.h"



#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern unsigned char g_scheduleGateReload;
extern unsigned char g_scheduleGateValue;
extern unsigned char PcbSync_AlwaysZero_Stub(void);
extern unsigned char ServiceValue_Get(void);
extern void ServiceValue_Set(int);
extern unsigned char ServiceEnable_Get(void);
extern long long OSGetTime(void);
extern void OSTicksToCalendarTime(long long ticks, OSCalendarTime *td);

static inline int in_window(OSCalendarTime *time) {
    int now = time->hour * 60 + time->min;
    int start;
    int day = time->wday;

    start = g_backupData.schedule[day].hour * 60 + g_backupData.schedule[day].minute;
    if (g_backupData.schedule[day].hour != 0 && start - 10 <= now && now <= start + 10) {
        return 1;
    }
    if (time->hour != 0) {
        return 0;
    }
    day -= 1;
    if (day == -1) {
        day = 6;
    }
    if (g_backupData.schedule[day].hour != 0) {
        start = g_backupData.schedule[day].hour * 60 + g_backupData.schedule[day].minute;
        now += 0x5A0;
        if (start - 10 <= now && now <= start + 10) {
            return 1;
        }
    }
    return 0;
}

void ServiceMode_UpdateScheduleGate(void) {
    OSCalendarTime time;

    if (PcbSync_AlwaysZero_Stub() || g_scheduleGateReload != 0) {
        g_scheduleGateValue = ServiceValue_Get();
        g_scheduleGateReload = 0;
    }
    if (ServiceEnable_Get() && g_scheduleGateValue != 1) {
        OSTicksToCalendarTime(OSGetTime(), &time);
        ServiceValue_Set(in_window(&time));
    }
}
