/* cflags: -mno-split-addresses */
#include "common.h"

s32 func_00626838(s32);
extern u8 D_0021E6F8[];
#define D_0021EE18 (D_0021E6F8[0])

/* Calls func_00626838 with 0 when the byte at D_0021E6F8 is set, otherwise with 4. */
void func_L00_006525F0(void) {
    func_00626838((D_0021EE18 != 0) ? 0 : 4);
}
