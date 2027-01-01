# What the card keeps, and what unlocks what

The player record on the magnetic card and the conditions that unlock
items, karts, the reverse (URA) cups and the rest. Read from the code; names
are those in the source on 2026-12-30. The record is `PlayerData`
(include/game/PlayerData.h, src/game/card2.cpp); the field comments in the
header give each member's card tag. The card reader's commands are outside
this document.

## The record

`PlayerData` is 0x1DC bytes in memory and is packed into a 0x45-byte card
track (`card_pack`, `card_unpack`, with the field table `g_cardFieldLayout`,
73 fields). `PlayerData_ReadCardVersion` checks the byte-sum checksum and the
APP-CODE bytes; `PlayerData_LoadFromCard` unpacks a version 2 card, or
converts a version 0/1 card (`PlayerData::FromLegacyCard`, from the first
Mario Kart Arcade GP's card) and refuses a card of the other language
(COUNTRY).

What it holds:

- the name (six characters), volume, NamCam photo on/off (`camera`), live
  voice on/off (`live`), country;
- the last character and kart played (`lastCharacter`, `lastKart`);
- items: 0x79 unlock flags and 0x69 extra flags (the stronger forms), the
  three items picked for item select (`selected`), the last item got;
- GP progress: `cupRank[class][cup]` for 50, 100 and 150cc, the last class
  and side cleared, and `missGp`;
- time attack: the record (`raceTime` with cup, course, direction, class,
  character, kart), and per course in 100 and 150cc `completed` and
  `visited` flags;
- versus: `wins` and `losses` (each up to 999, `clRankLog::HandleRaceResult`
  in RankLog.cpp);
- the coin mileage (`coinMilage`, up to 99999, `AddCoinMilage`); the card
  field has 17 bits, but reading the card keeps only the low 16, so past
  65535 the next play starts from the mileage minus 65536 (original_bugs.md);
- the title (`title`, `titleParam`, `titleName`), the play count, the streak
  (`IncStreak`, up to 31 in a play; the card keeps only its lowest bit,
  original_bugs.md);
- `playsLeft` (REMAIN): 50 on a new card, one less each race
  (`PlayerData_UsePlay`, src/game/clGameMain.cpp). A card at 0 is not played:
  the card screen offers a renewal for the price of a new card
  (`clMnCardRenew`, src/game/MnCardRenew.cpp; from `clRsCard`,
  src/game/clRsCard.cpp). Renewed, the old card is written once more with
  `update` set and given back, and a new card from the dispenser gets
  everything with 50 plays; not renewed, the card is given back unchanged
  and the game goes on without it.

Seen playing the PC port (mkgp2-pc docs/port/census.md section 97, `port/tools/card_life.py`):
every GP race takes a play, a continued one too; the cup's challenge game
and the time attack's second pass after the goal do not. The play count
stops at 50. A game ended in the middle of a race leaves the card as it was
before that game (it is written at the end).

A new card (`PlayerData::Reset`) has the first 14 items, volume 2, the
photo and live voice on and nothing else.

## Unlocks

### Rounds and cups

Winning a GP round in 1st (`clGameSingle::StepLapOrGoal`) records it:
`PlayerData::RecordRoundClear` raises the cup's rank to round + 1 (an URA
round to round + 2): the front rounds 0..3 give 1..4 and the URA rounds 4..7
give 6..9. The ranks 5 (`CUPRANK_CLEARED`) and 10 (`CUPRANK_URA_CLEARED`)
come only from the cup's challenge game (below). Any other place calls it with no update and sets `missGp`. The
round select offers the cleared rounds and the one after
(`PlayerData::IsRoundCleared`). A challenge game cleared raises the cup to
`CUPRANK_CLEARED`, or the URA mark (`PlayerData_RecordCupClear`, called from
`clCGame::RecordResult`).

### URA cups

`PlayerData_IsUraUnlocked(cc)` (card2.cpp): the reverse cups of a class open
once round 3 (the last front round) of all eight cups is cleared in that
class (cup rank 4 or more each).

### Endings

`RecordRoundClear` picks an ending when the rank rose: 0, 2 or 4 for 50, 100
or 150cc, one more after round 7, for round 3 or 7 of any cup in region 2 (or
region 1 without the card reader) and otherwise only for Rainbow Road. The
result shows it (`RESULT_ENDING`, screen_flow.md).
*Measured: mkgp2-pc reach_check (2027-01-01)*: a first win of the Rainbow
cup's round 4 or 8 gave the staff roll with JPN and ENG(A) settings (with
card play framed by "100cc CLEAR" and the ura cup message) and with ENG
(neither of the two). Without a card one win gives it, since the record
starts empty each game. The roll and its message end early on the pedal or
the item button.

### Items

- A GP round won (`clCSSceneAccolade`): `CardReward_GetItem` (CardReward.cpp).
  `CardReward_Pick` gives, in 50 and 100cc front rounds, the round's own
  item, or a random roll when that round was already cleared (in that
  class) or the item is owned; 150cc front rounds always roll; URA rounds roll only on a first
  clear of round 7. The roll (`CardReward_RollRandomItem`) takes an item not
  yet owned from the URA list, the round items (150cc) or the four special
  items whose round was reached in both 50 and 100cc; empty places of that
  list are drawn too, so it often gives nothing.
- A versus win: the item the linked cabinets agreed on
  (`SyncSlot_GetRecv()->commonItem`; `CardSnapshot_ResolveCommonItems` picks
  the round item the fewest of the players' cards own).
- The coin mileage (below).
- `PlayerData::GrantItem` sets the item's unlock and extra flags
  (`kItemUnlockGrants`), keeps it as the last item got and sets `allItems`
  when the last missing item came in. An unlock slot stands for its
  `kItemBaseIdTable` item, or the stronger one when its extra flag is set
  (`kItemUnlockRemap`, `ResolveUnlockedIdByIndex`). The M and L forms of the
  hammer, block, special coin and fire ball, and the two pikopiko hammers,
  have two slots and count once (`ExcludePairs`).

### Coin mileage

After each race the coins earned (`CalcEarnedCoins`, src/game/CoinMilage.cpp:
coins picked up, 5 for reaching the coin goal, a place bonus of 10/8/6/5 in
GP or 20/15/12/10 in versus, and in time attack a bonus against par time:
20–10 at 100cc, 25–10 at 150cc, plus 10 for 1st at 150cc on a course already
cleared) are added to the card's mileage (`csSceneCoinMilage`). A GP win that
opens the cup's challenge game shows no coins after the race: the challenge's
result adds the race's coins and the challenge's together
(`AddChallengeCoins` adds to `g_earnedCoins`, which still holds the race's).
`CheckCoinMilestones` walks the 93 milestones of `g_coinMilestones`, one every
40 coins from 30 to 3670, then 4000:

| Kind | Mileage | What |
| --- | --- | --- |
| `MILESTONE_ORIGINAL_KART` | 30 to 1470, every 120 | a character's original kart, in the order of `g_coinMilestoneCharas` (Mario first) |
| `MILESTONE_KART_TUNE` | 1590 to 3030, every 120 | that kart tuned, same order |
| `MILESTONE_TICKET` | 70 to 2230, every 240 | a NamCam wig (ten kinds) |
| `MILESTONE_ITEM` | the others up to 3670 (56) | an item for the character played (`CardReward_PickForCharacter`: the star while missing, else one of the character's five items, else any character's item not owned) |
| `MILESTONE_VIEW_UNLOCK` | 4000 | the first-person view (Cancel during a race; clGameSingle, clGameTimeAttack, clGameBattle) |

*Measured* (mkgp2-pc `port/tools/veteran_play.py milestones`, 2027-01-01):
one race across each of the 93 milestones. Each opened the window of its row,
with the kart of that row's character, the wig, the item or the view, and the
card kept the item and the new mileage. A race across three milestones shows
the three windows in order. A card that owns every item skips an item
milestone's window.

The kart select reads the karts from the mileage itself
(`sKartFirstLevelMileage`, `sKartSecondLevelMileage`, kart_class_tables.h;
`clFlowChara`, `clFlowKart`); a cabinet that does not play with cards
(`IsCardPlayAvailable`, by the operator's region and card-reader settings)
offers every original kart.

### Time attack

The record on the card (`raceTime` and the rest) is the run just finished,
faster or slower than the one before (`StoreTaRun`, clCSSceneAccoladeTA.cpp):
it is what the time attack password shows, not a best time.

At 150cc a course is marked completed for a time under the course's record
with the ghost off (`clGameTimeAttack::RecordCourseResult`), or visited for
a 1st place with the ghost on; at 100cc a top-three time extends the streak.

## Titles

After each race `DetermineTitle` (RankLog.cpp) picks a title from what the
race and the card hold, and keeps the first one that differs from the card's.
It first runs the mode's extra check (GP: `TitleCheck_NewClearedRecord_Race`,
every front or URA round 3, every 150cc cup, or one cup's round 3 or 7 cleared
for the first time, with a second set for cards with `missGp`). Then it runs
the mode's list (`RankLog_GpTitleChecks`, `RankLog_TaTitleChecks`,
`RankLog_BtTitleChecks`). A title from the list is stored as its
`SetTitle` id + 0x2D. `clCSSceneGetTitle` shows a new title, and
`calc_title_params` packs it into TITLE (high four bits of the id and the name
id) and TITLE-PARAM (low four bits).

Card-driven ones: the coin mileage in 1470-1570, 4000-4100 or 10000-10100
(checked at the goal, before the coin screen adds the race's coins, so the
title comes the race after the mileage enters the range), versus wins at 1, 3,
5 ... 100 (`g_winCountMilestones`), wins + losses a multiple of 100, 30, 10 or 5,
three wins and no loss, and the time attack streak (100cc; 150cc counts the
courses completed).

*Measured* (veteran_play.py titles and versus): the three mileage titles, every
front cup at 100cc (title 2, or 8 with `missGp`), a cup's first clear, the
streak going from 1 to 2, the 100th versus win, the 100th versus race, and
three wins with no loss. Each one was given, shown and written to the card.
Versus at 998 went to 999, and at 999 it stayed at 999.

