#include "common.h"
#include "names/core.h"

typedef struct {
    s32 kind;
    s32 sign;
    s32 exponent;
    s64 fraction;
} UnpackedDouble;

extern void func_001309C0(UnpackedDouble *arg0);

/* Builds an unpacked double from class, sign, exponent and fraction and packs it
   (func_001309C0). */
void libgcc_pack_double(s32 kind, s32 sign, s32 exponent, s64 fraction) {
    UnpackedDouble request;

    request.kind = kind;
    request.sign = sign;
    request.exponent = exponent;
    request.fraction = fraction;
    func_001309C0(&request);
}
