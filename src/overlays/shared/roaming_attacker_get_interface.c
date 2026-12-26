/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

s32 roaming_attacker_message_interface;
s32 D_002214B8;
extern s32 roaming_attacker_interface[];

/* Returns one of three data blocks by type (13, 14 or 15) and writes its size; returns 0 for
   other types. */
s32 *roaming_attacker_get_interface(s32 a0, s32 type, s32 *out_size) {
    switch (type) {
    case 0xD:
        *out_size = 4;
        return &roaming_attacker_message_interface;
    case 0xE:
        *out_size = 0x1C;
        return roaming_attacker_interface;
    case 0xF:
        *out_size = 0x10;
        return &D_002214B8;
    default:
        return 0;
    }
}
