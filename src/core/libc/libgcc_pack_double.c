#include "common.h"
#include "names/core.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s64 f10;
} Type1;

extern void func_001309C0(Type1 *arg0);

/* Builds an unpacked double from class, sign, exponent and fraction and packs it
   (func_001309C0). */
void libgcc_pack_double(s32 kind, s32 sign, s32 exponent, s64 fraction) {
    Type1 request;

    request.f0 = kind;
    request.f4 = sign;
    request.f8 = exponent;
    request.f10 = fraction;
    func_001309C0(&request);
}
