/* cflags: @ee29 */
#include "common.h"

extern void func_L00_004FAD28(s32);
extern void func_0011A518(s32, s32, s32);

void func_L00_004FDAC8(u8 *arg0) {
    s32 *p = *(s32 **)(arg0 + 0x50);

    if (p[0x30 / 4] != 0) {
        func_L00_004FAD28(p[0x30 / 4]);
    }
    if (p[0x34 / 4] != 0) {
        func_L00_004FAD28(p[0x34 / 4]);
    }
    func_0011A518((s32)p, 0, 0x130);
    func_L00_004FAD28((s32)p);
    *(s32 *)(arg0 + 0x50) = 0;
}
