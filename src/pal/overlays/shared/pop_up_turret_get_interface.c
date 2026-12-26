/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 pop_up_turret_message_interface;
s32 D_00221FB8;
extern u8 pop_up_turret_interface[];
void *pop_up_turret_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 13: *size = 4; return &pop_up_turret_message_interface;
    case 14: *size = 28; return pop_up_turret_interface;
    case 15: *size = 16; return &D_00221FB8;
    default: return 0;
    }
}
