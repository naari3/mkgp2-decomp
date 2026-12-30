#ifndef GAME_TYPES_CLCNTSCHEDULEINTERFACE_H
#define GAME_TYPES_CLCNTSCHEDULEINTERFACE_H

/*
 * clCntScheduleInterface / clCntSchedulerInterface (RTTI names at
 * 0x803BFFF0 / 0x803BFFD8): the bases of a keyframe (clFloatCntSchedule)
 * and of the player that walks a chain of them (clFloatCntScheduler).
 *
 * Both destructors are inline. Each unit that builds or destroys a
 * schedule emits weak copies of the two tables, records and destructors;
 * the linker keeps those of clFloatCntSchedule.cpp, the first such unit.
 *
 * ASSUMED: that the two interfaces share one header. clFloatCntSchedule.cpp
 * (built with debug info, so every file's functions get a .text section of
 * their own, in the order the files' first function bodies are read) has
 * the two destructors next to each other in front of std::auto_ptr's, so both
 * bodies are read before clFloatCntSchedule's constructor first uses a
 * std::auto_ptr. Which file held them is not recoverable.
 */

class clCntScheduleInterface {
public:
    clCntScheduleInterface(int frames) : dur(frames) {}
    virtual ~clCntScheduleInterface() {}

    int dur;
};

class clCntSchedulerInterface {
public:
    clCntSchedulerInterface(bool loops) : loop(loops) {}
    virtual ~clCntSchedulerInterface() {}
    virtual bool Done() = 0;
    virtual void Update() = 0;

    bool loop;
};

#endif /* GAME_TYPES_CLCNTSCHEDULEINTERFACE_H */
