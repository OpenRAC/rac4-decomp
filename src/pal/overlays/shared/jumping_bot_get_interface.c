/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 jumping_bot_message_interface;
s32 D_00221968;
extern u8 jumping_bot_interface[];
/* Returns the data block for id 13, 14 or 15 and writes its size in bytes (4, 28 or 16) through
   a2; returns 0 for any other id. */
void *jumping_bot_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return jumping_bot_interface;
    case 13: *size = 4; return &jumping_bot_message_interface;
    case 15: *size = 16; return &D_00221968;
    default: return 0;
    }
}
