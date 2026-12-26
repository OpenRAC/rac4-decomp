/* cflags: @ee29 -O2 -G16 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void func_L01_0045D648(void);
extern void turret_handle_message(void);
void (*bot_message_interface)(void) = turret_handle_message;
void (*D_00221798[4])(void) = { 0, func_L01_0045D648, 0, 0 };
extern u8 bot_interface[];

/* Returns the table for callback kind 13, 14 or 15 and writes its size in bytes through size;
   returns 0 for any other kind. */
void *bot_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return bot_interface;
    case 13: *size = 4; return &bot_message_interface;
    case 15: *size = 16; return D_00221798;
    default: return 0;
    }
}
