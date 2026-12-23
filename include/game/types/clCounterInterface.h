#ifndef GAME_TYPES_CLCOUNTERINTERFACE_H
#define GAME_TYPES_CLCOUNTERINTERFACE_H

/* The counter base of the menu and flow tasks (types/clCounters.h): a
 * duration and the frames run so far. Fade helper owned by
 * clMnCardT0Interface+0x14 (dtor __dt__Q23std24auto_ptr<12clIntCounter>Fv).
 * The destructor is out of line unless CLCOUNTERS_INLINE_BASE_DTOR is
 * defined: every unit that sees it inline makes a weak copy, and under
 * -sym on that copy's .text is this header's. */
class clCounterInterface {
public:
#ifdef CLCOUNTERS_INLINE_BASE_DTOR
    virtual ~clCounterInterface() {}
#else
    virtual ~clCounterInterface();
#endif
    short duration; /* frames the tween runs */
    short frame;    /* frames run so far */
    clCounterInterface() : duration(0), frame(0) {}
    void Step() {
        frame++;
        short lim = duration;
        if (frame >= lim) {
            frame = lim;
        }
    }
    bool Done() { return frame >= duration; }
};

#endif
