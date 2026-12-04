/* ---- PcbIdToIpAndModify.c ---- */
/*
 * PcbIdToIpAndModify, 0x80073F6C..0x800740BC.
 */

#include "game/types/PcbIpEntry.h"

#include "game/types/SmallObj.h"

extern const char lbl_80310DE0[]; /* string pool */
extern PcbIpEntry g_pcbIpTable[4];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern unsigned char g_backupAvailable;

void DebugPrintf(const char *fmt, ...);
void MemoryManager_TimedFree(void *p);
int acModifyMyIPaddr(unsigned int ip, unsigned int mask);

#pragma exceptions on

int PcbIdToIpAndModify(int id)
{
    const char *strings = lbl_80310DE0;
    int result;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (id > 4) {
        return 0;
    }
    if (id <= 0) {
        id = g_backupData.cabinet;
    }
    DebugPrintf(strings + 0x4D0, g_pcbIpTable[id - 1].ip);
    result = acModifyMyIPaddr(g_pcbIpTable[id - 1].ip, 0xFFFFFF00);
    DebugPrintf(strings + 0x500, id, result, g_pcbIpTable[id - 1].ip);
    if (result == 0) {
        DebugPrintf(strings + 0x540);
    }
    if (result == -1) {
        DebugPrintf(strings + 0x560);
    }
    if (result == -2) {
        DebugPrintf(strings + 0x58C);
    }
    if (result == -3) {
        DebugPrintf(strings + 0x5E4);
    }
    if (result == -4) {
        DebugPrintf(strings + 0x620);
    }
    if (result == -6) {
        DebugPrintf(strings + 0x64C);
    }
    DebugPrintf(strings + 0x688, result);
    return 1;
}

/* ---- PcbIdToIp.c ---- */
/* PCB id to IP address lookups, 0x800740BC..0x80074190. */

#include "game/types/PcbIpEntry.h"

extern PcbIpEntry g_pcbIpTable[4];
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern unsigned char g_backupAvailable;
extern unsigned int AcSock_InetAddr(unsigned int ip);

static inline int PcbIdToIp_ResolveId(int id)
{
    if (id <= 0) {
        id = g_backupData.cabinet;
    }
    return id;
}

#pragma exceptions on
unsigned int PcbIdToIp_GetCached(int id)
{
    unsigned int ip;

    if (g_backupAvailable == 0) {
        ip = 0;
    } else if (id > 4) {
        ip = 0;
    } else {
        ip = g_pcbIpTable[PcbIdToIp_ResolveId(id) - 1].ip;
    }
    if (ip != 0) {
        return AcSock_InetAddr(ip);
    }
    return 0;
}

const char *PcbIdToIpString(int id)
{
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (id > 4) {
        return 0;
    }
    return g_pcbIpTable[PcbIdToIp_ResolveId(id) - 1].text;
}
