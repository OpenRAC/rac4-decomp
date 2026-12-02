/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing -fno-gcse */
/* PAL draft. BYTES 44/200. Register allocation and the layout of the allocation-failure path still differ.
 * Compare with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_004FE418
 * nonmatching/pal/l00_multiplayer_menu/func_L00_004FE418.c --diff. */
#include "common.h"
#include "pal/l00_hash_table.h"

typedef struct {
    u8 f0[0x30];
    char *f30;
} Type1;

typedef struct {
    u8 f0[0x48];
    char *f48;
    u8 f4C[4];
    Type1 *f50;
    u8 f54[0xC0];
    s32 f114;
} Type2;

extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_004FE418(Type2 *state, s32 size)
{
    s32 required = 0x8001;
    char *buffer;
    u32 offset;
    s32 capacity;

    if (0 < size) required = size;
    capacity = state->f114;
    if (capacity < required) {
        goto resize;
    }
    if (state->f50->f30 != NULL) {
        return 1;
    }
resize:
    buffer = state->f50->f30;
    offset = (u32)state->f48 - (u32)buffer;
    if (buffer != NULL) {
        buffer = func_L00_004FB200(buffer, required, capacity);
    } else {
        buffer = func_L00_004FB1D8(required);
    }

    if (buffer != NULL) {
        char *position = (char *)((u32)buffer + offset);
        state->f50->f30 = buffer;
        state->f114 = required;
        state->f48 = position;
        return 1;
    }
    func_L00_004F89C8(0x14, 0xDA, 0x21, NULL, 0);
    return 0;
}
