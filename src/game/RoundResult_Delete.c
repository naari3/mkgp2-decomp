/* RoundResult::operator delete: the object lives in the static buffer lbl_80679E00, so delete just clears it. */
extern void *memset(void *dst, int c, unsigned int n);

extern unsigned char lbl_80679E00[0x24];

#pragma exceptions on
void RoundResult_Delete(void) {
    memset(lbl_80679E00, 0, 0x24);
}
