#include "common.h"
#include "names/game.h"
#include "names/levels.h"
extern u8 *class_vtable_get(s32, s32, s32);
typedef s32 (*Fn)(u8 *);
/* Switches a moby on or off through its class's switch callbacks, or through bit 4 of byte
   +0xBE: mode 0 is off, 1 is on and -1 toggles. */
void moby_set_switch(u8 *moby, s32 mode) {
    u8 *table;
    s32 on;
    u8 flags, r;
    if (moby != 0) {
        table = class_vtable_get(*(s16 *)(moby + 0xBC), 0x13, 0xC);
        on = 0;
        if (table != 0) {
            if (mode == 0 || (mode == -1 && ((Fn)*(u32 *)(table + 8))(moby) != 0)) {
                ((Fn)*(u32 *)(table + 0))(moby);
            } else {
                ((Fn)*(u32 *)(table + 4))(moby);
            }
            return;
        }
        flags = moby[0xBE];
        if (mode == 1 || (mode == -1 && !(flags & 4))) on = 1;
        r = flags | 4; if (on == 0) r = flags & 0xFB;
        moby[0xBE] = r;
    }
}
