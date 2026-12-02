#ifndef GAME_TYPES_CLMNSETTING_H
#define GAME_TYPES_CLMNSETTING_H

struct clMnCardInfo {
    virtual ~clMnCardInfo() {}
    int x4;
    int x8;
    u8 xc;
    u8 a1[6]; u8 b1[6]; u8 e1[6]; u8 c1[6][4]; u8 d1[6][4]; u8 f1[6][4];
    u8 a2[6]; u8 b2[6]; u8 c2[6][4]; u8 d2[6][4];
    u8 a3[6]; u8 b3[6]; u8 c3[6][4]; u8 d3[6][4];
    u8 a4[6]; u8 b4[6]; u8 c4[6][4]; u8 d4[6][4]; u8 f4[6][4];
    int x134[6];
    char pad14c[0xC];
    short x158[6];
    int x164;
    clMnCardInfo() { Init(); }
    void Init();
    void CopyName(void *dst);
    void Reset();
    void IncCardCheckCount();
};
struct clMnSetting : clMnCardInfo {
    int field168;
    int field16C;
    int field170;
    int field174;
    int field178;
    int field17C;
    int field180;
    int pad184;
    int field188;
    int field18C;
    int field190;
    unsigned char flag194;
    unsigned char flag195;
    unsigned char flag196;
    unsigned char flag197;
    clMnSetting() : flag194(0), flag195(0), flag196(0), flag197(0) {
        DebugPrintf("clMnSetting _ct\n");
        fn_801F98CC();
        fn_80209FE8();
        field168 = 0;
        field16C = 0;
        field170 = 0;
        field174 = 1;
        field178 = 0;
        field17C = 0;
        field180 = 0;
        field188 = 0x2B;
        field18C = 0x2D;
        field190 = 0x32;
    }
    virtual ~clMnSetting();
};

#endif
