extern void *g_pcbLink;
extern char lbl_8039FCF0[];
extern void MemoryManager_TimedFree(void *);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_ClearStatusBits(void *pcb, int bits);
extern void DebugPrintf(const char *fmt, ...);

static inline void DeletePcbLink(void *p) {
    if (p != 0) {
        if (StrPcb_GetInstance() != 0) {
            StrPcb_ClearStatusBits(StrPcb_GetInstance(), 0xC);
        }
        DebugPrintf(lbl_8039FCF0);
        MemoryManager_TimedFree(p);
    }
}

void PcbLink_Destroy(void) {
    if (g_pcbLink != 0) {
        DeletePcbLink(g_pcbLink);
        g_pcbLink = 0;
    }
}
