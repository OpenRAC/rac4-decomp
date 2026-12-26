#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern u8 gs_display_register_values[];

/* Clears the hardware registers at 0x12000000 and copies `gs_display_register_values` into the 0x12000020 to 0x120000A0 group. */
void gs_reset_display_registers(void) {
    s64 t0;
    s64 v1;

    *(volatile s64 *)0x120000E0 = 0;
    *(volatile s64 *)0x12000000 = 0xFFA1;
    *(volatile s64 *)0x12000020 = *(s64 *)(gs_display_register_values + 0);
    t0 = *(s64 *)(gs_display_register_values + 8);
    *(volatile s64 *)0x12000070 = t0;
    *(volatile s64 *)0x12000090 = t0;
    v1 = *(s64 *)(gs_display_register_values + 0x10);
    *(volatile s64 *)0x12000080 = v1;
    *(volatile s64 *)0x120000A0 = v1;
    *(volatile s64 *)0x120000D0 = 0;
}
