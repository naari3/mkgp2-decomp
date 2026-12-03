/*
 * Frame per-frame service block @ 0x8002D7DC..0x8002DC7C (4 fns, 1 TU).
 *
 *   0x8002D7DC Frame_UpdatePerFrameState  (size 0x19C)
 *   0x8002D978 Frame_PostDrawOverlay      (size 0xC4)
 *   0x8002DA3C Frame_PostDraw_BackupBuffer (size 0x200)
 *   0x8002DC3C Frame_Begin                (size 0x40)
 *
 * Each fn is its own singleton dtk reversed-extab group; contiguous, so one
 * TU covers all four plus their extab (0x80005740..0x80005780) and
 * extabindex (0x8001F448..0x8001F478) ranges.
 *
 * Compiled with -lang=c++ (Vtable_CallSlot2 / SeqMenuScene precedent): the
 * pre/post-frame hook dispatch is a real virtual call (both __vt__9clCGameKP loads
 * through r12), which the CW 1.3.2 C front end never emits.
 *
 * Built with -Cpp_exceptions on: every function gets its extab from the
 * compiler. Frame_PostDraw_BackupBuffer's cleanup entry comes from a real
 * ScopedTimer local (slot 0x15) whose inline destructor runs at each of the
 * three exits; the entry names the out-of-line copy (the weak one emitted
 * here is dropped at link). With `#pragma exceptions on` instead of the
 * flag, Frame_PostDrawOverlay (the Color4 struct copy) gets no entry.
 */

struct FrameHook {
    virtual void vf08();
    virtual void vf0c(); /* +0x0C: per-frame hook entry */
};

extern "C" {

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

/* 0x14-byte stat block; Frame_PostDrawOverlay prints two of them. */
typedef struct FrameStatBlock {
    u32 w0, w4, w8, wC, w10;
} FrameStatBlock;

/* 0x60-byte I/O snapshot @ .bss:0x80594080, copied from AmSys_GetInfo's
 * result every frame. */
typedef struct FrameIOSnapshot {
    u16 h0, h2, h4, h6;   /* 0x00 */
    u32 w8[2];            /* 0x08 */
    u8 b10, b11;          /* 0x10 */
    u16 h12, h14, h16;    /* 0x12 */
    FrameStatBlock statA; /* 0x18 */
    FrameStatBlock statB; /* 0x2C */
    u32 w40[7];           /* 0x40 */
    u32 w5C;              /* 0x5C */
} FrameIOSnapshot;

typedef struct Color4 {
    u8 r, g, b, a;
} Color4;

/* 0x200 draw context @ .bss:0x806CD140 (fade/clear color at +0x48). */
typedef struct DrawCtx {
    char pad0[0x48];
    Color4 color48; /* 0x48 */
} DrawCtx;

/* Two frame-hook objects @ .sdata:0x806CED28. */
typedef struct FrameHookPair {
    FrameHook *begin; /* +0: called by Frame_Begin */
    FrameHook *post;  /* +4: called by Frame_PostDraw_BackupBuffer */
} FrameHookPair;

extern void *Sci2Card_Singleton_Get(void);
extern void Sci2Card_Tick(void *card);
extern void fn_802554DC(void);
extern FrameIOSnapshot *AmSys_GetInfo(void);
extern u32 OSGetTick(void);
extern void **GetInputManager(void);
extern void InputObj_TickAndDispatch(void **mgr);
extern void *StrPcb_GetInstance(void);
extern void StrPcb_OutputTick(void *pcb);
extern void ClSound_Update(void);
extern void FrameUpdate(void);
extern void ZProbe_SampleAll(void);
extern void CreditMgr_PollInsertAndPlay(int arg);
extern void OverlayText(int, int, int, const char *, ...);
extern void GXDrawDone(void);
extern void HSD_VICopyXFBAsync(int arg);
extern void HSD_VIDrawDoneXFBAll(void);
extern void VIWaitForRetrace(void);
extern void GXInvalidateTexAll(void);
extern void fn_802D47E8(void);
extern void SpriteHandlePool_GC(void);
extern void DebugPrintf(const char *, ...);
extern u32 GXGetTexBufferSize(int w, int h, int fmt, int a, int b);
extern void GXSetTexCopySrc(int x, int y, int w, int h);
extern void GXSetTexCopyDst(int w, int h, int fmt, int a);
extern void GXCopyTex(unsigned char *buf, int arg);
extern void Profiler_RecordFrame(int slot, float ms);
extern void HSD_StartRender(int arg);

extern u8 lbl_806D0F8E;
extern u8 g_serviceEnable;
extern u8 g_serviceValue;
extern u32 *g_bootTimer;
extern FrameIOSnapshot g_bootState;
extern DrawCtx HSD_VIData;
extern FrameHookPair lbl_806CED28;
extern u8 lbl_806CED30;
extern u32 g_frameClearColor;
extern unsigned char g_backupBufferTexture[0x1F748]; /* backup framebuffer */
extern const char lbl_802E950C[]; /* "not aligned" debug string */
extern const char lbl_802E9538[]; /* "too large" debug string */
extern const char lbl_802E9568[]; /* overlay fmt A */
extern const char lbl_802E9578[]; /* overlay fmt B */
extern const float lbl_806D2294;  /* ticks->ms divisor */


/* --- function bodies (.text order = fn address order) --- */

void Frame_UpdatePerFrameState(void) { /* 0x8002D7DC size:0x19C */
    void *card;
    u32 *tickDst;
    u8 doTick;

    card = Sci2Card_Singleton_Get();
    if (card != 0) {
        if (g_serviceEnable == 0) {
            doTick = 0;
        } else if (g_serviceValue == 1) {
            doTick = 0;
        } else {
            doTick = 1;
        }
        if (doTick == 1) {
            Sci2Card_Tick(card);
        }
    }
    fn_802554DC();
    g_bootState = *AmSys_GetInfo();
    tickDst = g_bootTimer;
    *tickDst = OSGetTick();
    {
        void **mgr = GetInputManager();
        if (mgr != 0) {
            InputObj_TickAndDispatch(mgr);
        }
    }
    {
        void *pcb = StrPcb_GetInstance();
        if (pcb != 0) {
            StrPcb_OutputTick(pcb);
        }
    }
    ClSound_Update();
    FrameUpdate();
    CreditMgr_PollInsertAndPlay(0);
}

void Frame_PostDrawOverlay(void) { /* 0x8002D978 size:0xC4 */
    if (lbl_806D0F8E == 1) {
        OverlayText(1, 12, 0x1C, lbl_802E9568, &g_bootState.statA);
        OverlayText(1, 12, 0x1D, lbl_802E9578, &g_bootState.statB);
    }
    GXDrawDone();
    ZProbe_SampleAll();
    {
        u32 v = g_frameClearColor;
        HSD_VIData.color48 = *(Color4 *)&v;
    }
    HSD_VICopyXFBAsync(0);
    HSD_VIDrawDoneXFBAll();
    VIWaitForRetrace();
    GXInvalidateTexAll();
}

/* The profiler scope timer (slot 0x15): its inline destructor runs at each
 * exit and the cleanup entry names the out-of-line copy. */
class ScopedTimer {
public:
    ScopedTimer(int id) { slot = id; start = OSGetTick(); }
    ~ScopedTimer() {
        Profiler_RecordFrame(slot,
            (float)(((OSGetTick() - start) * 8) /
                ((*(u32 *)0x800000F8 / 4) / 125000)) / lbl_806D2294);
    }
private:
    u32 start;
    int slot;
};

void Frame_PostDraw_BackupBuffer(void) { /* 0x8002DA3C size:0x200 */
    FrameHook *hook;

    fn_802D47E8();
    SpriteHandlePool_GC();
    hook = lbl_806CED28.post;
    if (hook != 0) {
        hook->vf0c();
    }
    if (lbl_806CED30 == 1) {
        ScopedTimer tm(0x15);
        if (((u32)g_backupBufferTexture & 0x1F) != 0) {
            DebugPrintf(lbl_802E950C);
            return;
        } else if (GXGetTexBufferSize(0x280, 0x1E0, 4, 0, 0) > 0x96000) {
            DebugPrintf(lbl_802E9538);
            return;
        } else {
            GXSetTexCopySrc(0, 0, 0x280, 0x1E0);
            GXSetTexCopyDst(0x280, 0x1E0, 4, 0);
            GXCopyTex(g_backupBufferTexture, 0);
        }
    }
}

void Frame_Begin(void) { /* 0x8002DC3C size:0x40 */
    FrameHook *hook;

    hook = lbl_806CED28.begin;
    if (hook != 0) {
        hook->vf0c();
    }
    HSD_StartRender(0);
}

} /* extern "C" */
