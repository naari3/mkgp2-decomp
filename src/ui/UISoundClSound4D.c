extern void ClSound_Stop(int id);

#pragma exceptions on
void UI_PlaySeClSound4D(void) {
    ClSound_Stop(0x4D);
}
#pragma exceptions reset
