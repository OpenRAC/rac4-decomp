#include "common.h"
#include "names/levels.h"

extern void moby_set_ahead_line(void);
extern void moby_set_state_level(void *, s32, s32);

// Run `moby_set_ahead_line` in state 0, then move the object to state 2 when it is
// in state 1, else keep its current state (0).
void func_L07_0049AA38(void *object) {
    if (*(u8 *)(object + 0x20) == 0) moby_set_ahead_line();
    if (*(u8 *)(object + 0x20) == 1) moby_set_state_level(object, 2, 0);
    else moby_set_state_level(object, *(u8 *)(object + 0x20), 0);
}
