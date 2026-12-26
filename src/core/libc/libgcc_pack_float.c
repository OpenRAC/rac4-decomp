#include "common.h"
#include "names/core.h"

typedef struct {
    s32 kind;
    s32 sign;
    s32 exponent;
    s32 fraction;
} UnpackedFloat;

extern void func_00131680(UnpackedFloat *arg0);

/* Builds an unpacked float from class, sign, exponent and fraction and packs it (func_00131680). */
void libgcc_pack_float(s32 kind, s32 sign, s32 exponent, s32 fraction) {
    UnpackedFloat args;

    args.kind = kind;
    args.sign = sign;
    args.exponent = exponent;
    args.fraction = fraction;
    func_00131680(&args);
}
