#include "common.h"

#include "common.h"
#include "names/game.h"

extern void func_004F77C0(s32, s32, s32, s32, s32);

/* Copies a 256x256 buffer into another. */
void copy_buffer_256(s32 cursor, s32 source, s32 target) {
    func_004F77C0(cursor, source, 0x100, 0x100, target);
}
