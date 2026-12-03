#include "game/InputCmd.h"
#include "game/types/size_t.h"
void *operator new[](size_t);
void operator delete[](void *);
void operator delete(void *);
#ifndef __MWERKS__
InputCmdSampleView::InputCmdSampleView()
{
    InputCmdSampleView_ctor(this);
}
#endif

struct InputCmdLifetime : InputCmdView {
    ~InputCmdLifetime();
    InputCmdLifetime(int);
};

InputCmdLifetime::~InputCmdLifetime()
{
    delete[] samples;
}

InputCmdLifetime::InputCmdLifetime(int count)
{
    mode = 0;
    config = InputCmd_data_806CEE50[0];
    capacity = count;
    samples = new InputCmdSampleView[capacity];
    readIndex = 0;
    writeIndex = 0;
    detected = 0;
    cooldown = 0;
}
