#include "common.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void func_L01_004409B0(u8 *arg0);
extern s32 func_L01_0047EDC8(s32 arg0);
extern void func_L01_0047EEF8();
extern u8 *D_39D230[];
extern s32 D_222A9C;

/* runs func_L01_004409B0 on each live slot, then queues func_L01_0047EEF8 */
void func_L01_0047F050(s32 arg0) {
    s32 i;

    for (i = 0; i < 0x19; i++) {
        if (func_L01_0047EDC8(i) == 0) {
            func_L01_004409B0(D_39D230[i]);
        }
    }
    func_L00_005B0038(&D_222A9C, func_L01_0047EEF8, arg0);
}
