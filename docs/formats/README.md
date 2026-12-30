# Data formats

What the game reads and how: file layouts with each field's offset, type
and meaning, taken from the code and checked against the files on the
disc. Written 2026-12-30.

| doc | covers |
| --- | --- |
| [course_files.md](course_files.md) | the course table, collision, path lines, auto drive path, placement rows |
| [recordings.md](recordings.md) | time-attack ghosts, the attract demo's inputs |
| [containers.md](containers.md) | HSD archives (.dat), texture palettes (.tpl), sprite animations (.bin), streamed sound (.dsp), MusyX, unused files |
| [parameter_tables.md](parameter_tables.md) | kart, computer, item, course and race tables in main.dol |
| [link_packets.md](link_packets.md) | the messages linked cabinets send |

Elsewhere:

- docs/notes/byte_order.md: which fields a little-endian port has to swap
  in each file kind.
- docs/behavior/card_and_unlocks.md: the card (`PlayerData`, packed into
  0x45 bytes).
- docs/behavior/: what the values do in the game.

## Tools

- `python3 -I tools/disc_files.py ISO list [GLOB]` lists the disc's files;
  `extract OUTDIR [GLOB]` copies them out. Put OUTDIR outside the
  repository: game data must not be committed.
- `python3 -I tools/check_disc_formats.py ISO [--verbose]` checks every
  course, path, archive, palette, sprite and stream file on the disc
  against these formats and the ghost tables against the ghost files.

## What the disc holds

8618 files in one directory: 5358 .tpl, 1918 .dat, 684 .dsp, 640 .bin,
the four MusyX files and a few others (containers.md, "Files the game does
not name"). The .bin files are sprite animations, course collision, path
lines, auto drive paths, ghosts and demo inputs, told apart by name.
