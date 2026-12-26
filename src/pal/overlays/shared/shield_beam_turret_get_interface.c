/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 shield_beam_turret_message_interface;
s32 D_00221C00;
extern u8 shield_beam_turret_interface[];
/* Returns the address of one of three data blocks selected by kind 13 to 15 and writes its size
   in bytes; returns 0 for other kinds. */
void *shield_beam_turret_get_interface(void *unused, s32 kind, s32 *size) {
    switch (kind) {
    case 13: *size = 4; return &shield_beam_turret_message_interface;
    case 14: *size = 28; return shield_beam_turret_interface;
    case 15: *size = 16; return &D_00221C00;
    default: return 0;
    }
}
