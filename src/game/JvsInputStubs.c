/* clInputInterface definitions, in reverse order for deferred emission. */
#include "game/types/clInputInterface.h"
void operator delete(void *);
extern "C" const float lbl_806D2440;
clInputInterface::clInputInterface() {}
clInputInterface::~clInputInterface() {}
int clInputInterface::Update() { return 0; }
float clInputInterface::GetSteering() { return lbl_806D2440; }
float clInputInterface::GetDefaultFloat() { return lbl_806D2440; }
float clInputInterface::GetAccelerator() { return lbl_806D2440; }
float clInputInterface::GetBrake() { return lbl_806D2440; }
unsigned char clInputInterface::IsPressed(unsigned int) { return 0; }
unsigned char clInputInterface::IsHeld(unsigned int) { return 0; }
unsigned int clInputInterface::GetPressed(unsigned int) { return 0; }
unsigned int clInputInterface::GetHeld(unsigned int) { return 0; }
void clInputInterface::Read() {}
