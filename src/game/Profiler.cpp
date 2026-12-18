/* Profiler, 0x8002FF08..0x8002FFB8: boot-time counters, and an empty global
 * object whose class has a destructor: the file's static initializer
 * registers it for destruction at exit and the (inline) destructor follows
 * it. Nothing else refers to the object. */
extern "C" {
extern unsigned char g_profilerBuf[0x2004];
extern unsigned short Profiler_bss_806D0FB8[4];
/* Eight bytes; only the first word is ever written. */
unsigned int DeadCounter_Set_ced48_data_806CED48[2] = { 7, 0 };

void DeadCounter_Set_ced48(unsigned int v) {
    DeadCounter_Set_ced48_data_806CED48[0] = v;
}

void Profiler_ResetWriteIndex(void) {
    g_profilerBuf[0] = 0;
}

void DeadCounter_SetIfPositive(int v) {
    if (v <= 0) return;
    Profiler_bss_806D0FB8[0] = (unsigned short)v;
}

void DeadCounters_PostBootReset(void) {
    Profiler_bss_806D0FB8[0] = 0x10;
    g_profilerBuf[0] = 0;
}
}

/* The four functions above have no exception table entry; the initializer
 * and the destructor have one. */
#pragma exceptions on
struct CleanupObject {
    ~CleanupObject() {}
};

CleanupObject Cleanup_DtorMinimal_bss_806D0FB0;
