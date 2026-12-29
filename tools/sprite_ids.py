#!/usr/bin/env python3
"""Names for the sprite animation ids (indices of g_spriteAnimNames).

  python3 tools/sprite_ids.py header        writes include/game/SpriteAnimIds.h
                                            from the table in Sprite.cpp
  python3 tools/sprite_ids.py apply FILE... replaces the numbers given to
                                            `new Sprite(`, `SetupAnim(` and
                                            `->Load(` (and SpritePairOwner's
                                            pair) by those names

The names are the game's own file names (ani_CUPfig_start.bin ->
SPR_ANI_CUPFIG_START).
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TABLE = os.path.join(ROOT, 'src/game/sprite/Sprite.cpp')
HEADER = os.path.join(ROOT, 'include/game/SpriteAnimIds.h')


def names():
    text = open(TABLE).read()
    start = text.index('g_spriteAnimNames[')
    files = re.findall(r'"([^"]*)"', text[start:text.index('};', start)])
    return ['SPR_' + os.path.splitext(f)[0].upper() for f in files]


def write_header():
    out = ['#ifndef GAME_SPRITEANIMIDS_H', '#define GAME_SPRITEANIMIDS_H', '',
           '/* The sprite animations (Sprite, SetupAnim): the index of the file in',
           ' * g_spriteAnimNames, named after it. Written by tools/sprite_ids.py. */',
           'enum SpriteAnimId {']
    all_names = names()
    assert len(set(all_names)) == len(all_names)
    out += ['    %s = 0x%X,' % (n, i) for i, n in enumerate(all_names)]
    out += ['    SPR_COUNT', '};', '', '#endif /* GAME_SPRITEANIMIDS_H */', '']
    open(HEADER, 'w').write('\n'.join(out))


CALL = re.compile(r'((?:\bnew Sprite|\bnew SpriteAnimHandle|\bSetupAnim|(?:->|\.)Load)\()(0x[0-9a-fA-F]+|\d+)(?=[,)])')


# SpritePairOwner(back, front, ...): two animations, -1 for none
PAIR = re.compile(r'(\bnew SpritePairOwner\()([^,()]+), ([^,()]+)(?=,)')


def apply(path, all_names):
    def name(lit):
        return all_names[int(lit, 0)] if re.fullmatch(r'0x[0-9a-fA-F]+|\d+', lit) else lit

    text = open(path).read()
    new, n = CALL.subn(lambda m: m[1] + name(m[2]), text)
    before = new
    new = PAIR.sub(lambda m: '%s%s, %s' % (m[1], name(m[2]), name(m[3])), new)
    n += new != before
    if n and 'game/SpriteAnimIds.h' not in new:
        at = re.search(r'^#include "game/', new, flags=re.M).start()
        new = new[:at] + '#include "game/SpriteAnimIds.h"\n' + new[at:]
    if n:
        open(path, 'w').write(new)
    print('%s: %d' % (path, n))


if __name__ == '__main__':
    if sys.argv[1:2] == ['header']:
        write_header()
    elif sys.argv[1:2] == ['apply'] and len(sys.argv) > 2:
        for p in sys.argv[2:]:
            apply(p, names())
    else:
        sys.exit(__doc__)
