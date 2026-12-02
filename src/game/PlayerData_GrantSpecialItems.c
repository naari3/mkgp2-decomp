extern void PlayerData_GrantItem(void *self, int id, int on);
extern void SoundMgr_Play(int id);
extern void SetCardVolumeFlagByte(unsigned char flag);

typedef struct CardFlags {
    char pad[0x19B];
    unsigned char pendingItem;
    char pad19C[3];
    unsigned char volumeFlag;
} CardFlags;

void PlayerData_GrantSpecialItems(CardFlags *self, unsigned char a, unsigned char b, unsigned char c, int d) {
    if (a == 1) {
        PlayerData_GrantItem(self, 0x3A, 1);
    }
    if (b == 1) {
        PlayerData_GrantItem(self, 0x3F, 1);
    }
    if (c == 1) {
        PlayerData_GrantItem(self, 0x33, 1);
    }
    if (a == 1 || b == 1 || c == 1) {
        SoundMgr_Play(1);
        if (self->pendingItem == 0) {
            self->pendingItem = 0x72;
        }
    }
    self->volumeFlag = 1;
    SetCardVolumeFlagByte(self->volumeFlag);
    if (d == 0) {
        return;
    }
}
