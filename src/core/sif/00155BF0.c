/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

extern s32 D_0016FC40;
extern void sif_remove_cmd_handler(s32);
extern void func_0012ED28(s32);
/* Clears the flag at D_0016FC40, removes SIF command handler 0x80000018 and calls func_0012ED28
   with 0x80000014. */
void func_00155BF0(void) {
    D_0016FC40 = 0;
    sif_remove_cmd_handler(0x80000018);
    func_0012ED28(0x80000014);
}
