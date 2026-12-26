/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"
extern s32 mission_listener_list;



s32 func_0055D2A8(s32, s32, s32);


/* Fills the 0x20 bytes at `mission_listener_list` with zero. */
void func_L01_00586138(void) {
    func_0055D2A8((s32)&mission_listener_list, 0, 0x20);
}
