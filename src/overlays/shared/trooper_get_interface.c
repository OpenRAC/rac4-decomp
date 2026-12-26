/* cflags: @ee29 -O2 -G8 */
/* Donor: src/overlays/shared/roaming_attacker_get_interface.c at 3072f221. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 trooper_message_interface;
extern s32 D_00221F50;
extern s32 trooper_interface[];

/* Returns the selected state entry and writes its reported size. */
s32 *trooper_get_interface(s32 a0, s32 type, s32 *out) {
    switch (type) {
    case 0xD:
        *out = 4;
        return &trooper_message_interface;
    case 0xE:
        *out = 0x1C;
        return trooper_interface;
    case 0xF:
        *out = 0x10;
        return &D_00221F50;
    default:
        return 0;
    }
}

