# Cabinet link packets

What linked cabinets send each other over TCP, byte by byte. What the
messages mean and when they are sent: docs/behavior/link_versus.md. Read
from the code on 2026-12-30; the sizes are those the program passes to
`TCPConn::EnqueueMessage` (src/game/PCBCheck.cpp, `PCBComm_SendToAllPeers`;
asm at 0x80083848 to 0x8008393C). Nothing on the disc holds packets, so
there is no file to check against.

## Connections and framing

`TCPConn` (src/game/PcbConn.cpp): each pair of cabinets has two
connections, one per direction. Ports are 5000 to 5008 (`PCB_PORT_BASE`
+ `portCycle`, include/game/types/PcbListener.h): the listener starts at
5000 and moves up a port each time it closes (src/game/PcbListener.cpp); a
connecting side starts at 5008 and moves down a port each time it closes
(`TCPConn::PollClose`), so the two meet again after a failure.

Every message starts with `TCPMessageHeader`: u16 `type`, u16 `size`
(the whole message, header included), then the body. Messages are queued
in the connection's buffer and sent together (`PollSend`); the reader takes
a message once all `size` bytes have arrived and its type is not 0.

## Messages

| type | name | body | bytes | layout |
| --- | --- | --- | --- | --- |
| 1 | `PCBMSG_BROADCAST` | `PcbBroadcast` | 0x54 | below |
| 2 | `PCBMSG_RACE_FRAME` | `CommRingEntry` | 0xDC | include/game/types/CommRing.h |
| 3 | `PCBMSG_DISPLAY_BLOCK` | `PcbBlockMessage` | 0x204 | s32 block index, 0x200 bytes of the display context |
| 4 | `PCBMSG_HOST_SNAPSHOT` | `PcbSyncSnapshot` | 0x1C | include/game/types/PcbLinkSlot.h |
| 5 | `PCBMSG_SYNC_TABLE` | `PcbSyncTable` | 0x1C | include/game/types/PcbSyncTable.h |
| 6 | `PCBMSG_CARD` | `CardRow` | 0x45 | the packed card (`card_pack`, docs/behavior/card_and_unlocks.md) |

`PcbBroadcast` (src/game/PCBCheck.cpp):

| offset | type | field |
| --- | --- | --- |
| 0x00 | u32 | `PcbLinkHeader`: role, host flag, scene (bits 22..15), entry press, credit change, card and camera state |
| 0x04 | 0x28 bytes | `PcbLinkInfo`: character, display buffer, course vote, class vote, kart, photo frame, `value` (f32 at 0x0C), three item ids (u16), name (6 x u16), wins, losses (u16), title (3 bytes) |
| 0x2C | f32 x 3 | steering, accelerator, brake |
| 0x38 | u32 | buttons |
| 0x3C | 0x12 bytes | not filled |
| 0x4E | u8 | race frames still queued |
| 0x4F | 5 bytes | not filled |

`CommRingEntry` (0xDC): four `CommKartSlot` of 0x28 (inputs, position,
yaw, roulette slot, lag, roulette result), two `CommCpuSlot` of 0x18
(position, yaw, granted item, target, use), then f32 time remaining at
0xD0, the ranks as four 4-bit values at 0xD4 and four s8 laps at 0xD6.

`PcbSyncSnapshot` (0x1C): the choice half-word (phase, course, reverse,
class), the start byte, s32 common item at 0x04, scene at 0x08, four s8
start positions at 0x09, four s8 at 0x11 nothing writes, two s8 computer
characters at 0x15, s16 voice id at 0x18, sequence at 0x1A, random seed at
0x1B.

`PcbSyncTable` (0x1C): four scenes, four roles, four f32 countdowns, a
ready byte.

All values are big-endian (the cabinets are all the same machine); the
socket calls to the media board swap their own words (byte_order.md, "Hand-
written swaps").
