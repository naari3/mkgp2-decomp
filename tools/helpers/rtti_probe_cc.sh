#!/bin/bash
# usage: cc.sh src.cpp "extra flags"  -> prints data/rodata/text symbol order
cd "$(git rev-parse --show-toplevel)"
out=${OUT:-/tmp/rtti_probe_out}; rm -rf $out; mkdir -p $out
build/tools/wibo build/tools/sjiswrap.exe build/compilers/GC/${VER:-2.6}/mwcceppc.exe -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 3 -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -i include -i build/GNLJ82/include -DBUILD_VERSION=0 -DVERSION_GNLJ82 -DNDEBUG=1 -lang=c++ $2 -c $1 -o $out 2>&1 | head -20
o=$(ls $out/*.o)
build/binutils/powerpc-eabi-objdump -t $o | grep -E " (\.data|\.sdata|\.rodata|\.text)\s" | grep -v " d " | awk '{print $4, $1, $5, $6, $2}' | sort -s -k1,1 -k2,2 > $out/syms.txt
