#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

extern u8 draw_callbacks;
extern void func_L01_00411440(void);
extern void callback_list_append(void *, void (*)(void), u32);

// Registers func_L01_00411440 with the subsystem object at `draw_callbacks`, passing ARG0 through.
void func_L01_004116C0(u32 arg0) {
    callback_list_append(&draw_callbacks, func_L01_00411440, arg0);
}
