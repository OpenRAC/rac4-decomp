/* cflags: @ee296 @eeas -O2 -G0 */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_00404B10(s32, s32, s32, u32);

extern s32 D_003C5A10;
extern s32 func_003FB200(void);
extern s32 func_003F50B8(void);
extern s32 func_003F61F0(void);

/* Start the device service once: the heap, then the device. Return zero, -1 when the heap does not
 * start or -0x193 when the device does not. */
s32 func_003F42F0(void) {
    s32 ret = -1;

    DNAS_BEGIN(func_003F42F0, 0, func_00404B10);
    if (D_003C5A10 == 0) {
        if (func_003FB200() >= 0) {
            ret = -0x193;
            if (func_003F50B8() >= 0) {
                ret = 0;
                func_003F61F0();
                D_003C5A10 = 1;
            }
        }
    } else {
        ret = 0;
    }
    DNAS_END(func_003F42F0, 0, func_00404B10);
    return ret;
}
