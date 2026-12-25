/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013AA40 (NTSC-U func_0013AA40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 scf_bcd_to_bin();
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
/* Converts the six BCD date and time fields of a clock record to binary in place. */
void decode_bcd_time_fields(Type1 *clock) {
    clock->x7 = scf_bcd_to_bin(clock->x7);
    clock->x6 = scf_bcd_to_bin(clock->x6);
    clock->x5 = scf_bcd_to_bin(clock->x5);
    clock->x3 = scf_bcd_to_bin(clock->x3);
    clock->x2 = scf_bcd_to_bin(clock->x2);
    clock->x1 = scf_bcd_to_bin(clock->x1);
}
