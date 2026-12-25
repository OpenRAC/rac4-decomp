#include "common.h"
#include "cpu.h"
#include "names/game.h"

extern s32 D_00221EF8;
extern s32 D_00221EA8;
extern void vo_buf_dec_count(s32);

/* Vertical blank handler of the movie player: drops the oldest queued frame when one is pending. */
s32 func_004F05C0(void) {
    if (D_00221EF8 != 0) {
        vo_buf_dec_count(D_00221EA8);
        D_00221EF8 = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
