/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01E9E630(s32 *arg0);
extern s32 func_01ED5778(void);
extern s32 D_00169CD0;

s32 func_01ED6218__pal(void) {
    s32 local = 0;

    func_01E9E630(&local);
    if (D_00169CD0 == 1) {
        return func_01ED5778();
    }
    return -0xF;
}
