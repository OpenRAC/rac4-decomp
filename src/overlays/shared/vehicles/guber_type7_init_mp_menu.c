#include "common.h"
#include "names/levels.h"

// Initialize the record fields to their default values.
void guber_type7_init_mp_menu(u8 *arg0) {
    *(s32 *)(arg0 + 0x20) = 0;
    *(s16 *)(arg0 + 0x1C) = 0;
    *(s32 *)(arg0 + 0x24) = -1;
    *(s32 *)(arg0 + 0x28) = -1;
    arg0[0x2C] = 0;
    *(s32 *)(arg0 + 0x30) = 0;
    *(s32 *)(arg0 + 0x34) = -1;
    *(s32 *)(arg0 + 0x48) = -1;
    *(s32 *)(arg0 + 0x38) = -1;
    *(s32 *)(arg0 + 0x44) = -1;
    *(s32 *)(arg0 + 0x3C) = -1;
    *(s32 *)(arg0 + 0x40) = -1;
    arg0[0x50] = 0;
    *(s32 *)(arg0 + 0x4C) = -1;
    arg0[0x51] = 1;
    *(s32 *)(arg0 + 0x18) = 0;
}
