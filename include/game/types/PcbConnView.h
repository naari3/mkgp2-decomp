#ifndef GAME_TYPES_PCBCONNVIEW_H
#define GAME_TYPES_PCBCONNVIEW_H

/* A PCB link TCP connection (the C++ class is in src/game/PcbConn_Close.cpp). */
typedef struct PcbConnView {
    int socket;                  /* 0x00 */
    int retry;                   /* 0x04 */
    int mode;                    /* 0x08 */
    int state;                   /* 0x0C: 2 = idle, 10 = over, 11 = disabled */
    int countdown;               /* 0x10 */
    unsigned char pad_14[0x20];
    int portCycle;               /* 0x34 */
    int closeCount;              /* 0x38 */
    unsigned char cycleEnabled;  /* 0x3C */
    unsigned char headerActive;  /* 0x3D */
    unsigned char active;        /* 0x3E */
    unsigned char pad3F;
    void *buffer;                /* 0x40 */
    unsigned char pad_44[0xE];
    unsigned short port;         /* 0x52 */
} PcbConnView;

#endif /* GAME_TYPES_PCBCONNVIEW_H */
