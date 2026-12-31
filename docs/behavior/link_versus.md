# Linked versus between cabinets

What linked cabinets send each other and how they agree on class, course
and start. Read from the code; names are those in the source on
2026-12-30. The link code is src/game/PCBCheck.cpp; the race is
src/game/clGameBattle.cpp; the types are in
include/game/types/PcbLinkSlot.h, PcbSyncTable.h and CommRing.h.

## Connections and messages

- Up to four cabinets (`LINK_PCBS`, `g_myPcbId` 1..4). Each has a slot in
  `g_pcbLinkSlots[4]` (`PcbLinkSlot`) with two `TCPConn`: `primary` (we send)
  and `secondary` (we receive).
- `PCBComm_Process` runs every frame in a versus race, else at most every
  15 ms: accepts connections, polls, runs the sync (`PCBComm_UpdateSync`),
  fills the snapshot (`PCBComm_ComputeSyncState`) and sends
  (`PCBComm_SendToAllPeers`). `PCBCheck_RecvLinkData` takes the others' input.
- Message types (`PcbMessageType`):
  1. `PCBMSG_BROADCAST`: every cabinet's own state, built by
     `PCBComm_BuildBroadcastSlot`;
  2. `PCBMSG_RACE_FRAME`: a `CommRingEntry`, from the host;
  3. `PCBMSG_DISPLAY_BLOCK`: 0x200 bytes of the display context;
  4. `PCBMSG_HOST_SNAPSHOT`: a `PcbSyncSnapshot`, from the host;
  5. `PCBMSG_SYNC_TABLE`: `PcbSyncTable`;
  6. `PCBMSG_CARD`: the cabinet's card (`CardRow`).

## The broadcast (message 1)

`PcbLinkHeader` (role, host flags, the scene the cabinet is in, entry press,
credit change, camera and card state) and `PcbLinkInfo`:
character, display buffer, the course vote (`course.track`, `course.reverse`
from `g_courseSelection` and `g_reverseRoundFlag`), the class vote
(`classes.bytes.cc`), kart type, photo frame, the three item choices
(`items`, item ids), name, wins, losses and title; then the input sample
(steering, accelerator, brake, buttons; `QuantizeInput`) and how many race
frames are queued.

## Roles and the sync table

A cabinet's role (`g_localPcbRole`, `PCBROLE_*` in include/game/clGame.h)
says which group it plays with. `PCBComm_UpdateSync` builds
`g_pcbSyncTable` (message 5) from the headers: each cabinet's scene and
role, and a countdown (15 s before the race exit scene, 20 s after); the
flow screens show it (`PcbSyncTable_GetMyTimeLeft`,
`PcbSyncTable_LookupValueByState`).

## Votes and the snapshot

`PCBComm_ComputeSyncState` fills the host's outgoing `PcbSyncSnapshot`
(`SyncSlot_GetHostSend`, `g_pcbHostSnapshots[1]`) for its role, once every
cabinet of the role is in the same scene (`PCBComm_PeersReady`):

- after the class select (`FLOW_CLASS + 1`): the class with the most votes
  (`CountClassVotes`; a tie goes to the lower class) → `choice.bytes.cc`;
  clFlowClass.cpp sets `g_ccClass` from it;
- after the character select (`FLOW_CHARA + 1`): `randomSeed = rand() % 100`;
  the race seeds the random generators with it (clGameBattle.cpp), and the
  AI's random numbers use it (`PseudoRandom_Next`, clEnemyThinkBox.cpp);
- after the versus course select (`FLOW_COURSE_BT + 1`): the course and the
  reverse vote with the most votes (`CountTrackVotes`, `CountReverseVotes`;
  ties to the lower), the common item of the players' cards
  (`CardSnapshot_ResolveCommonItems` → `commonItem`, the race's reward item),
  a random start position for each cabinet of the role (`position`), and two
  characters nobody chose for the computer karts (`randomCharacter`).

Every cabinet reads the received snapshot (`SyncSlot_GetRecv`,
`g_pcbHostSnapshots[0]`); `SyncSlot_ApplyCourseChoice` sets the course from
it. `choice.bytes.phase` (`LinkPhase`: menu, race, final lap) tells the
others which music to play; the host sets `LINKPHASE_FINAL_LAP` once a kart
has `lapsLeft == 1` (clGameBattle.cpp).

## The race frame (message 2)

The host runs the race and sends a `CommRingEntry` per frame
(include/game/types/CommRing.h); the others queue them in a ring
(`g_ringReadIdx`, `g_ringWriteIdx`):

- `karts[4]` (`CommKartSlot`): each human kart's steering, accelerator,
  brake and buttons, its roulette slot and result (item_roulette.md), and
  `lag` (frames that cabinet is behind);
- `cpus[2]` (`CommCpuSlot`): each computer kart's position, yaw, granted
  item, item target and item use, copied from `g_aiItemSlots`
  (cpu_karts.md: the host's think box decides, the others copy);
- `timeRemaining`, the ranks (`CommRankNibbles`, PathManager.cpp) and the
  laps (`CommBroadcast_SetKartLap`, PathManager.cpp).

`clGameBattle::Update`: the host waits (up to 4 frames) while a cabinet is
2 or more inputs behind (the largest `lag`); a client with no host frame
queued waits until two have arrived (`CommBroadcast_PendingCount`), which
keeps it a frame behind the host. That wait can only happen before the
first frame comes: `PCBComm_Process` moves the client's read index on only
while it stays short of the write index, so once a frame has come one entry
always counts as queued, and a client that runs out of new frames runs the
newest one again instead of waiting *(measured: link, two linked copies of
the port with the arcade program's waiting rule, `MKGP2PC_LINK_PACE=0`:
with the client at 30 frames a second the host waited one frame on 498 of
2003 steps, at lags of 2 to 4; with the host at 30 the client never waited
and ran the same entry again on 2263 of 4409 frames)*. A link error during either wait leaves
the race (`g_pcbLinkError`). Every cabinet then steps all karts from the
same inputs.
