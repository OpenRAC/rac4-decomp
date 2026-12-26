#include "common.h"
#include "names/levels.h"

extern void func_0052DA28(void *o, u8 state, s32 type);
extern void moby_set_ahead_line(void *o);

// If the object's state byte at +0x20 is zero, run `moby_set_ahead_line` on it, then set the object to state 1.
void func_L07_0049AAA0(void *object) {
    if (*(u8 *)(object + 0x20) == 0) moby_set_ahead_line(object);
    func_0052DA28(object, *(u8 *)(object + 0x20), 1);
}
