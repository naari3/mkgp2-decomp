#include "CardPrintFlowView.h"
clRsCardT1::~clRsCardT1() {
    MnTaskManager_KillAll(list.p);
}
