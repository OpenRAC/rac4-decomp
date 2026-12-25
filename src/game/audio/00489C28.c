/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"

s32 func_00157F98(void);
void func_001634A8(u32 a0);
u32 disc_read_is_busy(void);
void stream_update(void);

/* Calls func_001634A8 with the argument, waits for the sound driver, updates the streams, waits
   again and returns whether a disc read is busy. */
s32 func_00489C28(s32 repeat) {
    func_001634A8((u32) repeat);
    do {

    } while (func_00157F98() != 0);
    stream_update();
    do {

    } while (func_00157F98() != 0);
    return disc_read_is_busy();
}
