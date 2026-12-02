# triforce-tu-unlock

Source: Codex worker c18_u96_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 18 fn / 4728 B.

amcoin c18: verified mechanism B independently with coordinator build service, SHA-1 ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65. 18 exact functions (4728 text bytes) source-linked after splitting both residuals. Separate natural BSS state order Coin/Event/StrBuf emits target StrBuf@0, Event@0x10, Coin@0x20; const char[6]/[8] strings naturally emit exact sdata2. Table 4-byte end-alignment residual remains NonMatching. Decoder r0/r3 scratch swap invariant under table helper, flag reuse, four-byte copy loop, complete inline decoder and denomination temp probes. Counter loop-local indices and branch/pulse helpers changed register partition without improvement; retained stronger archived c3 96.772575% draft.

## c18_u77_20261107
Source: Codex worker c18_u77_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 12 fn / 2464 B.

c18_u77 amuart: restores c3 archived local-port and sem-before-ret text fixes, obtaining12 functions/2464B text100%. Deferred canonical definitions in original text TU (state then scratch) reproduce Scratch@0/Uart@80; full native text+BSS coordinator build request2 SHA-1 exact proves missing object trailing4 is natural linker alignment, without filler. Final strict object-section policy isolates BSS in NonMatching amuart_state.c; text Matching remains100%, source-linked main.elf addresses/sizes exact, final request3 SHA-1 ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65. Do not infer zero native gain from unchanged progress matched counts: SDK linked files340->341 and source edge show12native functions.

## c19_u170_20261107
Source: Codex worker c19_u170_20261107 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 1 fn / 884 B.

c19_u170: amcoin_nm1 AmCoin_UpdateChute target pulse-event call is AmCoin_PushEvent(2, bits, 0, 0), not (2, 0, bits, 0). Correcting it raises 96.772575% to 97.27425%. GetCoinStatsIndex(chute,index) inline helper with index+=2 for chute==2 raises to 97.608696% (1196 B). Moving idx declaration after added is invariant. Retained improved draft NonMatching; register partition and setup scheduling residual remains. Coordinator build service SHA-1 exact; zero native gain.

## c21_u73_20261108
Source: Codex worker c21_u73_20261108 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 0 fn / 0 B.

c21_u73: on direct-&Coin.sem baseline 98.41137%, natural AddCoinStats early validation return followed by scoped stats/sem declarations yields 99.431435%: fixes stats/mask home swaps and setup scheduling. Separate u32 slot locals inside d>0 and button-edge blocks yield 99.64883%, restoring second-loop slot16/mul18/stride17. Retained 1196B NonMatching draft. Residual20 register rows: initial state24/source25, first config25/source26, stats index26/source24, second-loop i25/source24. Separate GetCoinStatsIndex return local invariant; direct caller index branch98.311035; scoped idx invariant; chute0-only i97.943146. No pragma/fakematch. Single-function TU cannot use mechanism B; state owner outside claim.

## c22_u98_20261109
Source: Codex worker c22_u98_20261109 (gpt-6.1-sol/medium) + coordinator acceptance (independent main build, DOL SHA-1 OK, actual main.elf ranges). Native gain: 1 fn / 1196 B.

c22_u98: AmCoin_UpdateChute 99.64883 -> 100%,1196B. Returning chute==2 ? index+2 : index directly in GetCoinStatsIndex (instead of index+=2 then returning the mutated parameter) resolves all20 register rows: st24, first-loop persistent base25/index26, second-loop i25. Unsigned accounting types, st declaration rank, CoinState multiplier accessor and narrow credit-conversion inline were invariant. Diagnostic opt_lifetimes off regressed to95.685616 and was removed. Entire amcoin_nm1 promoted Matching; text100%, no EH/data ranges, source main.elf edge and actual symbol802895E4/1196 verified; build-service exit0, DOL SHA1ea30f3b1cd90b133ce9affa3ffe3bb26408e7e65. Native+1fn/+1196B. No shared edits, padding, asm or retained optimization pragmas.
