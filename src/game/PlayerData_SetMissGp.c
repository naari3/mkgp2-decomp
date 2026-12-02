void PlayerData_SetMissGp(char *self) {
    if (*(unsigned char *)(self + 0x19A) == 0) {
        *(unsigned char *)(self + 0x19A) = 1;
    }
}
