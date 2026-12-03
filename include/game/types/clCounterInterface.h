#ifndef GAME_TYPES_CLCOUNTERINTERFACE_H
#define GAME_TYPES_CLCOUNTERINTERFACE_H

/* The counter base of the flow scenes (clCounterInterface of game/FlowScene.h). Its
 * destructor is inline: every unit that needs it out of line makes a weak
 * copy, and under -sym on that copy's .text is this header's. */
class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short from;
    short to;
    clCounterInterface() : from(0), to(0) {}
};

#endif
