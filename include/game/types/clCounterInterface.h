#ifndef GAME_TYPES_CLCOUNTERINTERFACE_H
#define GAME_TYPES_CLCOUNTERINTERFACE_H

/* The counter base of the flow scenes (types/clCounters.h). Its
 * destructor is inline: every unit that needs it out of line makes a weak
 * copy, and under -sym on that copy's .text is this header's. */
class clCounterInterface {
public:
    virtual ~clCounterInterface() {}
    short duration;
    short frame;
    clCounterInterface() : duration(0), frame(0) {}
};

#endif
