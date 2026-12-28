#!/bin/bash
# Prints the functions of config/GNLJ82/symbols.txt that no built object
# defines. Run it after a build whenever a parameter type changed: main.dol
# still links byte-identical, but objdiff loses the function until the
# mangled name in symbols.txt is changed too (and the change is recorded in
# docs/notes/function_renames.md).
cd "$(dirname "$0")/../.." || exit 1
nm=build/binutils/powerpc-eabi-nm
comm -23 \
    <(grep 'type:function' config/GNLJ82/symbols.txt | cut -d' ' -f1 | sort -u) \
    <(find build/GNLJ82/src -name '*.o' -print0 | xargs -0 -n 200 "$nm" 2>/dev/null | awk 'NF==3{print $3}' | sort -u) |
    grep -v -x -e 'MetricsTable_Shutdown' -e '__arraydtor\$790'
exit 0
