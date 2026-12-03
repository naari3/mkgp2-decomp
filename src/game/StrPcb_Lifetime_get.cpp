#include "game/StrPcbLifetimePrivate.h"

extern "C" StrPcb *StrPcb_GetInstance(void)
{
    return g_strPcbInstance;
}

