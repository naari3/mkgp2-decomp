#ifndef GAME_TYPES_CLFLOWNAMCAM_H
#define GAME_TYPES_CLFLOWNAMCAM_H

#include "game/types/clFlowProcess.h"

struct Sprite
;struct NamCamCapture;

/* Photo frames: frame 0 is the character's, 1 to 10 come with coin mileage. */
enum { NAMCAM_FRAMES = 0xB };

/* The NamCam photo and frame step of the game flow (clFlowNamcam.cpp). */
class clFlowNamcam : public clFlowProcess {
public:
    /* 0x04 */ int selection;
    /* 0x08 */ int count;        /* counts the open wig frames from whatever it held; never read */
    /* 0x0C */ unsigned char complete;
    /* 0x0D */ unsigned char available[NAMCAM_FRAMES];
    /* 0x18 */ unsigned char skip;
    /* 0x19 */ unsigned char captured;
    /* 0x1A */ unsigned char pad_0x1a[2];
    /* 0x1C */ int counter;
    /* 0x20 */ int message;      /* which of messages[] is shown */
    /* 0x24 */ int ticks;
    /* 0x28 */ int syncWait;
    /* 0x2C */ int next;
    /* 0x30 */ Sprite *background;
    /* 0x34 */ Sprite *frameCursor;  /* the box over the chosen frame icon */
    /* 0x38 */ Sprite *arrowLeft;  /* SPR_ANI_NAMCAMSHOT_LCURSOL and RCURSOL */
    /* 0x3C */ Sprite *arrowRight;
    /* 0x40 */ Sprite *messages[2]; /* two messages shown in turn */
    /* 0x48 */ Sprite *countdownL;   /* the photo countdown, from frame 360 */
    /* 0x4C */ Sprite *countdownR;
    /* 0x50 */ Sprite *icons[NAMCAM_FRAMES];
    /* 0x7C */ Sprite *labels[NAMCAM_FRAMES];
    /* 0xA8 */ Sprite *prompt;
    /* 0xAC */ NamCamCapture *namcam;

    clFlowNamcam();
    int Confirm();
    virtual ~clFlowNamcam();
    virtual int Update();
    virtual void Draw();
};

#endif
