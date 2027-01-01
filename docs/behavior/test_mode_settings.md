# What the test mode settings change

The operator settings of the test mode (`clTestMode`, src/game/clTestMode.cpp)
and what each one changes in the game. Read from the code; names are those
in the source on 2026-12-30. The settings live in `g_backupData`
(include/game/types/BackupData.h); the boot applies most of them
(`BootDispatcher`, src/game/BootDispatcher.cpp).

## The region

`options.region` (`Region`): 0 JPN, 1 ENG(A) (English with the card reader),
2 ENG (English without it). The GAME OPTIONS page has its own line list for
each (`OptionLine`, `OptionLineEngA`, `OptionLineEng`). No test menu line
sets the region, and `Backup_LoadFromMemoryOrInit` sets `REGION_JPN` before
it asks which region's defaults to use, so a new or cleared record is always
JPN and the ENG(A) and ENG defaults there (no card, coins, mph) never apply.
A record that says otherwise is kept and used *(measured: settings_check
region, with the record written by hand: ENG skips the three card lines of
the top menu, ENG(A) shows GAME MODE)*.

- Card play (`IsCardPlayAvailable`, src/game/SpriteAnimHandle.cpp): never in
  ENG; in ENG(A) only with GAME MODE (`cardRwAvailable`) and CARD R/W both
  on, and, linked, when cabinet 1's GAME MODE is on too (its broadcast
  `status.cardRw` bit is `cardRwAvailable`, PCBComm_BuildBroadcastSlot;
  cabinets 2–4 also copy it into their own `cardRwAvailable` in the test
  mode); always in JPN. Cabinet 1's CARD R/W does not count *(measured:
  link_settings_check regions)*. It does not ask whether a reader answered at boot: that is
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
  when the region is not 0, but the table is empty (Sprite.cpp), so the
  insert-coin line (`CreditMgr_DrawCoinCreditBanner` has no region branch),
  the menus, the GP screens and the result texts stay Japanese; only the
  attract loop's logos and name-camera message are separate English sprites
  (clCSSceneAttract). ENG shows speed in mph *(measured: region_check, pictures
  of ENG(A) and ENG beside JPN)*.
- Kart select (`clFlowChara`): without card play (ENG) every character has
  its first kart variant, so the kart select comes after the character;
  with card play the card's coin mileage decides *(measured: region_check)*.

## GAME OPTIONS

| Line | Field | Effect |
| --- | --- | --- |
| PCB ID | `options.cabinet` (1–4) | the cabinet's number in a link (`GetMyCabinetIndex` is cabinet − 1); cabinet 1 decides VS BONUS and card play for the link (link_versus.md); with a number other than 1 the cursor skips the VS BONUS line *(measured: settings_check options, vsbonus)* |
| GAME MODE (ENG(A), cabinet 1 only) | `options.cardRwAvailable` | whether the CARD R/W line can be set |
| CARD R/W | `options.cardRw` | card play (above); off also skips the reader at boot (`CardRwOff_Set`) |
| STEERING POWER | `options.steeringPower` (0–2) | the wheel's force-feedback strength (`StrPcb::SetIntensityMode`); 0 also skips the wheel check at boot *(measured: settings_check options)* |
| CAMERA | `options.camera` | off: no NamCam photo (`g_cameraOff`; clFlowNamcam, clEzNamCam2, the attract loop) *(measured: settings_check camera: in versus the photo screen is skipped only on the cabinet with it off)* |
| COIN (JPN) | `options.coin` | prices shown in yen (100 a coin) instead of coins (clCSSceneNextRace, RsContinue00, clMnPopup, CreditMgr); on by default ("100 YEN") *(measured: settings_check prices: the card purchase question says 100円 or コインを1枚)* |
| SPEEDOMETER (English) | `options.speedKmh` | km/h or mph on the speedometer (Tachometer.cpp) |
| VS BONUS (cabinet 1) | `options.vsBonus` | the winner of a versus race plays the next race without paying (`VsBonus_IsEnabled`; `clCSSceneAccolade` sets the continue) *(measured: settings_check vsbonus: only cabinet 1's setting counts)* |
| ITEM BUTTON | `panel.itemButtonBlue`, `itemButtonRed` | which item buttons are read and lit (clInputJAMMA, ItemSelect: blue, red or both; TEST steps BLUE, RED, BLUE&RED). Red is the CANCEL button's input (JVS 0x200, `kRawGameMap_Raw0`), blue the item button's (0x2000, also DECIDE) *(measured: settings_check items: items used only with the buttons set)* |
| (*DEBUG DISPLAY) | `options.debugDisplay` | the debug overlay; would also skip the boot notice. Not a line of the page: it stands only in the second list of each GAME OPTIONS table, which `DrawLines` never reaches (it stops at the first empty entry), no TEST press sets it, and `GameBoot_Init` clears it at every start, so in this build the notice is always shown |

## Sound

Applied at boot (`BootDispatcher`):

- GAME volume (`sound.volume`, 0–15, default 12): the system and game volume,
  volume × 128 / 15 *(measured: testmode: 12 gave 102, ATTRACT 8 gave 68)*.
- ATTRACT volume (`sound.attractVolume`, 0–15, default 8): the attract loop.
  TEST steps both by one, 15 wraps to 0 *(measured: settings_check sound:
  GAME 0 and ATTRACT 15 gave 0 and 128 at the next start)*.
- `sound.soundMode` and `sound.soundOption`: the two stream buses'
  volumes. The announcer's level is `soundOption` × 2
  (`VoiceSystem_Init`, RaceVoice.cpp; voices.md).
- `sound.seGain` (default 0x55): x/128 on two categories of sound effects
  (ClSound.cpp).

## Card costs and opening hours

- `freeCard.buy`, `renew` (and `rewrite`, which no line sets): buying,
  renewing or rewriting a card costs no credit (CreditMgr.cpp); the purchase
  question then shows no price *(measured: settings_check cost, prices)*.
- `schedule.day[7]` (hour, minute; hour 0 for none): with the reader present
  and not switched off, it is switched off from 10 minutes before to 10
  minutes after the day's time, also just after midnight for the previous
  day's (`ServiceMode_UpdateScheduleGate`, `in_window`, Backup.cpp). The
  attract loop and the menu system check it. The page steps the hour 1–24
  then OFF, the minutes by 15 *(measured: settings_check close: in_window
  as described for 3,696 times of the week, midnight included; the reader
  goes off in the attract loop inside the window and on again after)*.

## Linked cabinets with different settings

Which cabinet's setting a linked versus game uses *(measured: mkgp2-pc
`port/tools/link_settings_check.py`, two linked copies, 2027-01-01)*:

- Cabinet 1's: VS BONUS (`VsBonus_IsEnabled` reads slot 0's broadcast) and,
  for ENG(A) cabinets, GAME MODE (above).
- Each cabinet's own: the price in coins or yen, the free card, the coin
  setting and free play (the system's, AmCoin), CAMERA, ITEM BUTTON,
  STEERING POWER, the volumes, the speedometer, CARD R/W and the closing
  times. A cabinet whose reader is off (CARD R/W OFF or inside its closing
  window) plays that versus game without its card while the others use
  theirs.
- The continue after a versus race is each cabinet's: those that pay (or
  get the VS BONUS) go on, in versus again while two are left; the others go
  back to the attract loop, and all link again for the next game.
- A cabinet with card play and one without do not agree on the coin
  mileage screen: the one without skips it (`clCSSceneCoinMilage` is done at
  once), the one with it waits for SYNC_COIN_MILAGE. Cabinet 1 got through
  in the run, but a cabinet 2–4 waits for cabinet 1's snapshot, which never
  comes: it stays on that screen until switched off (original_bugs.md).
  With all cabinets JPN this cannot happen (card play is always on); in
  ENG(A) it does when cabinet 1's CARD R/W is off and a cabinet 2's is on.
- There is no difficulty setting in the test menu.

## Not settings

The play stats, high scores and best times (`stats`, `names`, `times`) and
the card backup are kept in the same record but are not set from GAME
OPTIONS. DATA CLEAR (`BackupMemoryInitialize_Page`) asks NO / YES:
HI-SCORE INITIALIZE puts back the best times and names only, BOOKKEEPING
INITIALIZE the play stats only, BACKUP MEMORY INITIALIZE all settings and
records *(measured: settings_check clear)*. The play stats the pages show
are `g_playStats` (PlayStats.cpp) as last copied into the record; each race
adds to them *(measured: settings_check book)*. Coins put in but not played
do not outlive a restart: the boot asks `AmSys_Init` to clear the credits
(`clearCoin`, BootDispatcher.cpp) *(measured: settings_check credits)*.
