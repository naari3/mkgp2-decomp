#ifndef GAME_TYPES_CLBUTTONLAMP_H
#define GAME_TYPES_CLBUTTONLAMP_H

/*
 * clButtonLamp (its constructor prints "clButtonLamp _ct"): the two cabinet
 * button lamps, a singleton behind PcbLink_GetInstance
 * (game/PcbLink_GetInstance.cpp). Each frame StatusOutput_Update
 * (game/StatusOutput_Update.c) turns mode[] into on/off states and sends
 * them to the PCB through StrPcb_SetStatusBits / StrPcb_ClearStatusBits.
 * 0x14 bytes.
 *
 * The card, continue and menu screens drive lamp 0 (on while waiting for
 * the player, flickering while a prompt counts down); KartChoiceFinish and
 * the rumble code also set lamp 1.
 *
 * CLBUTTONLAMP_CTOR: the inline constructor, for the unit that declares
 * DebugPrintf and the "clButtonLamp _ct\n" string lbl_8039FD04.
 */

/* mode[] values */
enum {
    LAMP_OFF = 0,
    LAMP_ON = 1,
    LAMP_BLINK_SLOW = 2,  /* toggles every 10 frames */
    LAMP_BLINK_FAST = 3,  /* toggles every 4 frames */
    LAMP_FLICKER = 4      /* toggles every frame */
};

struct clButtonLamp {
    unsigned char enabled;  /* StatusOutput_Update does nothing while 0 */
    int frame;              /* 0..59 */
    int mode[2];            /* per lamp, LAMP_* */
    bool out[2];            /* the state last sent */
    unsigned char status;   /* passed with the set bits */

    /* Setters: the callers that matched through a setter need it (a direct
     * store allocates registers differently). */
    void SetEnabled(unsigned char v) { enabled = v; }
    void SetStatus(unsigned char v) { status = v; }
    void SetLamp0(int v) { mode[0] = v; }
    void SetLamp1(int v) { mode[1] = v; }

#ifdef CLBUTTONLAMP_CTOR
    clButtonLamp() {
        enabled = 0;
        frame = 0;
        mode[0] = 0;
        mode[1] = 0;
        out[0] = 0;
        out[1] = 0;
        status = 0;
        DebugPrintf(lbl_8039FD04);
    }
#endif
};

extern "C" {
clButtonLamp *PcbLink_GetInstance(void);
void PcbLink_Destroy(void);
void StatusOutput_Update(clButtonLamp *self);
}

#endif /* GAME_TYPES_CLBUTTONLAMP_H */
