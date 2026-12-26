/* cflags: -G0 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
extern s32 mission_listener_list;



s32 func_0055D2A8(s32, s32, s32);


/* Fills the 0x20 bytes at `mission_listener_list` with zero. */
void mission_listener_list_clear(void) {
    func_0055D2A8((s32)&mission_listener_list, 0, 0x20);
}
