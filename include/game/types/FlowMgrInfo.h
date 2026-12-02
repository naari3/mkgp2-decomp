#ifndef GAME_TYPES_FLOWMGRINFO_H
#define GAME_TYPES_FLOWMGRINFO_H

typedef struct FlowMgrInfo {
    char pad000[0x164];
    int chara;
    int role;
    int mode;
    int roundIndex;
    int cup;
    int longRound;
    int reverse;
    int variant;
    int pad184;
    int items[3];
    unsigned char f194;
} FlowMgrInfo;

#endif /* GAME_TYPES_FLOWMGRINFO_H */
