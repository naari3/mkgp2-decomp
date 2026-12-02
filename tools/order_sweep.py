#!/usr/bin/env python3
"""Find order-table entries that are no longer needed.

For each unit in tools/{text,data,extab}_order.json (or one table with
--table), rebuild main.dol without that unit's entry and check it against
config/GNLJ82/build.sha1. The unit's object is rebuilt with the entry put
back after every test, so a failing test never leaves a stale object behind
for the next one (the order files are not ninja dependencies).

    python3 tools/order_sweep.py --table extab            # report only
    python3 tools/order_sweep.py --table extab --log F    # append "unit OK|FAILED" lines

Every unit must be Matching in configure.py, or main.dol links the original
object and an OK proves nothing. Remove the OK entries by hand afterwards.
"""
import argparse, json, os, subprocess, sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def build(unit):
    obj = os.path.join(ROOT, 'build/GNLJ82', unit.split('#')[0].rsplit('.', 1)[0] + '.o')
    for p in (obj, os.path.join(ROOT, 'build/GNLJ82/main.dol')):
        if os.path.exists(p):
            os.remove(p)
    subprocess.run(['ninja'], cwd=ROOT, capture_output=True)


def ok():
    r = subprocess.run(['sha1sum', '-c', 'config/GNLJ82/build.sha1'], cwd=ROOT,
                       capture_output=True, text=True).stdout.strip()
    return r.endswith(': OK')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--table', choices=['text', 'data', 'extab'], required=True)
    ap.add_argument('--log')
    a = ap.parse_args()
    path = os.path.join(ROOT, 'tools', '%s_order.json' % a.table)
    text = open(path, encoding='utf-8').read()
    data = json.loads(text)
    try:
        for unit in [k for k in data if not k.startswith('_')]:
            trial = json.loads(text)
            del trial[unit]
            open(path, 'w', encoding='utf-8').write(json.dumps(trial, indent=2))
            build(unit)
            res = 'OK' if ok() else 'FAILED'
            open(path, 'w', encoding='utf-8').write(text)
            build(unit)
            line = '%s %s' % (unit, res)
            print(line, flush=True)
            if a.log:
                open(a.log, 'a').write(line + '\n')
    finally:
        open(path, 'w', encoding='utf-8').write(text)
    if not ok():
        sys.exit('main.dol is not OK after the sweep: rebuild the tested units')


if __name__ == '__main__':
    main()
