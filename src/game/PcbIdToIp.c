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
