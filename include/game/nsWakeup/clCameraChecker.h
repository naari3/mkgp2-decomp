#ifndef GAME_NSWAKEUP_CLCAMERACHECKER_H
#define GAME_NSWAKEUP_CLCAMERACHECKER_H
namespace nsWakeup {
struct clCameraChecker : clInterface {
    int countdown; CardStep step; int result,retries,timeout;
    clCameraChecker() : countdown(3000), step(__ptmf_null), result(0) {}
    int Entry() {
        CameraObject *self=this;
        --self->countdown;
        if (StrPcb_IsInErrorState(StrPcb_GetInstance())==1 || self->countdown<0) {
            self->step=PMF_OF_AS(CardStep, &clCameraChecker::DownloadWait);
            self->retries=3; self->timeout=300;
            NamCam_Init();
        }
        return CHECK_BUSY;
    }
    int Skip() { return CHECK_NG; }
    int DownloadWait() {
        CameraObject *self=this;
        if (self->timeout-- < 0) {
            self->step=PMF_OF_AS(CardStep, &clCameraChecker::WaitButton1000); self->result=1;
            ServiceLatchAux97_Set(1); CameraOff_Set(1);
            DebugPrintf(g_cameraCheckTimeoutMsg); ServiceMenuOpen_Set(1);
            return CHECK_ERROR;
        }
        char imageInfo[0x10];
        void *handle;
        if (NamCam_GetImageHandle(&handle,0)==0) return CHECK_BUSY;
        self->timeout=300;
        void *buffer=AllocArray(0x4B000);
        unsigned int loaded=NamCam_LoadImage(handle,buffer,imageInfo)!=0;
        MemoryManager_Free(buffer);
        if (!loaded) {
            DebugPrintf(g_cameraCheckRetryMsg,--self->retries);
            if (self->retries<=0) { self->step=PMF_OF_AS(CardStep, &clCameraChecker::WaitButton1000); return CHECK_BUSY; }
        }
        self->step=PMF_OF_AS(CardStep, &clCameraChecker::Finish); return CHECK_OK;
    }
    int WaitButton1000() {
        CameraObject *self=this;
        if (InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x1000)==1) {
            self->result=2; self->step=PMF_OF_AS(CardStep, &clCameraChecker::WaitButton2400); CameraAvailable_Set(0);
        }
        return CHECK_ERROR;
    }
    int WaitButton2400() {
        CameraObject *self=this;
        if (!InputMgr_GetPlayer(GetInputManager(),0)->IsPressed(0x2400)) return CHECK_ERROR;
        DebugPrintf("wait\n");
        self->result=0; self->step=PMF_OF_AS(CardStep, &clCameraChecker::ShutdownTick); return CHECK_ERROR;
    }
    int ShutdownTick() {
        CameraObject *self=this;
        if (NamCam_TickShutdownCountdown()==0) return self->state;
        self->step=PMF_OF_AS(CardStep, &clCameraChecker::Finish); return CHECK_NG;
    }
    int Finish() {
        CameraObject *self=this; return self->state; }
    virtual ~clCameraChecker();
    virtual unsigned char Ready();
    virtual void Init();
    virtual int Tick();
    virtual void After();
    virtual void Draw();
};
}
inline nsWakeup::clCameraChecker::~clCameraChecker() {}
inline unsigned char nsWakeup::clCameraChecker::Ready() {
    CameraObject *self=this;
 return self->result!=0; }
inline void nsWakeup::clCameraChecker::Init() {
    CameraObject *self=this;

    if (!CameraAvailable_Get()) self->step=PMF_OF_AS(CardStep, &clCameraChecker::Skip);
    else { DebugPrintf("namcam check\n"); self->step=PMF_OF_AS(CardStep, &clCameraChecker::Entry); }
}
inline int nsWakeup::clCameraChecker::Tick() {
    CameraObject *self=this;

    CardFrameTimer timer;
    timer.started=OSGetTick();
    int result=PMF_CALL(self, self->step)();
    unsigned char slow=(float)CardMicroseconds(OSGetTick()-timer.started)/1000000.0f >= 1.0f ? 1 : 0;
    if (slow==1) StrPcb_DrainInputBuffer(StrPcb_GetInstance());
    return result;
}
inline void nsWakeup::clCameraChecker::After() {
 NamCam_End(); }
inline void nsWakeup::clCameraChecker::Draw() {
    CameraObject *self=this;

    switch (self->result) {
    case 1:
        CardDrawCamera(0x0);
        CardDrawCamera(0x40);
        break;
    case 2:
        CardDrawCamera(0x40);
        CardDrawCamera(0x80);
        CardDrawCamera(0xc0);
        break;
    }
    if (self->Ready()==1) CardDrawFrame();
}
extern "C" inline clInterface *CameraChecker_Alloc() {
    return new CameraObject;
}
#endif
