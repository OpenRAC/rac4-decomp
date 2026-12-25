/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

extern s8 D_00220A20[];
extern s8 D_00220A21;
extern s32 mp_session[];
extern void func_L00_0071B478(void *arg0);

// Stores zero into the byte at 0x220A20 and 0x220A21, calls func_L00_0070A138(0)
// and func_L00_0070A0C8(0), zeroes a byte of a sub-object of `mp_session`, then
// calls func_L00_0071B478 and func_0071BE80 with its own argument.
void func_L00_00734DB8(s32 arg0) {
    u8 *base;

    D_00220A20[0] = 0;
    D_00220A21 = 0;
    func_L00_0070A138((void *)0);
    func_L00_0070A0C8((void *)0);
    base = *(s32 *)((u8 *)mp_session[0] + 0x44);
    base[0x14] = 0;
    func_L00_0071B478((void *)arg0);
    func_0071BE80(arg0);
}
