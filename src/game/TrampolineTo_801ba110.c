extern void clFlow_Create(void);

#pragma exceptions on
void TrampolineTo_801ba110(void) {
    clFlow_Create();
}
#pragma exceptions reset
