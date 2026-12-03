/* RoundResult::operator delete: the object lives in the static buffer g_roundResultBuffer, so delete just clears it. */
extern void *memset(void *dst, int c, unsigned int n);

extern unsigned char g_roundResultBuffer[0x24];

#pragma exceptions on
void RoundResult_Delete(void) {
    memset(g_roundResultBuffer, 0, 0x24);
}
