/* cflags: @ee29 -O2 -G8 */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
s32 route_trooper_message_interface;
s32 D_00221E98;
extern u8 D_003AAD78[];
/* Returns the data block and size for a kind (13, 14, 15); else 0. Twin: PAL L01_004B2F38. */
void *route_trooper_get_interface(void *arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 14: *size = 28; return D_003AAD78;
    case 13: *size = 4; return &route_trooper_message_interface;
    case 15: *size = 16; return &D_00221E98;
    default: return 0;
    }
}
