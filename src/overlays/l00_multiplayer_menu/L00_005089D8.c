/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CCBD8 (src/levels/39_multiplayer_menu/L39_004CCBD8.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void func_L00_005336A0(s32, s32, s32, u32);

extern s32 func_003FB200(void);
extern s32 func_L00_0050FC90(s32);
extern s32 func_L00_0050B9A8(void);
extern void func_L00_0050CAE0(void);
extern s32 D_00499E48;

/* Initialize the device layer with input, bind its driver and seed the random
 * generator. Return zero or a negative status. */
s32 func_L00_005089D8(s32 input) {
    s32 ret = -1;

    DNAS_BEGIN(func_L00_005089D8, 0, func_L00_005336A0);
    if (D_00499E48 != 0) {
        ret = 0;
    } else if (func_003FB200() >= 0) {
        s32 initialized;

        ret = -0x193;
        initialized = func_L00_0050FC90(input);
        if (initialized == 1) {
            if (func_L00_0050B9A8() >= 0) {
                func_L00_0050CAE0();
                ret = 0;
                D_00499E48 = initialized;
            }
        }
    }
    DNAS_END(func_L00_005089D8, 0, func_L00_005336A0);
    return ret;
}
