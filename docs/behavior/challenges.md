# The challenge games

The eight mini games that follow a cleared cup: their rules, what counts as
success and the coins they pay. Read from the code; names are those in the
source on 2026-12-30. The shared parts are in src/game/clCGame.cpp (the
`clCGame` base, the tables, `MiniGame_CreateByCupId`) and
include/game/ChallengeSetup.h; each game is in src/game/clCGameXX.cpp.

## When a challenge comes

After a GP race won by the local player, the accolade
(`clCSSceneAccolade`) offers the cup's challenge when the cup's rank in the
class has reached round 3 (rank 4; on an URA round, round 7, rank 9). It shows
the invitation and the rules (`clCSPartsChallenge`,
`Course_GetChallengeText`), sets `RoundResult::challengeShown`, and the result
scene goes to the race scene again with `g_cupId` moved to the challenge
(cups 9 to 16; screen_flow.md). `ChallengeDemo_Create` plays the demo, then
`MiniGame_CreateByCupId` makes the game on the cup's short course.
*Measured: mkgp2-pc reach_check (2027-01-01)*: a first win of the
Rainbow cup's round 4 and of its round 8 gave the invitation, the rules and
the challenge, with JPN, ENG(A) (English rules, card text) and ENG (English
rules, the text without card play).

## Shared rules

- Time limit (`MiniGame_GetTimerValue`, set by `ChallengeGame_BeginTimed`):
  `g_mgTimeLimit[cup][class][ura]` in seconds; `g_mgTimeLimitCard` (with
  card play, `IsCardPlayAvailable`) has the same values.

  | Cup | 50cc | 100cc | 150cc |
  | --- | --- | --- | --- |
  | MR | 20 / 15 | 20 / 15 | 20 / 15 |
  | DK | 35 / 30 | 35 / 30 | 35 / 30 |
  | WC | 30 / 25 | 30 / 20 | 30 / 15 |
  | PC | 45 / 40 | 45 / 38 | 45 / 32 |
  | KP | 35 / 32 | 30 / 38 | 30 / 32 |
  | RB | 120 / 120 | 90 / 80 | 90 / 80 |
  | YI | 60 / 50 | 60 / 50 | 60 / 50 |
  | DN | 30 / 30 | 30 / 30 | 30 / 30 |

  (front / URA round). *Measured: challenges*: each game's clock began at
  the 50cc front value above.
- The course data (`MiniGame_GetCourseData`) comes from
  `g_miniGameCourseData` without card play and `g_miniGameCardCourseData`
  with it; only the Rainbow rival differs between the two (below).
- Holding the brake for 4 seconds makes the kart accelerate anyway, except
  at 150cc (`clCGame::IsBrakeHeldLong`; DK, DN, MR, WC).
- `clCGame::RecordResult` writes the outcome to the card: success raises the
  cup to cleared (or URA cleared), `PlayerData_RecordCupClear`
  (card_and_unlocks.md). The coins are added to the race's earnings
  (`SetChallengeCoins`, `AddChallengeCoins`, src/game/CoinMilage.cpp).
- With card play any coins count as a win for the finish voice
  (`clCGame::PlayResultSounds`).
- No coins are lost in a challenge. Only YI turns the coin loss off
  (`losesCoins = 0`, and the coin speed bonus too); in the others
  `losesCoins` stays set and a wall bump still calls `LoseHitCoin`, but
  `CoinSystem_RemoveCoins` takes nothing on a course without coins
  (`g_coinRowCount` 0) *(measured: challenges: in MR, DK, WC, PC, RB and DN
  bumps asked for coins and none went; KP's kart is not a `clCarObject`)*.

## The games

| Cup | Class | Goal | Success | Coins |
| --- | --- | --- | --- | --- |
| MR | `clCGameMR` | push the watermelon ball through four gates and over the goal line | the ball crosses the goal line | 2 for each of the first three gates, 4 for the last, 5 at the goal |
| DK | `clCGameDK` | run into the Koopa Troopas (`NokoNoko_*`) | `targetCount` (15) hit in time | one per Troopa hit, up to 15 (`g_mgCoinDK` divisor 1) |
| WC | `clCGameWC` | drive backwards (`SetReverse`, camera turned round) through bananas to the goal | over the goal line | by seconds taken: ≤15: 15, ≤20: 10, ≤25: 6, ≤30: 3 |
| PC | `clCGamePC` | run through gates to the finish; the electric poles hit like the electric stick | over the finish line | by seconds taken: ≤30: 15, ≤35: 10, ≤40: 6, ≤45: 3 |
| KP | `clCGameKP` | change between five lanes and throw black shells at Bowser's castle while dodging his fire | all four parts of the castle broken (`CastleDebris::AllBroken`) | by parts broken: 1: 3, 2: 6, 3: 9, 4: 15 |
| RB | `clCGameRB` | race one computer rival (`RIRival`) | over the line before the rival | 15 for a win, else 0 |
| YI | `clCGameYI` | collect coins | 75 coins in time | with card play one for every 5 coins, else none |
| DN | `clCGameDN` | drive off the ramp; the distance flown is measured | the kart stops after landing; without card play the distance must also pass 70 | by distance: ≥1: 2, 30: 4, 40: 6, 50: 8, 60: 10, 70: 15 |

Details:

- MR: a kart that hits the ball within `inner` of its radius from the
  middle knocks it straight ahead at twice its speed, within `inner + outer`
  at 1.5 times turned up to 45 degrees to the side, and further out only
  spins it (`SuikaBallObj.cpp`). `MRCourseData` sets these and the bounce,
  gravity and drag; the URA course's centre band is narrower (0.25 against
  0.34) and its ground drag lower (0.9 against 0.98).
- DK: the Troopas' speed is 0.5 on the front course and 1.0 on the URA one
  (`DKCourseData::nokoSpeed`).
- KP: Bowser waits 70–120 frames at 50cc (60–120 on URA) and 50–120
  above (40–120 on URA) (`KPCourseData`), then breathes fire in one of three ways. At 150cc his
  fire also knocks the shell out of the kart's hands
  (`loseShellOnHit`, `clCGameKP::HitByFlame`). A new shell drops in from
  above each time.
- RB: the rival's rocket start lasts 3 s (4.5 s on URA), its acceleration
  depends on whether it is ahead of, level with or behind the player, and it
  throws black shells, bananas and green shells with odds by distance
  (`RIRivalInfo`). The rival is stronger with card play
  (`g_mgCardRB_*`: e.g. 0.8 / 0.85 / 0.95 against 0.65 / 0.75 / 0.85 at 50cc).
  Warp zones move it to its next route.
- DN: the clock runs slower while the jump gauge runs and stops in flight
  (`clCGameDN::CountTimeDown`).

## Notes

- `g_mgCoinMR`, the MR step table by distance, is never read: MR counts its
  coins by gates.
- `MiniGame_GetTargetDistance` always returns 0, so the second argument of
  DN's `RecordResult` is always 1; the 70 that decides DN without card play
  is the course data.
