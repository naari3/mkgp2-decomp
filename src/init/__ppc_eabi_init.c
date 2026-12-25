/* SDK functions as this unit calls them: <dolphin/os.h> pulls libc/stdio.h, which needs MSL's <stdarg.h>, not on this unit's path (checked 12-25). */
extern void __OSPSInit(void);
extern void __OSFPRInit(void);
extern void __OSCacheInit(void);

__declspec(section ".init") asm void __init_hardware(void) {
    nofralloc
    mfmsr r0
    ori r0, r0, 0x2000
    mtmsr r0
    mflr r31
    bl __OSPSInit
    bl __OSFPRInit
    bl __OSCacheInit
    mtlr r31
    blr
}

__declspec(section ".init") asm void __flush_cache(void *dst, unsigned long size) {
    nofralloc
    lis r5, 0xFFFFFFF1@h
    ori r5, r5, 0xFFFFFFF1@l
    and r5, r5, r3
    subf r3, r5, r3
    add r4, r4, r3
loop:
    dcbst 0, r5
    sync
    icbi 0, r5
    addic r5, r5, 8
    addic. r4, r4, -8
    bge loop
    isync
    blr
}

#pragma peephole off

typedef void (*voidfunctionptr)(void);

/* the constructor table that the linker makes; PPCHalt as above (SDK) */
extern voidfunctionptr _ctors[];
extern void PPCHalt(void);

static void __init_cpp(void);

void __init_user(void)
{
    __init_cpp();
}

static void __init_cpp(void)
{
    voidfunctionptr* constructor;

    for (constructor = _ctors; *constructor; constructor++) {
        (*constructor)();
    }
}

void _ExitProcess(void)
{
    PPCHalt();
}
