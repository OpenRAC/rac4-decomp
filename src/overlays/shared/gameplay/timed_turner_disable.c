#include "common.h"
#include "names/levels.h"

extern void timed_turner_init(void);
extern void func_00591BD8(void *o, u8 state, s32 type);

// Set the object's state byte at +0x20 to 6, unless it is unset (then respawn) or already 4.
void timed_turner_disable(u8 *object) {
    if (*(u8 *)(object + 0x20) == 0) {
        timed_turner_init();
    }
    if (*(u8 *)(object + 0x20) != 4) {
        func_00591BD8(object, 6, -1);
    }
}
