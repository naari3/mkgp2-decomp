#ifndef GAME_TYPES_CLFLOWPROCESS_H
#define GAME_TYPES_CLFLOWPROCESS_H

class clFlowProcess {
public:
    clFlowProcess();
    virtual ~clFlowProcess();
#ifdef CLFLOWPROCESS_PURE
    /* The unit that defines the class (clFlow.cpp) sees the two slots pure:
     * its table has 0 in them. */
    virtual int Update() = 0;
    virtual void Draw() = 0;
#else
    virtual int Update();
    virtual void Draw();
#endif
};

#endif /* GAME_TYPES_CLFLOWPROCESS_H */
