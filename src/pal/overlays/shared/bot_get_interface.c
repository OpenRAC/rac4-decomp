/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 bot_message_interface;
s32 D_00221848;
extern u8 bot_interface[];
/* Returns the table for callback kind 13, 14 or 15 and writes its size in bytes through size;
   returns 0 for any other kind. */
void *bot_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return bot_interface;
    case 13: *size = 4; return &bot_message_interface;
    case 15: *size = 16; return &D_00221848;
    default: return 0;
    }
}
