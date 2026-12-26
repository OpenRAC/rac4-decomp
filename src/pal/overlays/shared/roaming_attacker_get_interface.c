/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
s32 roaming_attacker_message_interface;
s32 D_00221568;
extern u8 roaming_attacker_interface[];
/* Returns one of three data blocks by type (13, 14 or 15) and writes its size; returns 0 for
   other types. */
void *roaming_attacker_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 13: *size = 4; return &roaming_attacker_message_interface;
    case 14: *size = 28; return roaming_attacker_interface;
    case 15: *size = 16; return &D_00221568;
    default: return 0;
    }
}
