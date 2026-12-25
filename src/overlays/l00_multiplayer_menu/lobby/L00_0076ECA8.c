/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"

extern void *mp_session;

typedef struct {
    u32 f0[47];
} Type1;

typedef struct {
    u8 f0[2];
    u8 f2;
    u8 f3[0x25];
    Type1 f28;
} Type2;

// Copy the record to the selected state and clear its byte at offset 2.
void func_L00_0076ECA8(const Type1 *arg0) {
    Type2 *state = *(Type2 **)((u8 *)mp_session + 0x48);

    state->f28 = *arg0;
    state->f2 = 0;
}
