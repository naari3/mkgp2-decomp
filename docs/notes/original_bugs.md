# Bugs in the original game code

Places where the shipped game's code does something other than what it
plainly meant to do. Each was found while restoring the source and is also
noted in a comment at the place. The build is byte-identical, so the C here
does what the binary does.

How sure each entry is:

- **asm**: the instruction that makes the bug was checked in the target
  disassembly (build/GNLJ82/asm), or the effect is decided by control flow
  alone (a comparison, a loop bound, a call made twice). Not a misreading
  of ours.
- **reading**: the code is certainly what the binary does, but saying it is
  a bug depends on our reading of what a field or value means (a struct
  member's name, a resource's role). A wrong name on our side would change
  the verdict.

Not listed: unused fields, unused enum values, states never entered and
dead branches. They are harmless and are noted in the headers where they
occur. Code that is only odd (two branches doing the same thing) is in the
last section.

## Wrong results

| Function | File | What happens | Sure |
|---|---|---|---|
| `clEnemyThinkBoxVSsvr::CalcTargetSpeed` | clEnemyThinkBox.cpp | The rank check compares the kart's rank with itself, so it is never true. | asm |
| `clEnemyThinkBoxVSsvr::UpdateKart` | clEnemyThinkBox.cpp | Every kart picks from kart 0's item list. | asm |
| `clEnemyThinkBoxGrandPrix::CalcItemSpeedBonus` | clEnemyThinkBox.cpp | boostTimer and hitTimer belong to the think box, not the kart, so with several computer karts they count down once per kart each frame (the timers are at this+0x1C/0x24 in the target, and every kart's CalcTargetSpeed calls it). | asm |
| `clEnemyHitPress::Update` | clEnemyHitPosture.cpp | The timer starts at 30 and the third test repeats `e < 30` (probably 70 was meant), so only the first stage of the press reaction ever runs. | asm |
| `clEnemyRunInterface::CalcRivalAvoidance` | clEnemyRunInterface.cpp | Both wall probes write the same result, so only the second counts; a squared distance is compared with 1000. | asm |
| `clEnemyThink::UpdateItemEffects` | clEnemyThink.cpp | Wario's nose bomb starts the pen's timer; hanakusoTimer is never started. | asm |
| `clEnemyFace::Sort` | clEnemyFace.cpp | Swaps `order[]` but compares `dist[]` by position, so after the first swap it compares the wrong karts' distances. | asm |
| `clEFacePoly::~clEFacePoly` | EnmyFaceEffect.cpp | Releases `sFaceSprites[12]` (an empty entry) 12 times instead of entry i, so the face sprites stay loaded. | asm |
| `clEFacePolyEffect::UpdSlide` | EnmyFaceEffect.cpp | The pen's tilt, 210 or 150 (degrees), is passed to PSMTXRotRad, which takes radians: the target loads the floats 210 and 150 straight into f1. The pen ends up turned by about 152 or 314 degrees. | asm |
| `clCGameDN::HandlePhysics` | clCGameDN.cpp | Every branch that sets goalSteer gives 0, so the kart is not steered after landing. | asm |
| `clDNStartDino::UpdateVisible` | clDNStartDino.cpp | jointSet is never written, so the joints are looked up by name every frame. | asm |
| `FlowPanel::Open` | FlowPanel.cpp | A busy panel copies the entry to pending but leaves queued at 0, and nothing sets it, so the queued message is never shown. | asm |
| `EnemyItemList_Pick` | clEnemyParam.cpp | A list whose 8 ids are all -1 divides by zero (no shipped list is like that). | asm |
| `clCSSceneAccoladeTA::DrawResult` | clCSSceneAccoladeTA.cpp | The local k is never set, so whether the time digits restart depends on what the register holds. | asm |
| `clCrsDisp::UpdateMarkers` | clCrsDisp.cpp | SetPath packs kart indices into `order[]`, but this tests `order[i]` and then reads entry i itself. | asm |
| `clCrsDisp::Update` | clCrsDisp.cpp | Once hidden, it releases the map picture again on every later frame. | asm |
| `CalcEarnedCoins` | CoinMilage.cpp | Declared int but returns nothing (callers ignore it). | asm |
| `DigitPanel::Update` | clRecDisp.cpp | The slide-out hides only sprites 0-3 of its 10 and leaves the others active where the slide left them. | asm |
| `clRecDisp::Update` | clRecDisp.cpp | STATE_HIDDEN does not return, so the four label sprites are made active again every frame. | asm |
| `clRnkDisp::Update` | clRnkDisp.cpp | The last step sets slide (0.95 to 0.1) where scale was meant, then waits on scale, which is already done, so the final shrink never shows (the target's Set with count 5 goes to the counter at +0x24, the one STATE_SLIDE_IN steps). | asm |
| `clFRnkDisp::Update` | clFRnkDisp.cpp | The slide-out hides the face at once; the slide set up for it is never shown. | asm |
| `clCSSceneGetRace::Update` | clCSSceneGetRace.cpp | The fade-out clears the dark layer at once instead of fading it. | asm |
| `clRubStar::Refresh` | clRubStar.cpp | `wcsncpy(name, ..., 12)` into a 6-character buffer at r1+8; the frame's saved registers start at r1+0x1C, so a card name (or wcsncpy's zero padding) runs over them. | asm |
| `clRsContinueTaskBT::Update` | RsContinueTaskBT.cpp | CoinCounter::Update is called twice a frame during the coin count (two calls in the target), so its window animates at double speed. | asm |
| `DisplayContext::DisplayContext` | DisplayContext.cpp | Sets `current` up (colour 0xFF, scale 1) and then clears it to zero again. | asm |
| `ItemGround_QueryType` | ItemGroundProbe.h | Writes the ground normal through the address of the parameter, so the caller's Vec is never filled and the stack next to it is overwritten. | asm |
| `IsLocalSlot` | RankLog.cpp | The range test uses `&&` where `\|\|` was meant, so it is never true. | asm |
| `clStartNum::clStartNum` | types/clStartNum.h | `kind > 3 && kind < 1` is never true, so a bad kind is not corrected. | asm |
| `PathManager::UpdateAll` | PathManager.cpp | The "passed a kart" check compares entry i's rank with its own rank - 1, so the sound for a gained place never plays. | asm |
| `SprScene::Draw` | clCSSceneAttract.cpp | The off-screen test checks `x + hw < 0` twice and never the bottom edge (`y + hh` was probably meant). | asm |
| `Sprite::Preload` | sprite/Sprite.cpp | The data test is the wrong way round: it only passes a null data on, so it never preloads. | asm |
| `Console_PutRow` | miyazakiconsole.cpp | Never advances in the source string, so a row gets n copies of the first character. | asm |
| `clMiyoshi::~clMiyoshi` | clMiyoshiCardCreate.cpp | Tests `g_displayContext == 0` before deleting it, so it deletes only a null pointer and never frees the context. | asm |
| `card_unpack_legacy_dispatch` | CardSaveData_Parser.cpp | The overflow path returns before releasing pack. | asm |
| `NokoNoko_CheckHitAndKill` | nokonoko/NokoNoko.cpp | The early exit returns no value (whatever r3 holds, here pos). | asm |
| `PcbRole_PromoteToClientConfirmed` | clGame.cpp | No return value after the store (the only caller ignores it). | asm |
| `Resource_LoadTexUV` | SpriteHandle.cpp | The half texel is added to u twice and never to v. | asm |
| `clKPBubble::clKPBubble` | clKPBubble.cpp | The child limits are off by one (`k > 3` lets a fourth child write over pos); harmless while each joint has three children. | asm |
| smoke box table | dnBress.cpp | The box sizes are read two points past each list (probably `end[t] - start[t]` was meant), so the second row runs into the next table. | asm |
| `clCGameDemoYI::Draw` | clCGameDemoYI.cpp | Adds 20 to the top plane's x, y, z and d, where widening the frustum would add to the d of each plane. | asm |
| `clCGameDemoKP::Update` | clCGameDemoKP.cpp | The time test of the winds' fade-out is always true. | asm |
| operator new / new[] messages | MemoryManager_Alloc.cpp | The debug messages of the two plain operator new are swapped. | asm |
| `clFaceEffect::~clFaceEffect` | FaceEffect.cpp | Releases RES_NAMCAM_ICON (0x540), which the class never loads: the release is the only use of 0x540 in FaceEffect's code. | asm |

## Odd but harmless

| Function | File | What happens | Sure |
|---|---|---|---|
| `clCGameDN::PredictLanding` | clCGameDN.cpp | Both branches give the camera the same drift. | asm |
| `clEnemyRunInterface::KartCollisionCheck` | clEnemyRunInterface.cpp | ApplyHitMovement is called with scale 1, which leaves the position as it is. | asm |
| `clEnemyThink::Update` | clEnemyThink.cpp | The debug line's arguments are out of order (speed printed from the path number); the line is never shown in this build. | asm |
| `clEnemyThinkBoxGrandPrix::CalcTargetSpeed` | clEnemyThinkBox.cpp | CatchUpBonus and HoldBackBonus add their bonus only on the frame the pace state starts (each returns 0 unless the state is still free, and sets it). Maybe meant as a kick. | asm |
| `clCGameDemoDN::Update`, `clCGameDemoYI::Update` | clCGameDemoDN.cpp, clCGameDemoYI.cpp | The asin of the summed cross product is computed and thrown away. | asm |
| `clMnLabel::Update` | clMnLabel.cpp | The slide in jumps from -20 straight to -2 for its last step (both are constants in the target). Maybe meant. | asm |
| `acLibUpdateMedia` | acLib.cpp | Both arms of the `kind == 3` test reset the same way. | asm |
| `TaPassword_Build` | bitread/TaPassword.cpp | Fields 25-29 look meant as filler from the clock, but the masks leave them 0. | asm |
| `AmCoin_GetCreditString` | triforce/amcoin.c | Builds the text with `sprintf(StrBuf, "%s...", StrBuf)`, reading and writing the same buffer (undefined in C, works with this library). | asm |
| `AmJvs_GetErrorStats` | triforce/amjvs.c | Accepts node 16 (`cmpwi 0x10`, branch if greater) although there are 16 nodes, 0-15; node 16 would read past the table. The game only asks for nodes it found, at most 15. | asm |
| `BackupLoadHeader` | triforce/ambackup.c | The header check ends in `&& hdr == NULL`, so it never fails. Only used without a layout, which this game never does. | asm |
| `BackupWriteSlot0` and the other record calls | triforce/ambackup.c | Accept channel 1, but there is only one backup channel (one BackupInfo, one entry pair). Every caller passes 0. | asm |
| `AmSys_Init` | triforce/amsys.c | Bit 0 of the keep option clears the slots' credits when set, while bits 1-3 clear the other counts when not set. Never reached in this game: BootDispatcher's block (its BootError is these options) sets clearCoin, so every slot is cleared at start. | asm |
| `AmSys_StartNetThreads` | triforce/amsys.c, amnet.c | Hooks AmSys_QueueIrq into the network code (Net_SetIrqHook), but nothing calls that hook, and the interrupt thread's message queue is never read: the thread waits in Net_WaitIrq instead. | asm |
| `BaseReq_UartConfig0` | triforce/jvsio.c | Puts 3 setting bytes in the packet but gives its length as 2 (the other baseboard commands give the real count). Whether the board reads 2 or 3 is not known. | asm (effect: reading) |
| `DriveBehavior::ApplyDriveType` | clEnemyHitPosture.cpp | Sets the yaw bias again every frame, after the step set it when it started; for the veer steps it is the same value, and the weave steps build on it, so nothing changes. | asm |
| `ReleaseFacePalettes`, `~clEFacePoly` | EnmyFaceEffect.cpp | Release a palette slot only when its free flag is set, and nothing sets it; but nothing fills the slots either (the only other code that touches the block is __sinit, for sPosA/sPosB), so nothing is lost. | asm |
