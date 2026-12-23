#include <triforce/jvsio_private.h>
#include "triforce/jvsio_access.h"

u8* Jvs_GetNodeCountPtr(void) {
    return &g_jvsCmd.nodeCount;
}

u8* Jvs_GetBaseStatusPtr(void) {
    return &g_jvsTx.statusHi;
}

JvsRing* Jvs_GetRings(void) {
    return g_jvsTx.ring;
}

u8* Jvs_GetTxResultPtr(void) {
    return &g_jvsTx.result;
}

JvsNode* Jvs_GetNodes(void) {
    return g_jvsCmd.node;
}

void* Jvs_GetCmdState(void) {
    return &g_jvsCmd;
}

void* Jvs_GetTxState(void) {
    return &g_jvsTx;
}
