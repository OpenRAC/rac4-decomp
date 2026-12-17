/* cflags: -Wuninitialized */
#include "common.h"

extern u8 *D_002233A4;
extern s32 D_172160[];
extern char D_L00_00220F70[];
extern s32 func_L00_0076EAE8(u8 *, s32, char *, s32, s32, s32, s32);

s32 func_L00_00730510(void *menu, s32 id)
{
    u8 *state = *(u8 **)(D_002233A4 + 0x48);

    D_172160[5] = 1;
    return func_L00_0076EAE8(state, id, D_L00_00220F70, 0, 0, 0, -1);
}
