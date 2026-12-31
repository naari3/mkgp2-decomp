# What the test mode settings change

The operator settings of the test mode (`clTestMode`, src/game/clTestMode.cpp)
and what each one changes in the game. Read from the code; names are those
in the source on 2026-12-30. The settings live in `g_backupData`
(include/game/types/BackupData.h); the boot applies most of them
(`BootDispatcher`, src/game/BootDispatcher.cpp).

## The region

`options.region` (`Region`): 0 JPN, 1 ENG(A) (English with the card reader),
2 ENG (English without it). The GAME OPTIONS page has its own line list for
each (`OptionLine`, `OptionLineEngA`, `OptionLineEng`).

- Card play (`IsCardPlayAvailable`, src/game/SpriteAnimHandle.cpp): never in
  ENG; in ENG(A) only with GAME MODE (`cardRwAvailable`) and CARD R/W both
  on, and, linked, when cabinet 1's CARD R/W is on too (cabinets 2–4 copy
  cabinet 1's setting into `cardRwAvailable` in the test mode); always in
  JPN. It does not ask whether a reader answered at boot: that is
  `CardRwAvailable_Get` / `CardRwOff_Get` (BootDispatcher.cpp), which the
  attract loop, the menus and the HUD check.
- Titles (`DetermineTitle`, RankLog.cpp) and the ending rule
  (`PlayerData::RecordRoundClear`, card2.cpp): ENG, and ENG(A) with CARD R/W
  off, give no titles and allow an ending on any cup's round 3 or 7
  (card_and_unlocks.md).
- Play statistics (`PlayStats.cpp`): in ENG every play counts as a no-card
  play.
- Texts: the challenge rules come from a table per region and card play
  (`Course_GetChallengeText`, CourseTables.cpp); English sprites are looked up
  when the region is not 0, but the table is empty (Sprite.cpp).

## GAME OPTIONS

| Line | Field | Effect |
| --- | --- | --- |
| PCB ID | `options.cabinet` (1–4) | the cabinet's number in a link (`GetMyCabinetIndex` is cabinet − 1); cabinet 1 decides VS BONUS and card play for the link (link_versus.md) |
| GAME MODE (ENG(A), cabinet 1 only) | `options.cardRwAvailable` | whether the CARD R/W line can be set |
| CARD R/W | `options.cardRw` | card play (above); off also skips the reader at boot (`CardRwOff_Set`) |
| STEERING POWER | `options.steeringPower` (0–2) | the wheel's force-feedback strength (`StrPcb::SetIntensityMode`); 0 also skips the wheel check at boot |
| CAMERA | `options.camera` | off: no NamCam photo (`g_cameraOff`; clFlowNamcam, clEzNamCam2, the attract loop) |
| COIN (JPN) | `options.coin` | prices shown in yen (100 a coin) instead of coins (clCSSceneNextRace, RsContinue00, clMnPopup, CreditMgr) |
| SPEEDOMETER (English) | `options.speedKmh` | km/h or mph on the speedometer (Tachometer.cpp) |
| VS BONUS (cabinet 1) | `options.vsBonus` | the winner of a versus race plays the next race without paying (`VsBonus_IsEnabled`; `clCSSceneAccolade` sets the continue) |
| ITEM BUTTON | `panel.itemButtonBlue`, `itemButtonRed` | which item buttons are read and lit (clInputJAMMA, ItemSelect: blue, red or both) |
| *DEBUG DISPLAY | `options.debugDisplay` | the debug overlay; also skips the boot notice |

## Sound

Applied at boot (`BootDispatcher`):

- GAME volume (`sound.volume`, 0–15, default 12): the system and game volume,
  volume × 128 / 15 *(measured: testmode: 12 gave 102, ATTRACT 8 gave 68)*.
- ATTRACT volume (`sound.attractVolume`, 0–15, default 8): the attract loop.
- `sound.soundMode` and `sound.soundOption`: the two stream buses'
  volumes. The announcer's level is `soundOption` × 2
  (`VoiceSystem_Init`, RaceVoice.cpp; voices.md).
- `sound.seGain` (default 0x55): x/128 on two categories of sound effects
  (ClSound.cpp).

## Card costs and opening hours

- `freeCard.buy`, `renew` (and `rewrite`, which no line sets): buying,
  renewing or rewriting a card costs no credit (CreditMgr.cpp).
- `schedule.day[7]` (hour, minute; hour 0 for none): with the reader present
  and not switched off, it is switched off from 10 minutes before to 10
  minutes after the day's time, also just after midnight for the previous
  day's (`ServiceMode_UpdateScheduleGate`, `in_window`, Backup.cpp). The
  attract loop and the menu system check it.

## Not settings

The play stats, high scores and best times (`stats`, `names`, `times`) and
the card backup are kept in the same record but are not set from GAME
OPTIONS.
