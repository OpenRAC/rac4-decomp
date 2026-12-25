/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_0049EFE0(s32);
extern u8 D_0021EE18_[];
#define D_0021EE18 (D_0021EE18_[0])

/* Calls func_0049EFE0 with 0 when D_0021EE18 is set, else 4. */
void func_004CA7F0(void) {
    func_0049EFE0((D_0021EE18 != 0) ? 0 : 4);
}
