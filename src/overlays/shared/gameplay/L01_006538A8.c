/* cflags: -G0 */
#include "common.h"

extern u8 D_001711BD;
extern s32 func_L00_00696490(s32, s32);
extern void func_L01_00653428(void);
extern void func_L01_00653520(void);

/* When the byte at D_001711BD is set, either calls a routine with 1 (second argument nonzero) or
   the two-step routine; otherwise calls the load request routine. */
void func_L01_006538A8(s32 key, s32 flag) {
    if (D_001711BD != 0) {
        if (flag != 0) {
            func_L00_00696490(key, 1);
            return;
        }
        func_L01_00653520();
        return;
    }
    func_L01_00653428();
}
