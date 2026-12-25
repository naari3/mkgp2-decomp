# Names given outside src/game (sysdolphin, TRK, THP, util)

Where each name comes from, so a later reader can check it.

## GX constants in sysdolphin (fog.c, lobj.c, shadow.c, tev.c)

The values are the argument enums of the Dolphin SDK's GX API, as declared
in our include/dolphin/gx/GXEnum.h (the public SDK header layout):

| call | was | now | GXEnum.h value |
|---|---|---|---|
| GXSetFog type | 0 | GX_FOG_NONE | GXFogType 0 |
| GXSetFogRangeAdj enable | 1 / 0 | GX_TRUE / GX_FALSE | GXBool |
| GXInitLightSpot spot_func | 0 | GX_SP_OFF | GXSpotFn 0 |
| GXSetTexCopyDst fmt, mipmap | 0x20, 0 | GX_CTF_R4, GX_FALSE | _GX_TF_CTF \| 0 |
| GXSetChanCtrl light_mask | 0 | GX_LIGHT_NULL | GXLightID 0 |
| GXSetChanAmb/MatColor chan | no + 4 | GX_COLOR0A0 + no | GXChannelID 4 |

## TRK (support.c, targimpl.c, msghndlr.c, dolphin_trk.c)

Ghidra names replaced by role: the open-file reply's handle, the
position-file position and seek mode (the third argument goes into the
request byte the MetroTRK protocol uses for the seek origin), the host and
target MSR values TRK_ppc_memcpy switches between, the instruction read at
the exception PC, and the 32-byte aligned ARAM address.

## THP (THPDec.c)

THPComponent and THPFileInfo fields named from how the decoder uses them
(widths and heights in blocks and MCUs, the row buffer, the current MCU row).
Fields that are only ever zeroed (x40C, x40E, x41D) keep offset names.

## sysdolphin mtx.c

HSD_MtxInverseConcat's iRC = row R, column C of the inverse; HSD_MtxSRT's
parameters are scale, rot, trans and parentScale (the HSD_JObj SRT inputs).

## Left as they are

- OSFont.c Decode's r7/r25: the SDK's own DWARF names.
- ai.c temp0/temp1, dolphin mtx/mtx44 temp names: the public SDK decomp's.
- musyx chorus_fx.c labels: original asm.

## JVS protocol (include/triforce/jvs_protocol.h)

Command, framing and feature-code bytes from the public JVS (JAMMA Video
Standard) specification. Each command's sender in jvsio.c was already named
after it (JvsReq_Reset = 0xF0, JvsReq_SetAddress = 0xF1, JvsReq_FeatureCheck
= 0x14, ...), and the reply decoder stores each reply into the matching
node field (sw, coin, analog, ...), which agrees with the spec. The outer
switch in JvsRx_DecodeReplies is the Triforce baseboard's own packet type,
not JVS, and keeps its numbers.

amjvs.c: JvsMgrNode.flags bit n and arg[n]/data[n] are JVS command
0x20 + n (AMJVS_BIT/AMJVS_SLOT): every bit tested sits next to the JvsReq_*
call for exactly that command (bit 0 SwitchInput 0x20 ... bit 14
RemainingPayout 0x2E, bit 16 CoinDecrease 0x30 ... bit 24 Output3 0x38).

## Media board sockets (include/triforce/net_packet.h)

NetSockCommand: the number each acXxx wrapper stores in its socket's cmd,
which is also the high byte of the matching NetSock_XxxRequest packet code
(acBind 2 / 0x204, acSocket 11 / 0xB04, ...). The names are the wrappers'
own. Commands 5 and 22 appear only in acPollResponse/ReadResponse without
a sender in this game and keep their numbers.
