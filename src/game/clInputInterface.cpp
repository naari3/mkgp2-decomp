/* clInputInterface, 0x80039A78..0x80039B1C: the input base class's own file
 * (its own vtable, name string and RTTI). Definitions in reverse order for
 * deferred emission. */
#include "game/types/clInputInterface.h"
#include "game/types/operator_new.h"
clInputInterface::clInputInterface() {}
clInputInterface::~clInputInterface() {}
int clInputInterface::Update() {
    return 0;
}
float clInputInterface::GetSteering() {
    return 0.0f;
}
float clInputInterface::GetDefaultFloat() {
    return 0.0f;
}
float clInputInterface::GetAccelerator() {
    return 0.0f;
}
float clInputInterface::GetBrake() {
    return 0.0f;
}
unsigned char clInputInterface::IsPressed(unsigned int) {
    return 0;
}
unsigned char clInputInterface::IsHeld(unsigned int) {
    return 0;
}
unsigned int clInputInterface::GetPressed(unsigned int) {
    return 0;
}
unsigned int clInputInterface::GetHeld(unsigned int) {
    return 0;
}
void clInputInterface::Read() {}
