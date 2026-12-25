/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_0013A988 (NTSC-U func_0013A988, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 scf_is_t10k(void);
extern void func_00126C50(u32 *);
extern s32 func_00126EB0(u8 *, s32, s32);
extern u8 D_0016FC1E[];
/* Returns the console's daylight saving flag (0 or 1). */
s32 scf_get_summer_time(void) {
    u32 config[4];
    s32 summer_time;
    if (scf_is_t10k() != 0) {
        summer_time = D_0016FC1E[0];
    } else {
        func_00126C50(config);
        if (((config[0] >> 13) & 7) == 0) {
            summer_time = 0;
        } else {
            func_00126EB0((u8 *)config + 4, 1, 1);
            summer_time = (((u8 *)config)[4] >> 4) & 1;
        }
    }
    return summer_time;
}
