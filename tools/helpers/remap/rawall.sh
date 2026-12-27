#!/bin/sh
# rawall.sh src/game/X.cpp : after a source change moved MWCC's @N numbers,
# compile the unit without the rename step and rebuild its keys in
# tools/extab_user_renames.json: data keys by section and offset (remap.py),
# then extab keys (tools/extab_renumber.py). Save the json first and check
# with dropdata.py; docs/thread_tips.md "Remapping a unit's @N keys".
cd "$(git rev-parse --show-toplevel)" || exit 1
S=$1; o=build/GNLJ82/${S%.c*}.o; mkdir -p build/remap
c=$(ninja -t commands "$o" | tail -1 | sed 's/ -MMD.*//; s/ -pragma "[^"]*"//g')
$c -pragma "cats off" -c "$S" -o build/remap/raw.o || exit 1
python3 -I tools/helpers/remap/remap.py "$S" build/remap/raw.o w | cut -c1-200
python3 -I tools/extab_renumber.py "$S" --write 2>&1 | tail -1
