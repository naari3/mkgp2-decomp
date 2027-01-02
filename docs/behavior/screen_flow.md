# From the coin to the next race

The order of the screens: inserting coins, the menus, the race, the result
and continuing. Read from the code; names are those in the source on
2026-12-30. The linked-cabinet side of the menus (who waits for whom) is in
link_versus.md; the time-attack ghost is not covered here.

## Scenes

`main` (src/game/main.cpp) hands the scene table `g_sceneDefs` to
`FlowDispatcher` (src/game/FlowDispatcher.cpp). Each frame it runs the scene's
`Update`, which returns the next scene (`SCENE_*`, include/game/clJobRunner.h)
or `FLOWJUMP_STAY`. The game starts in scene 3, "kart2" (`clFlow`), or in the
test mode when the boot asked for it. The scenes a player goes through:

```
kart2 (clFlow: the menus)
  -> GameMain (GameMode_DispatchSceneInit, src/game/clGameMain.cpp)
       a race: clGameSingle (GP), clGameTimeAttack, clGameBattle (VS)
       a challenge cup: ChallengeDemo_Create -> the mini game (clCGame*)
  -> result (clResult, src/game/clResult.cpp)
  -> kart2 again, or GameMain for the cup's challenge game
```

`clResult::Update` goes to GameMain again only when the accolade showed the
challenge game (`RoundResult::challengeShown`; `g_cupId` moves 8 on, to the
cup's challenge). The others ("Game", the developer scenes) are for the
debug menu.

## The menus (clFlow)

`clFlow` (src/game/clFlow.cpp) runs one step at a time (`FLOW_*`): the
step's `Update` returns the next one and `clFlow::OpenChild` makes it. Every
frame it also takes coins, steps the card session (`CardSession_Step`) and
lights the button lamp. `FLOW_FINISHED` ends the menus and starts the race.

| Step | Class (file) | Goes to |
| --- | --- | --- |
| title | `clFlowTitle` | paid with Cancel held, or when `PcbSync_CountJoinedPcbsAdvancedKarts()` is 1: card (GP); else entry. Timer out: the figure screens, when another cabinet waits |
| entry | `clFlowEntry` | card, once every linked cabinet has joined or time is up; versus when the cabinet has a role (`g_localPcbRole`), else GP |
| figure, figure BT | `clFlowFigure`, `clFlowFigureBT` | the attract screens while another cabinet is in its entry; title when time is up, card or entry when paid |
| card | `clFlowCard`, `clFlowCardCheck` | reads or creates the card, then class |
| class | `clFlowClass` | sets the class (`g_ccClass`) and, alone, GP or time attack; then character |
| character | `clFlowChara` | kart when the character has another kart unlocked; else the camera (always in versus and without a card), or, with a card whose photo setting is off, straight to cup (GP) or course (time attack) |
| kart | `clFlowKart` | the camera, cup or course in the same way |
| camera | `clFlowNamcam` | cup (GP), course (time attack), the versus course select (VS) |
| cup | `clFlowCup` | round |
| round | `clFlowRound` | item select on an item-select round with a card (`IsItemSelectAllowed`), else the GP "please wait" |
| course, course BT | `clFlowCourse` (flow_course.cpp) | time attack: TA "please wait"; versus: item select with a card, else the roulette |
| roulette | `clFlowRoulette` | GP or VS "please wait" |
| item | `clFlowItem` | VS or GP "please wait" |
| please wait | `clFlowGpPlease`, `clFlowTaPlease`, `clFlowBtPlease` | finished |

*Measured: flow*: without a card, GP went title > card > class > chara >
camera > cup > round > GP please > finished, and time attack title > card >
class > chara > camera > course > TA please > finished.

Without a card, and on a round that is not an item-select round, the
round's three items come from `g_roundItemTable` (`IsItemSelectAllowed`,
src/game/ItemSelectAllowed.cpp); see
item_roulette.md.

## The result

`clResult` picks a result flow by mode; each runs one screen at a time:

- GP, `clResultType00` (src/game/clResultType00.cpp): the accolade (only
  after a race that reached the goal), a new title (`has_title_changed`), the
  coin mileage, "new race unlocked" (`clCSSceneGetRace`, when the rank
  improved and it was not the last round), the ending when there is one,
  then the continue (`clRsContinueGP`), and game over when not continued.
- Time attack, `clResultType01`: TA accolade, new title, coin mileage,
  continue (`clRsContinueTA`), game over.
- Versus, `clResultType02`: accolade, coin mileage, continue
  (`clRsContinueBT`), game over.

## Continuing

A continue paid for on the result (`RsContinue00.cpp`,
`clCSSceneNextRace.cpp`, `clCSSceneAccolade.cpp`, `RsContinueTaskBT.cpp`)
sets `g_continueChosen`, and the next `clFlow` starts later than the title
(`clFlow::clFlow`):

- after versus (`g_continueAsBattleGuest`, RsContinue00.cpp,
  clCSSceneNextRaceBT.cpp): the class select, switched to GP when no other
  cabinet is left (`CountPeersWithRole(-1) == 1`); any other continue from
  versus also goes to the class select, as GP;
- after a cleared GP round (`g_continueAfterGpClear`): the cup select when
  the cup's stage is cleared (`PlayerData_IsCurrentCupStageCleared`), else
  the round select;
- otherwise: the character select.

In GP (cups MR to DN), while the cup's last round is not yet cleared, a
continue keeps the cup and round for the next play (`RoundResult::SetNext`,
RsContinue00.cpp). Without a
continue, game over ends the play and the next `clFlow` opens on the title.

The GP continue screen (`clRsContinueTask`, RsContinue00.cpp) counts down
1200 frames (`g_countdownFrames`, 20 s) with the cursor on yes. Yes with the
credit paid plays on; yes without it shows the coins still needed. When the
credit becomes complete while the cursor is on no, the cursor moves back to
yes by itself (`ChooseYes`); a screen that opens with the credit already
there does not do that. The countdown running out on yes moves the cursor to
no and closes (`ChooseNo`). A race lost on time (`clGameSingle::CheckTimeUp`)
ends on the same continue screen
*(measured: mkgp2-pc reach_check `jpn_timeup` and `jpn_timeup_coin`: the time
limit cut to 5 s, fifth place, the continue screen; one coin for the first
play, no chosen, two coins in: the cursor went back to yes, yes played the
round again; both under the main.dol checker without a difference)*.
