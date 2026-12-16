#include "common.h"

extern u8 D_0021EE18;
extern s32 D_0021EDD4;
extern s32 D_0021EDD8;
extern s32 func_004A22E0(void);

/* Whether the operation is ready: func_004A22E0() == 1 while D_0021EE18 is set,
 * else D_0021EDD8 == 1 when D_0021EDD4 is clear. The 64-bit result is what gives
 * retail's copy of the comparison into $v1. */
s64 func_004CA8E8(void)
{
    s32 t;
    s64 r;
    if (D_0021EE18) {
        return func_004A22E0() == 1;
    }
    r = 0;
    if (D_0021EDD4 == 0) {
        t = D_0021EDD8 == 1;
        r = t;
    }
    return r;
}
