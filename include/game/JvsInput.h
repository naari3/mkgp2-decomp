#ifndef GAME_JVSINPUT_H
#define GAME_JVSINPUT_H

/* The JVS I/O board's samples, see JvsInput.cpp. */
/* One switch word with its value of the frame before and its edges. */
struct JvsButtons {
    unsigned short current;
    unsigned short previous;
    unsigned short pressed;
    unsigned short released;
};

/* The channels of JvsOperatorInput::analog. */
enum { JVS_ANALOG_STEERING = 0, JVS_ANALOG_ACCEL = 1, JVS_ANALOG_BRAKE = 2 };

/* The operator switches (test, service, cancel), the analog channels and the
 * coin counters. */
struct JvsOperatorInput {
    JvsButtons buttons;
    unsigned short analog[8];
    unsigned short coins[4];
};

extern "C" {

extern JvsOperatorInput g_jvsOperatorInput;
extern volatile JvsButtons g_jvsPlayerButtons[4];

int JvsInput_Poll();
void JvsInput_ClearBuffers();

}

#endif /* GAME_JVSINPUT_H */
