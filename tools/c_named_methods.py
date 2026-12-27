#!/usr/bin/env python3
"""List C++ units that call a class method by its C link name.

tools/extab_user_renames.json maps mangled members to the C names the
binary links them under ("GetEyePosition__8clCameraFPv":
"CObj_GetEyePosition"). A C++ unit that calls CObj_GetEyePosition(cam, &p)
can call cam->GetEyePosition(&p) instead, once its own json entry has the
same key and the class is visible (same image for the 27 camera users,
12-27). Classes named view*/create_view are the decomp's stand-in
namespaces, not real classes, and are skipped.

Usage: python3 -I tools/c_named_methods.py [FILE...]   (default: src/**/*.cpp)
"""
import json
import os
import re
import sys


def main():
    table = json.load(open('tools/extab_user_renames.json'))
    methods = {}
    for entry in table.values():
        if not isinstance(entry, dict):
            continue
        for key, value in entry.items():
            m = re.match(r'^([A-Za-z]\w*?)__(\d+)(\w+)$', key)
            if not m or not isinstance(value, str) or not re.match(r'^[A-Za-z]\w+$', value):
                continue
            cls = m.group(3)[:int(m.group(2))]
            if cls.startswith(('view', 'create_view')) or m.group(1) == value:
                continue
            methods[value] = (cls, m.group(1))
    files = sys.argv[1:]
    if not files:
        for root, _, names in os.walk('src'):
            files += [os.path.join(root, n) for n in names if n.endswith('.cpp')]
    total = 0
    for path in sorted(files):
        lines = open(path, encoding='utf-8', errors='replace').read().splitlines()
        for n, line in enumerate(lines, 1):
            for m in re.finditer(r'(?<![\w.>:])([A-Za-z]\w+)\(', line):
                name = m.group(1)
                if name not in methods:
                    continue
                if re.match(r'\s*(extern\b|[\w\s\*]+\b%s\s*\([^)]*\)\s*[;{]?\s*$)' % name, line):
                    continue
                cls, meth = methods[name]
                print('%s:%d: %s -> %s::%s' % (path, n, name, cls, meth))
                total += 1
    print('%d calls' % total, file=sys.stderr)


if __name__ == '__main__':
    main()
