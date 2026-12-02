#ifndef GAME_TYPES_PCBSLOT_H
#define GAME_TYPES_PCBSLOT_H

/* Merged from 1 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct PcbSlot PcbSlot;
struct PcbSlot {
    /* 0x000 */ unsigned char b0;
    /* 0x001 */ unsigned char pad_001[0x2];
    /* 0x003 */ unsigned char b3;
    /* The header bytes are bit-fields in the original: the ranking screen
     * reads 4..7 with the access widths of `unsigned char` and
     * `unsigned short` fields (lbz 4, lbz 6, lhz 6). Names are from the
     * player plate's constructor parameters. */
    /* 0x004 */ unsigned char character : 4;
    /* 0x004 */ unsigned char screen : 4;
    /* 0x005 */ unsigned char pad_005;
    /* 0x006 */ unsigned char plateArg8 : 2;
    /* 0x006 */ unsigned char pad_006 : 3;
    /* 0x006 */ unsigned char variant : 2;
    /* 0x006 */ unsigned short label : 4;
    /* 0x007 */ unsigned short pad_007 : 5;
    /* 0x008 */ unsigned char pad_008[0xE];
    /* 0x016 */ unsigned short name[6];
    /* 0x022 */ unsigned short number;
    /* 0x024 */ unsigned char pad_024[0x2];
    /* 0x026 */ unsigned char title[3];  /* get_title_name arguments */
};

#endif /* GAME_TYPES_PCBSLOT_H */
