# Bugs in the original game code

Places where the shipped game's code does something other than what it
plainly meant to do. Each was found while restoring the source and is also
noted in a comment at the place. The build is byte-identical, so the C here
does what the binary does.

How sure each entry is:

- **asm**: the instruction that makes the bug was checked in the target
  disassembly (build/GNLJ82/asm), or the effect is decided by control flow
  alone (a comparison, a loop bound, a call made twice), and where it
  depends on data, the data was read from the DOL or the disc. Not a
  misreading of ours.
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
| `clEnemyThinkBoxGrandPrix::CalcItemSpeedBonus` | clEnemyThinkBox.cpp | `boostTimer` and `hitTimer` belong to the think box, not the kart, so with several computer karts they count down once per kart each frame (the timers are at this+0x1C/0x24 in the target, and every kart's CalcTargetSpeed calls it). | asm |
| `clEnemyHitPress::Update` | clEnemyHitPosture.cpp | The timer starts at 30 and the third test repeats `e < 30` (probably 70 was meant), so only the first stage of the press reaction ever runs. | asm |
| `clEnemyRunInterface::CalcRivalAvoidance` | clEnemyRunInterface.cpp | Both wall probes write the same result, so only the second counts; a squared distance is compared with 1000. | asm |
| `clEnemyThink::UpdateItemEffects` | clEnemyThink.cpp | Wario's nose bomb starts the pen's timer; hanakusoTimer is never started. | asm |
| `clEnemyFace::Sort` | clEnemyFace.cpp | Swaps `order[]` but compares `dist[]` by position, so after the first swap it compares the wrong karts' distances. | asm |
| `clEFacePoly::~clEFacePoly` | EnmyFaceEffect.cpp | Releases `sFaceSprites[12]` (an empty entry) 12 times instead of entry i, so the face sprites stay loaded. | asm |
| `clEFacePolyEffect::UpdDrawing` | EnmyFaceEffect.cpp | The pen's tilt, 210 or 150 (degrees), is passed to PSMTXRotRad, which takes radians: the target loads the floats 210 and 150 straight into f1. The pen ends up turned by about 152 or 314 degrees. | asm |
| `clCGameDN::HandlePhysics` | clCGameDN.cpp | Every branch that sets goalSteer gives 0, so the kart is not steered after landing. | asm |
| `clDNStartDino::UpdateVisible` | clDNStartDino.cpp | `jointSet` is never written, so the joints are looked up by name every frame. | asm |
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
| `LegacyCardData::Unpack` | CardSaveData_Parser.cpp | The overflow path returns before releasing pack. | asm |
| `NokoNoko_CheckHitAndKill` | nokonoko/NokoNoko.cpp | The early exit returns no value (whatever r3 holds, here pos). | asm |
| `PcbRole_PromoteToClientConfirmed` | clGame.cpp | No return value after the store (the only caller ignores it). | asm |
| `Resource_LoadTexUV` | SpriteHandle.cpp | The half texel is added to u twice and never to v. | asm |
| `clKPBubble::clKPBubble` | clKPBubble.cpp | The child limits are off by one (`k > 3` lets a fourth child write over pos); harmless while each joint has three children. | asm |
| smoke box table | dnBress.cpp | The box sizes are read two points past each list (probably `end[t] - start[t]` was meant), so the second row runs into the next table. | asm |
| `clCGameDemoYI::Draw` | clCGameDemoYI.cpp | Adds 20 to the top plane's x, y, z and d, where widening the frustum would add to the d of each plane. | asm |
| `clCGameDemoKP::Update` | clCGameDemoKP.cpp | The time test of the winds' fade-out is always true. | asm |
| operator new / new[] messages | MemoryManager_Alloc.cpp | The debug messages of the two plain operator new are swapped. | asm |
| `clFaceEffect::~clFaceEffect` | FaceEffect.cpp | Releases RES_NAMCAM_ICON (0x540), which the class never loads: the release is the only use of 0x540 in FaceEffect's code. | asm |
| `clFlowCourse::Update` | flow_course.cpp | STATE_VS_SHOW_PICK tests the local `selection > 8` to decide whether the agreed row starts from the second page. Course 8 is on the second page, so a cabinet whose own choice was course 8 (page already scrolled) starts the chosen row 640 pixels to the right of where it was drawn (the target compares this+0x8, selection, with 8 and branches on ble; UpdateRemoteIcons tests `selection >= 8` for the same page). | asm |
| `clFlowRound::CreateTile` | clFlowRound.cpp | Flips the selected tile's 10-pixel (chosen: 15) offset for `j == 2 \|\| j == 4`, but the tiles are 0-3, so only tile 2 is flipped: tiles 0 and 2, both in the upper row (y 200), move in opposite directions (the target compares j with 2 and then with 4). | asm |
| `clFlowClass::TickConfirm` | clFlowClass.cpp | Passes the flags selectedSpecial (cursor on 150 cc) and indicatorStarted (set from frame 10 of a solo game) to SpriteHandle_Destroy as if they were handles, so with either set it clears keep and hasCallback of sprite handle 1, which belongs to whatever sprite took the first pool entry. | asm |
| `ItemSelectState::ItemSelectState` | clFlowItem.cpp | Creates sprites[0] and [1] only, then hides all five: sprites[2..4] are -1, and GetHandle's `(h - 1) % 500` gives index -2, so SpriteHandle_SetActiveFlag clears the byte at g_SpriteHandlePool - 0xF0 (g_spriteResRefCounts + 0x870, a resource's use count) and SpriteHandle_RecomputeCull reads that entry's dirty byte (and redraws its corners when set). The PC port keeps this data in the console's order, so it does the same. | sanitizer (gfx build, item select with a card, 12-30) |
| `OldCardRewrite::EjectFailed` | flowcard/old_card_rewrite.hpp | An empty dispenser during the eject sets the error text but not errCode, and the constructor never sets errCode (it stores +0x21 and +0x2C, not +0x24), so the error screen's "E" line shows whatever the allocation held, if not 0. CardRenew and NewCardBuy start errCode at 0. | asm |
| `FlowTimer_UpdateDigits` | clFlow.cpp | Picks ring sprite 0 when the previous second is `< -1`, but it is -1 before the first second shown and never lower, so ring 0 (anim 0xA6) is never used (`cmpwi -1`, `bge` in the target). | asm |
| `clFlow::Draw` | clFlow.cpp | The screen fade passes 255 and 255 - level * 25 to SprSlot_SetColor, which takes 0-1 and multiplies by 255; converted to a byte, the colour becomes 1 (black) and the alpha 1, 26, 51, ... 126 as the fade level rises, instead of the white the arguments ask for (fctiwz, then stb of the low byte). | asm |
| `clLiveTest::~clLiveTest` | clLiveTest.cpp | Tests `g_displayContext == 0` before deleting it, as clMiyoshi does, so it deletes only a null pointer and the context stays. | asm |
| `clTestMode::~clTestMode`, `BootPCBCheck_Exit` | clTestMode.cpp, PCBCheck.cpp | The same `g_displayContext == 0` test before the delete: the context is never freed (the next DisplayContext_Ensure finds it and reuses it). | asm |
| `clCSSceneCardBrowse::DrawBasicData` | clCSSceneCardBrowse.cpp | The first ring after a volume change sets its scale and alpha only below 20 frames; on frames 20 to 24 of the 25 it is drawn with uninitialised values (that path skips both writes and passes f29 / f28 as they came in). | asm |
| `TaPassword_GetRecord` | bitread/TaPassword.cpp | Reads the time from fields 12-17, but TaPassword_Build writes its six digits to fields 11-16; and like the other getters it reads the bits after the shuffle and rotation, so the debug print's values are scrambled. | asm |
| `MiyazakiConsole_FxPlayerMenu`, `MiyazakiConsole_VoicePlayerMenu` | mapobject/clMiyazaki.cpp | The debug sound players start the pitch at 0x2000 but step it with `(pitch ± 0x40) & 0xff`: the first left or right press drops it to 0xC0 or 0x40 and it can never get back above 0xFF (clrlwi 24 in the target). | asm |
| `MapDebug_OnFileMenu` | mapobject/clMiyazaki.cpp | The model viewer's "Symbol Select" list leaves out `scene_data`, but the choice is matched against the archive's symbol numbers with it counted: every symbol after `scene_data` shows the one before the chosen one. On the disc (checked 12-29) every archive has `scene_data`; in 1827 of the 1917 root .dat files it is the last public symbol, so nothing changes there, but in the 90 kart files (cart_*.dat) it is the first: each choice shows the symbol before it and the first shows none. | asm |
| `clCSPartsRanking::Update` | clCSSceneAttract.cpp | The attract ranking page draws the short course's normal-direction record in both its normal and reverse rows (the time and entry are not fetched again for the reverse row); the long course's rows fetch reverse 0 and 1 (three fetches in the target). | asm |
| `clCSPartsTitle::Update` | clCSSceneAttract.cpp | Computes the fade-in alpha for the first fade frames and then overwrites it at once with 0 (or the fade-out value): the attract title page never fades in, it starts fully shown. | asm |
| `clItemViewer::Update` | ItemViewer.cpp | Stepping the item number past the last coin model wraps it to 0, and the next check (`item <= 0`) turns 0 back into the last coin: going forward sticks at the last coin and item 0 is never shown. | asm |
| `NextWnd::Count` | csSceneCoinMilage.cpp | The fade-out test is `timer >= 250 && timer >= 260` (probably `timer < 260` was meant) and its alpha `1 - timer / 10` (probably `(timer - 250) / 10`): it runs only on frame 260, the frame that closes the window, with a negative alpha, so the coins-to-go count vanishes instead of fading. | asm |
| `clResultType00::Leave` | clResultType00.cpp | After the coin mileage, the branch to the new-race screen calls `g_flashFx->FadeOut()`, but the step ends with `g_flashFx->Hide()` in every case, so the backdrop disappears at once instead of fading. | asm |
| `clMnHandleTask::Update` | clMnBackTask.cpp | The wheel prompt steps through kHandleAnimSteps up to frame 116, but its counter wraps at 60, so the second half (the wheel turning the other way, pictures RES_SEL_WHEEL_0 + 1, + 0 and + 6) never shows. The pedal prompt's 120-frame cycle for the two-pedal types suggests 120 was meant (`cmpwi 0x3c` in the target). | asm |
| `JvsRx_DecodeReplies` | triforce/jvsio.c | A JVS reply whose report byte is 2 (parameter error) carries no data, and the walk over the replies skips only that byte when `rlen[count] != 0`; but count is the byte offset in the reply, so it tests some other command's length, or a byte past the 31 lengths (`lbzx` from rlen + count in the target); when that is 0 it steps by the full reply length: every later reply of that node is read from the wrong place. Only after an I/O board reports a parameter error. | asm |
| `JvsRx_DecodeReplies` | triforce/jvsio.c | An empty reply packet (length 0) sets `status[node] = 1` before node is taken from the packet's command byte, so it marks the node of the previous packet; in the first packet node is never set (r29 as it came in), and the byte write goes to `status[r29 & 0xFF]` on the stack, past the 16 entries when r29 is large. | asm |
| `KoopaFireball::HitsPlayer` (clCGameKP) | clCGameKP.cpp | Sets `offset.y` to 0 for the test across the ground (0 stored at r1+0xC) and then takes `pos.y - offset.y` for the height test, so only the height of the kart itself counts (below 5), not how far above or below it the flame is. | asm; the intent is a guess |
| `BiribiriObstacles::Update` (clCGamePC) | clCGamePC.cpp | The electric hum plays when `dist` (f26) is 0 or more, but `dist` is only set from the second untouched gate on; the first one sets `best` (f27). With one or no untouched gate left, the test reads whatever the caller had in f26, so whether the hum goes on or stops is left to chance. | asm; which of the two was meant is a guess |
| `Item_SealMissile_ClampOn` (the cans) | Item_SealMissile.cpp | The cans start a timer of 1200 frames on the kart they hit, but 10 frames in it is set to 0 whether or not the kart was struck by another item (`CheckShakenOff`), so they always fall off at once; `shaken`, set only for a struck kart, is never read. | asm; how long they should stay is not known |
| `Item_JigenBakudan_HeldAndHoming` (`GetPlaceOnHead`) | JigenBakudanItem.cpp | The height of the bomb or virus above the target's head is scaled by the size of the kart that threw it (0x98), while its own size follows the target (0x9C). Shows only when one of the two is grown or shrunk. | asm |
| `Item_Banana_HeldThrown` | BananaTriple.cpp | After a kart is hit, blocks or deflects the banana, `RaceVoice_OnItemHeld` is called without asking whether the kart held it (the other items ask `hit == ITEMCOLL_HELD`). It overwrites what the call just before it noted (hit, blocked or deflected), so the announcer always takes a banana for a held one. | asm |
| `Item_BananaTrain_Trail` | Item_Tick_BananaTrain.cpp | When a car of the train hits a kart, the announcer calls ask for the target of the train itself, which never gets a place in the tracker, instead of the car's. They get no kart and do nothing, so a hit by the train is never called. | asm |
| `Item_NebanebaOil_Active` | NebanebaOilItem.cpp | The landed oil has code for a second object, a pool of radius 25 that karts slip on (`SpreadPool`, `CheckPool`, kind ITEM_NEBANEBA_OIL_HIT), but nothing ever makes that object: `child` is only read and cleared. So the pool is only drawn (`Effect_OilPool_Update`) and only a kart that meets the blob itself is hit. | asm: the unit has no call that makes an item |
| `Item_Pooka_TickFallFade` | Item_Pooka.cpp | Follows the ground's height only when `directHit` is set, which only a kart hit does, and that has another reaction. A Pooka that falls or runs out of time keeps to its own height; the other items follow the ground. | asm |
| `Item_HighBeam_UpdateBeam` | HighBeamItem.cpp | With a wall less than 5 in front of the lamp the nearer light spot on the ground is neither moved nor hidden: it stays where the last frame put it. | asm |
| `Effect_GlowTrail_Update` | DrawEffectHitFx.cpp | A glow of the trail that is farther from the item than its limit should be pulled back to the limit, but its offset is scaled by `1 / limit` instead of `limit / magnitude`, so it lands `magnitude / limit` units away: right by the item. | asm |
| `DrawEffect::Kakukaku_FollowItem` | DrawEffectSmokeFx.cpp | The two glows of the kart part items get a rising, swelling motion and an alpha worked out for them, and then their alpha is set to 0 whatever it was. Only the smoke is ever seen. | asm |
| `DrawEffect::Kakukaku_FollowItem` | DrawEffectSmokeFx.cpp | For the effects at the rear wheels (variant 0) the factor for how far the smoke is moved toward the camera is never set: it is whatever f28 held in the caller. | asm |
| `KartFx_LandSmoke_Update` | DrawEffectKartFx.cpp | `(!outer * (size * random)) ? 0.4f : 0.45f`: the brackets are missing, so the size given to each puff of a landing (0.5, 1 or 1.6, dealt out at random by `DispatchLandingFx`) and its random factor only decide between two constants. All puffs of a ring are the same size. | asm |

## Reads and writes outside an array

Found by the PC port's sanitizer build (mkgp2-pc docs/port/sanitize.md),
which plays every course. What sits next to the array decides what the
game reads or writes, so each entry names it: the console's address and the
value there in main.dol. The PC port places the game's data at the same
distances, so it reads and writes the same neighbours and behaves the same.

| Function | File | What happens | Sure |
|---|---|---|---|
| `ClStream_PlayStereo` | clstream/ClStream.cpp | With no free stream (`i` or `j` is -1, an unsigned int) the error path sets `g_ClStreams[-1].state` to 0: the `stbx` at index -1 × 0x78 writes the byte at 0x806786A0, which is `g_soundVoices[28].category` (ClSound.cpp, 0x1C a voice). Happens when the result and accolade music start while the streams are busy. | asm |
| `ItemClass_LookupBounded` | ItemClassTable.h (KartItem.cpp `ItemStateMachine`) | With no item (-1) it returns `&g_itemClassTable[-1]` (0x8041CB94, which is `__vt__15clHidaka_test00`), and `targetPick` there is the byte 0x80 (-128), every frame. The value is used only when the item id is 0 or more, so nothing changes. | asm |
| `ResourceTable_Find` | ResourceTable.cpp | The cache starts at key -1 and index -1, so id -1 gives `&kResourceTableMain[-1]` (0x804221E0, inside `g_tlutNameIds`). `ResourceTable_GetSizeXY` reads its size as the words 9 and 10 (floats of about 1e-44); seen from `ResCtrl::IsOnScreen` for the coin mileage item window. | asm |
| `HitMessageOverlay_Show` | HitMessageOverlay.cpp | `g_hitCharaSE` has 11 entries. For Waluigi (11) and Mametchi (12) it reads the next table, `g_hitMessageScales` at 0x80328BC4: 0x3FA66666 and 0x3F800000 (1.3f and 1.0f). `SoundMgr_Play` masks them to 0x07A66666 and 0x07800000, both above its 0x1EA sounds, so those two have no hit voice. | asm |
| `clDNFlash::clDNFlash` | clDNFlash.cpp | Clears 20 entries of `counts[9]`, the other 11 words are the first words of `points`, which are filled afterwards. | asm |
| `sRankKeys` | FaceEffect.cpp | The static initializer copies `sRankKeys[26].value` (one past the end) into entry 25. That word is 0x804EE36C, `__vt__12clFaceEffect` + 4, which is 0. | asm |
| `clFaceEffect::UpdateSpecial` | FaceEffect.cpp | For mode -1 (`FACEMARK_NONE`) it draws `kModeRes[-1]`, the word in front of the table: `kEmblemRes[3]`, resource 0xC27, drawn with the alpha of the faded mark (0). | asm |
| `TextManager::ApplyAlign` | TextRenderer_Draw.cpp | For an empty text it tests `glyphs[-1]`, the low half of `color` (+0x22). Only the empty text's start x depends on it. | asm |
| `Item_OjamaScreen_Render` | DrawEffectSpriteFx.cpp | Binds its local `m34` to the sprite's model (`BindMatrixSource`); the next frame's `SpriteSlot::TickAnim` reads the dead stack frame through it before Render binds again for drawing. What it reads is whatever the stack holds then. | asm |
| `ChoicePanel::PlaceTexts` | ChoicePanelInline.h | `Sprite::Sample` leaves the sample untouched when the animation has no joint 0x23E5 / 0x1ECD (the card read panel and the continue panel), so the label alpha comes from an uninitialised stack value. The PC's stack holds other values, and float to int of such values differs from 2^31 on (the PowerPC saturates, x86 gives 0x80000000). | asm |
| `TaPassword_Build` | bitread/TaPassword.cpp | The seed is `(unsigned)(1000 * milliseconds of OSGetTime())`. The time base counts from 2000-01-01, so the value is always far above 2^32 and the conversion (`__cvt_fp2unsigned`) gives 0xFFFFFFFF: the seed never varies. | asm |
| `course_update::PeerCourse` | flow_course.cpp | A peer's round 127 (all bits of the round field) indexes `g_courseRowLayouts[127]` at 0x8049BBCC: x is 0 (the word in front of `__vt__10clFlowKart`) and y the word 0x801D8284. The icon is then hidden (127 / 8 is not the page shown), so only its position is odd. Seen in linked versus; whether a cabinet sends 127 there is not known. | asm |
| Items on Waluigi and Mametchi: `Item_Pie_SplatOnFace`, `Item_JigenBakudan_HeldAndHoming`, the tarai's fall and `KartFx_Star_Update` | PieItem.cpp, JigenBakudanItem.cpp, TaraiItem.cpp, DrawEffectKartFx.cpp | Their per-character tables have 11 entries, but `KartDriver::GetCharaIndex` gives 11 for Waluigi and 12 for Mametchi (the pump's and the rabbit ears' tables have all 13). The tables are on the stack, so the entries read are what follows there: for the bomb the saved r28 and r31 (0x100 and 0x10C(r1)), for the pie the first two cells of the `inverse` matrix, which only the first frame fills. The bomb's pointers read as floats of nearly 0, so it sits lower in the head. `kMameBlockCharacterLift` (objview/Item_MameBlock.cpp) has 12, and Mametchi reads `g_kartMovementUnusedScales[0]` behind it, 1.0. | asm; not seen in a run |

## Odd but harmless

| Function | File | What happens | Sure |
|---|---|---|---|
| `clCGameDN::PredictLanding` | clCGameDN.cpp | Both branches give the camera the same drift. | asm |
| `clTestMode::OperationTime_Page` | clTestMode.cpp | Divides the play seconds by the play count (`divwu`) before it checks the count for 0, so with no play counted yet it divides by zero (undefined result on the PowerPC, no trap); the average is then set to 0. The PC port's sanitizer build reports it on the test menu's operation time page. | asm |
| `NameCheck_ScanBannedWords` | clGame.cpp | When it splits the card name into runs of one character class (`parts[5][5]` at r1+0x30), a run of five characters ends with `parts[part][5] = 0`, one past the run's row; that is `parts[part + 1][0]`, still 0, and with five characters there is no next run, so nothing changes. The PC port's sanitizer build reports the index (a card name of five letters of one kind). | asm |
| `KartDriver::ItemStateMachine` | KartItem.cpp | When an item pose ends (`currentState` back to `KARTANIM_NONE`, -1) the player's kart drives its second skeleton from `parts[currentState]`, which is `parts[-1]`: the word before the array, `ponytail` (0x20). For every character but Peach that is null, and `DriveAnimAndSkin` then uses the skeleton's own animation; for Peach the ponytail model's animation row is attached for that blend. The PC port's sanitizer build reports the index in versus races with items. | asm |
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
| `AmSys_Init` | triforce/amsys.c | Bit 0 of the keep option clears the slots' credits when set, while bits 1-3 clear the other counts when not set. Never reached in this game: BootDispatcher's options set clearCoin, so every slot is cleared at start. | asm |
| `AmSys_StartNetThreads` | triforce/amsys.c, amnet.c | Hooks AmSys_QueueIrq into the network code (Net_SetIrqHook), but nothing calls that hook, and the interrupt thread's message queue is never read: the thread waits in Net_WaitIrq instead. | asm |
| `BaseReq_UartConfig0` | triforce/jvsio.c | Puts 3 setting bytes in the packet but gives its length as 2 (the other baseboard commands give the real count, except BaseReq_GetBoardInfo, which gives 0 for its 4 bytes). Whether the board reads 2 or 3 is not known. | asm |
| `DriveBehavior::ApplyDriveType` | clEnemyHitPosture.cpp | Sets the yaw bias again every frame, after the step set it when it started; for the veer steps it is the same value, and the weave steps build on it, so nothing changes. | asm |
| `ReleaseFacePalettes`, `~clEFacePoly` | EnmyFaceEffect.cpp | Release a palette slot only when its free flag is set, and nothing sets it; but nothing fills the slots either (the only other code that touches the block is __sinit, for sPosA/sPosB), so nothing is lost. | asm |
| `clFlowRound::clFlowRound` | clFlowRound.cpp | Preloads the cup panel `kCupPanelResIds[row][0]`, where row is the cup's place in the course select order (g_cupRoundResRow, which indexes the other tables), but shows `kCupPanelResIds[g_cupId - 1][level]`: the preload is another cup's locked panel, and the shown one is loaded when first drawn (the target indexes the table with the same register as s_roundRes, the row times 6). | asm |
| `NameEntry::Commit` | flowcard/name_entry.hpp | The loop that clears trailing full-width spaces of the default name starts at buf[5], the terminator 0, so it stops at once (the target's unrolled compares start at r1+0x12, buf[5]). The default names have no such spaces, so nothing changes. | asm |
| `clFlowRoulette::Update` | clFlowRoulette.cpp | The reels' intro height is `160 + 45 * (float)(intro / 8)`: integer division, so they stand still and jump 45 down on frame 8 while the alpha (a float division) fades smoothly; probably meant to slide. | asm |
| `clCSSceneCardBrowse::Update` | clCSSceneCardBrowse.cpp | Turning to the item page sets `count = selItem = k = 0` and then picks the first unlocked item only `if (selItem < 0)`, which is never true: the cursor always starts on slot 0, locked or not. | asm |
| `clCSResultChallenge_Load` | clCSResultChallenge.cpp | Skips the score texts for challenges 9 and 6, but the record panel (and the {0, 0} rows of g_challengeScoreTextIds) leave out 1 and 6: there is no challenge 9, and challenge 1 loads text 0 twice (`cmpwi 9`/`cmpwi 6` here, `cmpwi 1`/`cmpwi 6` in the record panel). | asm |
| `DbgMenu_DrawAll` | miyazakiconsole/DbgMenu.cpp | Places a popup at the cursor with `cursor > n - 4` for the scrolled-to-the-end case, where Menu::Draw scrolls from `cursor + 4 >= count`: with the cursor on the fourth line from the end of a long menu the popup is one line too high. | asm |
| `clMapEffectPC::Update` | mapeffect/mapeffect.cpp | `done = SoundMgr_PlaySE(SE_AMBIENCE_PC); done = 1;`: the result is overwritten, so a refused start is never retried. | asm |
| `clMapEffectKP::clMapEffectKP` | mapeffect/mapeffect.cpp | Course variant 0 tests the long round and the game mode and does nothing either way; variant 2 adds the trap on both branches of its long-round test. | asm |
| `clCSPartsNamco::Draw` | clCSSceneAttract.cpp | Ends with `tex.Save()` where the Nintendo logo's copy of the same code calls `tex.Restore()`: the Namco logo leaves its orthographic projection, viewport and scissor in place for whatever draws next (both calls are to Save in the target). | asm |
| `clStaffrollTask::clStaffrollTask` | resultscene/resultscene.cpp | Preloads the other region's copyright picture (RES_ED_COPYRIGHT in English, RES_ED_COPYRIGHT_E in Japanese, where the "play" and "produced by" pictures follow the region); nothing draws any of the six. Checked 12-29: kResourcePathTable gives ids 856..858 (the `_E` ones) e_sp_ed1.tpl and 2263..2265 sp_ed1.tpl, so the copyright picture comes from the other region's file; each of the six ids appears once in the code (`li` in this constructor) and in no other table entry. | asm |
| `clMrrItemEffect::Draw` | clMrrDisp2.cpp | Returns 1 on both branches of its end test, so clMrrItem::Draw never frees the finished burst: it stays, invisible at alpha 0, until the item icon goes. | asm |
| `clMrrFace::DrawItemPanel` | clMrrDisp2.cpp | Calls DrawCaution twice with the same arguments, so the caution mark is drawn and stepped twice a frame. | asm |
| `clMrrDisp2_Load`, `ReleaseRivalResources` | clMrrDisp2.cpp | The release leaves out RES_CP_FACE_MARIO, the only picture the load adds that it does not release. | asm |
| `clSpriteViewer::Update` | clSpriteViewer.cpp | The service button sets the id back to 0 without reloading the sprite, so the text says 00000 while the old picture stays. | asm |
| `DisplayContext::DrawEntry` | DisplayContext.cpp | `case 0x8140` (the Shift-JIS full-width space) on a `char` never matches, so that space goes through the default branch and is drawn as an empty glyph instead of only advancing. Same width, so nothing shows. | asm |
| `clMapAnimManager::SeekMapAnims` | MapAnim.cpp | The range check is `group >= buckets[group].size()`: it reads the group's list before checking the group and compares the group number with that list's length instead of with the 32 groups. The only callers (dnBress.cpp) pass group 0, which passes whenever the list is not empty. | asm |
| `clEzNamCamDebug::Draw` | clEzNamCam2.cpp | The four setting lines are all printed at row 0, so they overwrite each other, and "PHOTO SCALE" prints g_namCamFrameScale like "FRAME SCALE". Debug screen only. | asm |
| `clEnemyItemDegu::Equip` | clEnemyItemDegu.cpp | Sets the use cooldown from g_deguItemCooldownSecs (seconds * 60 + 120) and then overwrites it with 60, so the table only advances its index. | asm |
| `clMnLabel_Select` | clMnLabel.cpp | The range check (`> -1 && < 22`) tests the label shown now instead of the new one, so the new label is taken unchecked (and replaced by 0 only when the current one is bad). Every caller passes a valid label. | asm |
| `AmSys_Update` | triforce/amsys.c | When the network board gives no IP after 10 tries, it clears `netId` and then calls `Net_ResetDevice(g_amSys.netId)`, which finds no device 0 and does nothing; the network board is left as it is, and is not used anyway. | asm |
| `AcLib_Init` | acLib.cpp | The clearing loop runs to 8, the length of g_coinHistory, and clears g_coinPulseTimers with it, so timers 8..31 of the 32 are not cleared (stores to g_coinPulseTimers+0x0..0x1C only). They are zero from boot and Init runs once, so nothing shows. | asm |
| `clCGameWC::~clCGameWC` | clCGameWC.cpp | Deletes everything the constructor made except the bananas (`banana`) and the course's edges (`edges`), so both stay allocated each time the challenge is played. | asm |
| `PlayCamShake` (clPlayCamera) | playcamera.cpp | Nothing sets the shake's timer, so the race camera never shakes; if it did, `Step` would end the shake in its first frame (it clears the timer while the shake is active). | reading |
| `clCGameDemoKP::Update` | clCGameDemoKP.cpp | The test for fading the wind out, `time >= 90 \|\| time <= 125`, is always true (`&&` was probably meant); the fade itself is clamped, so nothing shows. | reading |
| `Item_Dossun_HeldOrFly` | ItemObject_Dossun.cpp | When a kart deflects the stomping Dossun, `CheckCollision` is called a second time to see that it did: the cooldown of the hit runs down by two that frame. | asm |
| `Item_GunyaGummi_Thrown` | Item_GunyaGummi.cpp | At a wall SE_ITEM_HIT is started twice, by `Item_BounceOffWall` and again right after it. | asm |
| `Effect_HitSplash_Update` | DrawEffectHitFx.cpp | Three random numbers from -5 to 5 are drawn for an offset and thrown away. | asm |
| `Effect_MagnetRing_Update`, `DrawEffect::MagnetRing_FollowItem` | DrawEffectSpriteFx.cpp | The magnet's glow model (ef_magnet_glow.dat) is loaded for every magnet and never drawn; `Effect_MagnetRing_Draw` only draws the arms. A sine wave, probably the glow's, is worked out each frame and not used either. | asm |
| `Effect_PompInkDrip_Update` | DrawEffectSpriteFx.cpp | Of the two sheets of ink set up for the screen only the second is drawn: the first child has no model, and its animation only counts for the end. | reading |
| `KartFx_SideWater_Update` | DrawEffectKartFx.cpp | The height factor is set to 1 and lowered by 0.3 in the same frame while the water is on, so the water at the kart's sides reaches at most 0.7 of its curve. | reading |
| `KartFx_Shield_Update` | DrawEffectKartFx.cpp | When the shield ends it forgets the channel of its sound (SE 0xA3) without stopping it, unlike the other kart effects, which call `SoundMgr_EndSE`. | reading |
| The fruit ship of the Mario cup short and long courses (`sPathPoints_MRA_fruitsship_A`) | mapobject/mapobject.cpp | Point 13 of its closed path is point 4 again, (980, -330, -50), between (1390, -2270) and (1810, -2370): once a round the ship swings out toward the far end of its loop and back. | asm |
| `JvsIo_Init` | triforce/jvsio.c | The two wake-up SI transfers retry while the u8 try counter is not 0, and the second loop does not reset the counter (r28 runs on), so it only gets the tries the first one left of 256. | asm |
| `InputCmd::ScanDoubleAccel` | game/cmd.cpp | Starts at `writeIndex`, the slot the next sample goes to (the oldest one, once the ring has wrapped), not at `writeIndex - 1` like the other two scans, and does not look at `live`; the first look at an old sample only adds one stale step before the scan goes on from the newest. | asm |
| `NamCam_PollImage` | NamCam.cpp | Copies each received piece into the 0x80000-byte `frame` without a bound and only compares the total with the buffer size once the camera has closed (then hangs); a larger image would already have run past `frame`. The camera's JPEGs are far smaller. It also sends the request's terminating NUL (26 bytes, `sizeof(request)`). | asm |
| `clCamera::LinePath_Step` | Scene3D.cpp | When not recording it writes the kart's x into `points[j][j]` (the diagonal of the first three points), not the first point's x, y, z; nothing sets `recording` to 1, so the recorder never reads them. | asm |
