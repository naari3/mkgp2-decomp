#!/bin/bash
# usage: cc.sh src.c [ver]  -> prints diff line count vs target header region and writes /tmp/w/out.txt
cd /home/user/mkgp2-decomp
V=${2:-GC/1.3.2}
mkdir -p /tmp/w/obj
rm -f /tmp/w/obj/*.o
build/tools/wibo build/tools/sjiswrap.exe build/compilers/$V/mwcceppc.exe -nodefaults -proc gekko -align powerpc -enum int -fp hardware -Cpp_exceptions off -O4,p -inline auto -pragma "cats off" -pragma "warn_notinlined off" -maxerrors 1 -nosyspath -RTTI off -fp_contract on -str reuse -multibyte -i include -i build/GNLJ82/include -DBUILD_VERSION=0 -DVERSION_GNLJ82 -DNDEBUG=1 -lang=c++ -Cpp_exceptions on -use_lmw_stmw on $EXTRA -c $1 -o /tmp/w/obj/ 2>&1 | head -20
O=$(ls /tmp/w/obj/*.o 2>/dev/null) || exit 1
build/binutils/powerpc-eabi-objdump -dr $O | cut -f2- | sed 's/^[0-9a-f ]\{12\}//' | grep -v R_PPC > /tmp/w/out.txt
echo "insns: $(grep -c . /tmp/w/out.txt) target $(grep -c . /tmp/t3.txt)  difflines: $(diff /tmp/t3.txt /tmp/w/out.txt | grep -c '^[<>]')"
