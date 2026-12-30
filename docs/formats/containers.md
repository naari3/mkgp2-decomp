# Containers: models, textures, sprite animations and sound

The general file kinds the game reads, how it opens them, and what the
disc holds. Read from the code on 2026-12-30 and checked against the disc
(`python3 -I tools/check_disc_formats.py ISO`). Big-endian unless said.
docs/notes/byte_order.md lists the structures a little-endian port has to
swap in each of them.

## HSD archive (.dat, 1918 files)

The sysdolphin archive (src/sysdolphin/baselib/archive.c; the game opens
it through `clRom`, src/game/clRom.cpp, and `DVDLoad_OpenAllocReadRelocSync`).

| offset | type | field |
| --- | --- | --- |
| 0x00 | u32 | `file_size` |
| 0x04 | u32 | `data_size` |
| 0x08 | u32 | `nb_reloc` |
| 0x0C | u32 | `nb_public` |
| 0x10 | u32 | `nb_extern` |
| 0x14 | 12 bytes | 0 |

Then the data block (`data_size` bytes, the object graph), `nb_reloc` u32
offsets into it that hold offsets to turn into pointers, `nb_public` and
`nb_extern` pairs `{u32 offset; u32 name}`, and the name strings. The game
looks objects up by name: `scene_data`, `<name>_joint` and so on
(byte_order.md, "HSD archive data").

On the disc every .dat but one matches its header; rb_light_Z.dat (not
named by the game) has a broken header.

## Texture palette (.tpl, 5358 files)

`TEXLoadPalette` (src/game/texPalette.cpp), the SDK's palette loader on the
game's DVD reader. The game reads them compressed
(`g_texPaletteCompressed`):

| offset | type | field |
| --- | --- | --- |
| 0x0 | u32, little-endian | inflated size |
| 0x4 | u32 | 0 |
| 0x8 | | zlib stream (`ZlibInflate_BufferToBuffer`) |

Inflated, it is the SDK's palette: `0x0020AF30`, the descriptor count and
the descriptor array offset, then `TEXDescriptor` pairs of
`TEXHeader` / `CLUTHeader` offsets (include/game/texPalette.h); offsets
are from the inflated start. `UnpackTexPalette` panics on another version.

On the disc 5357 files are compressed this way and inflate to their stated
size. preview.tpl is stored uncompressed; the game does not name it.

## Sprite animation (.bin: ani_*, tab_*, at_anim_*, sp_*, with E_ and JP_ forms)

`SpriteAnimData` (include/game/types/SpriteAnimData.h), loaded by
src/game/sprite/SpriteAnimData.cpp:

| offset | type | field |
| --- | --- | --- |
| 0x00 | f32[5] | 8, the frame rate (30 or 60), 1, 640, 480 on the disc; not read |
| 0x14 | f32 | `length` |
| 0x18 | u32 | offset of the top frame list |
| 0x1C | u32 | offset of `params`: s16 resource ids, ended by -1 |

A frame list is an array of 0x54-byte `SpriteAnimFrame` keys; bit 0 of
`flags` marks the last. Each key has a layer, a count, a resource id, an
offset of a child list (0 for none), the time, position, scale, rotation,
colour and colour offsets and a 2 x 3 matrix.

On the disc 490 such files parse; sp_coin_mileage.bin and
sp_coin_mileage_bar.bin do not, and the game names neither (it uses the
JP_ forms and sp_ch_coin_mileage_base.bin).

## Streamed sound (.dsp, 684 files)

`clStream` (src/game/clstream/ClStream.cpp) streams the music;
`RaceVoice` (src/game/voice/RaceVoice.cpp) the voices. Each file is one
mono channel with the standard DSP-ADPCM header (0x60 bytes, `StreamInfo`,
include/game/types/StreamInfo.h): sample count, nibble count, sample rate,
loop flag (u16), format (u16), loop start and end (nibble addresses), the
current address, then 0x44 bytes for `sndStreamADPCMParameter` (16 s16
coefficients, gain, predictor and history). The ADPCM data follows.

Music is a pair of files, `<name>L.dsp` and `<name>R.dsp`, at 44100 Hz (40
loop, 4 do not); the voices are single files at 22050 Hz.

On the disc CAM01.dsp to CAM08.dsp (`VOICE_CAM01` to `VOICE_CAM08` in
RaceVoice's table) are all zero bytes: no header and no sound.

## MusyX sound effects (sounddata.pool, .proj, .sdir, .samp)

`ClSound_InitSoundSystem` (src/game/clsound/ClSound.cpp) loads the four in
that order and pushes the sound groups of `sSoundGroups` with
`sndPushGroup`; the formats are MusyX's own.

## Files the game does not name

On the disc but not referenced by the program: selist00.* (a MusyX sound
list with its .h of SE ids), fire.* and sample030224.* (.ptl, .txg, .ref
particle data), camtest00.jpg to camtest02.jpg, test.bin, grd_test.bin,
mr_highway_demo_a.bin, the dm_stadium path lines, playlog1.bin to
playlog6.bin, YIA_all.dat.svn-base, and the files listed above.
