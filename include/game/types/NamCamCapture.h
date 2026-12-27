#ifndef GAME_TYPES_NAMCAMCAPTURE_H
#define GAME_TYPES_NAMCAMCAPTURE_H

/* The NamCam (cabinet camera) capture: a 0x4B000-byte image buffer and its
 * live/ready flags. All inline; used by the NamCam photo flow
 * (clFlowNamcam.cpp) and the attract-mode camera page (clCSSceneAttract.cpp).
 * The including unit declares CameraAvailable_Get, AllocArray, MemoryManager_Free
 * and the NamCam_* functions first. */
struct NamCamCapture {
    unsigned char active; /* 0x00: the camera is running */
    unsigned char ready;  /* 0x01: tex holds a frame */
    void *tex;            /* 0x04 */

    NamCamCapture() : active(0), ready(0), tex(0) { tex = AllocArray(0x4B000); }
    ~NamCamCapture() {
        MemoryManager_Free(tex);
        if (CameraAvailable_Get()) {
            Stop();
            tex = 0;
        }
    }
    void Stop() {
        if (CameraAvailable_Get() && active) {
            active = 0;
            NamCam_End();
        }
    }
    void Start() {
        if (CameraAvailable_Get()) {
            if (active == 1) {
                Stop();
            }
            active = 1;
            ready = 0;
            NamCam_Init();
        }
    }
    /* Loads the newest camera frame into tex. */
    void Pump() {
        int out[3]; /* THPDecGetInfo writes a 12-byte descriptor. */
        void *handle;

        if (CameraAvailable_Get() != 0) {
            if (active != 0) {
                if (NamCam_GetImageHandle(&handle, 0) == 1) {
                    NamCam_LoadImage(handle, tex, &out);
                    ready = 1;
                }
            }
        }
    }
};

#endif /* GAME_TYPES_NAMCAMCAPTURE_H */
