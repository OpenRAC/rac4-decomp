/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 combat_bot_message_interface;
s32 D_00221D40;
extern u8 str_pzi[];
/* Returns one of this class's data blocks and writes its size: selector 14 gives 28 bytes, 13
   gives 4, 15 gives 16, anything else returns 0. */
void *combat_bot_get_interface(void *arg0, s32 selector, s32 *size) {
    switch (selector) {
    case 14: *size = 28; return str_pzi;
    case 13: *size = 4; return &combat_bot_message_interface;
    case 15: *size = 16; return &D_00221D40;
    default: return 0;
    }
}
