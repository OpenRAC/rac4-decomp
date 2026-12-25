/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 D_001BCC28[];
extern s32 func_00126B30(s32);
/* Calls func_00126B30 on the input library's thread id and returns 0 when it returns that id,
   otherwise 0x80000000 (also when there is no thread). */
u32 func_00154B58(void) {
    u8 *state = D_001BCC28;
    if (*(s32 *)(state + 0x30) == 0) {
        return 0x80000000;
    }
    if (func_00126B30(*(s32 *)(state + 0x30)) == *(s32 *)(state + 0x30)) {
        return 0;
    }
    return 0x80000000;
}
