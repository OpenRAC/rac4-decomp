/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_004EFA08(s32);
extern s32 D_221ED8_[];
#define D_221ED8 (D_221ED8_[0])

/* Calls func_004EFA08 on the movie's audio decoder. */
void func_004EF408(void) {
    func_004EFA08(D_221ED8);
}
