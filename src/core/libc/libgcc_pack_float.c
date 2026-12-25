#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

extern void func_00131680(Type1 *arg0);

/* Builds an unpacked float from class, sign, exponent and fraction and packs it (func_00131680). */
void libgcc_pack_float(s32 kind, s32 sign, s32 exponent, s32 fraction) {
    Type1 args;

    args.f0 = kind;
    args.f4 = sign;
    args.f8 = exponent;
    args.fC = fraction;
    func_00131680(&args);
}
