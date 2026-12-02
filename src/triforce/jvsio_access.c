#include <triforce/jvsio_private.h>

u8* Jvs_GetNodeCountPtr(void) {
    return &jvsio_bss_8067E2A0.nodeCount;
}

u8* Jvs_GetBaseStatusPtr(void) {
    return &jvsio_bss_80683280.unk12A;
}

JvsRing* Jvs_GetRings(void) {
    return jvsio_bss_80683280.ring;
}

u8* Jvs_GetTxResultPtr(void) {
    return &jvsio_bss_80683280.result;
}

JvsNode* Jvs_GetNodes(void) {
    return jvsio_bss_8067E2A0.node;
}

void* Jvs_GetCmdState(void) {
    return &jvsio_bss_8067E2A0;
}

void* Jvs_GetTxState(void) {
    return &jvsio_bss_80683280;
}
