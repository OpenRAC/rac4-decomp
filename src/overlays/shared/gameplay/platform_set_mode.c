#include "common.h"
#include "names/levels.h"

extern s32 func_L00_005E60D0(s32, s32);
extern s32 platform_init(void);
extern void moby_set_state_level(void *, s32, s32);

// Initialize the timer and state for the selected object action.
void platform_set_mode(void *object, s32 value, f32 timer) {
    u8 *linked;
    s32 state;

    if (*(s16 *)((u8 *)object + 0xBC) != 0x20F0) return;
    linked = *(u8 **)((u8 *)object + 0xAC);
    platform_init();
    state = *(s16 *)(linked + 0xF2);
    if (state != 0) return;
    *(f32 *)(linked + 0x108) = 0.0f;
    if (*(f32 *)(linked + 0x108) < timer) *(f32 *)(linked + 0xF4) = timer;
    moby_set_state_level(object, 1, -1);
    *(s16 *)(linked + 0xF0) = value;
    linked[0x105] = 0;
    linked[0x106] = 0;
    *(s16 *)(linked + 0xF2) = 1;
    *(s32 *)(linked + 0x120) = func_L00_005E60D0(0, 0x1E);
}
