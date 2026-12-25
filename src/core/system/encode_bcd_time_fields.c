/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AA40 (NTSC-U func_0013AA40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 func_00155730();
typedef struct {
    u8 x0;
    u8 x1;
    u8 x2;
    u8 x3;
    u8 x4;
    u8 x5;
    u8 x6;
    u8 x7;
} Type1;
/* Converts the six binary date and time fields of a clock record to BCD in place. */
void encode_bcd_time_fields(Type1 *clock) {
    clock->x7 = func_00155730(clock->x7);
    clock->x6 = func_00155730(clock->x6);
    clock->x5 = func_00155730(clock->x5);
    clock->x3 = func_00155730(clock->x3);
    clock->x2 = func_00155730(clock->x2);
    clock->x1 = func_00155730(clock->x1);
}
