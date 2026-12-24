#!/usr/bin/env bash
# Build libgcc the way Sony's libgcc.a was built: GCC's own sources, unchanged,
# through the original 2.9-ee-991111-01 compiler (tools/cc.sh, @ee29-01) and its
# driver, which passes the target predefines longlong.h needs; assembled by the
# SN driver. One object per L_* module, plus the two whole-file soft-float
# objects. Output: build/libgcc/.
#   bash tools/docker/run.sh bash tools/build_libgcc.sh
set -euo pipefail
cd "$(dirname "$0")/.."
FLAGS="@ee29-01 -O2 -G2"
FP_DEFS="-DFLOAT_BIT_ORDER_MISMATCH -DNO_DENORMALS -DUS_SOFTWARE_GOFAST"
out=build/libgcc; rm -rf "$out"; mkdir -p "$out"
for m in divdi3 moddi3 udivdi3 umoddi3 muldi3 fixdfdi fixunsdfdi floatdidf _main; do
    bash tools/cc.sh src/libgcc/libgcc2.c $out/l2_$m.o $FLAGS -Isrc/libgcc -Isrc/libgcc/include -DIN_LIBGCC2 -DL_$m
done
bash tools/cc.sh src/libgcc/fp-bit.c $out/dp-bit.o $FLAGS $FP_DEFS
bash tools/cc.sh src/libgcc/fp-bit.c $out/fp-bit.o $FLAGS $FP_DEFS -DFLOAT
ls $out/*.o | wc -l
