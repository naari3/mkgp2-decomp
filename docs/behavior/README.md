# How the game behaves

Descriptions of what the game does, written from the restored source. Each
document says only what was checked in the code and names the functions and
files it comes from, so a reader can go to the code. Names are those in the
source when the document was written; a rename since then may need a
`git log -S`. Where the code looks like a slip of the original programmers,
the entry is in docs/notes/original_bugs.md.

| Document | What it covers |
| --- | --- |
| [screen_flow.md](screen_flow.md) | the order of the screens: coins, menus, race, result, continue |
| [kart_driving.md](kart_driving.md) | speed, hops and drifts, walls, other karts, coins |
| [item_roulette.md](item_roulette.md) | which item a box gives, the roulette, item select |
| [item_hits.md](item_hits.md) | being hit, body damage, timed item effects, the effect flags |
| [cpu_karts.md](cpu_karts.md) | how the computer karts drive and use items |
| [course_features.md](course_features.md) | the ground, warp and dash zones, item boxes, zones, scenery |
| [camera.md](camera.md) | the race camera, the intro shots, the first-person view |
| [voices.md](voices.md) | character voices, the race announcer, the race sound |
| [challenges.md](challenges.md) | the eight challenge games: rules, success, coins |
| [card_and_unlocks.md](card_and_unlocks.md) | what the card keeps; what unlocks items, karts, URA cups, endings |
| [link_versus.md](link_versus.md) | linked cabinets and the versus race |
| [test_mode_settings.md](test_mode_settings.md) | what the operator's settings change |

Not covered yet: the time-attack ghost.

## Measured in the running game

An entry marked *(measured: NAME)* was also checked in the running game on
2026-12-31: the PC port built from this source (naari3/mkgp2-pc), run
without graphics under gdb, with breakpoints that log the game's own
variables. NAME is the check in mkgp2-pc's `port/tools/behavior_check.py`
(`python3 -I port/tools/behavior_check.py --iso ISO NAME` runs it again;
docs/port/behavior_check.md there says how). The port runs this source's
code, so a check confirms what the code does, not the cabinet's hardware.
Entries without the mark were only read from the code.
