#include "common.h"
#include "names/game.h"

extern void gs_add_register_write(u32 a0, u64 a1, s32 a2);

/* Calls `gs_add_register_write` with the constant arguments 0x47, 0x33001 and 0. */
void func_00501828(void) {
    gs_add_register_write(0x47, 0x33001, 0);
}
