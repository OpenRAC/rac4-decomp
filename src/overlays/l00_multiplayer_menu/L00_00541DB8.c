/* cflags: @ee29 -O2 -G0 */
#include "common.h"

extern void func_L00_00530618(s32);

void func_L00_00541DB8(s32 *arg0) {
    if (*arg0 == 1) {
        func_L00_00530618(arg0[1]);
    }
}
