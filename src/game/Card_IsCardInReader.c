extern unsigned char Sci2Card_IsCardInReader(void);

unsigned char Card_IsCardInReader(void) {
    return Sci2Card_IsCardInReader();
}
