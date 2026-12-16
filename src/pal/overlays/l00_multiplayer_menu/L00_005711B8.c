#include "common.h"

typedef struct Row {
    s32 v[6];
} Row;

extern Row D_003DE970[];

/* A live slot accepts an initial mode or an explicit switch to mode 2. */
s32 func_L00_005711B8(s32 arg0, s32 arg1, s32 arg2, const u8 *msg)
{
    u8 *object = (u8 *)D_003DE970[msg[2]].v[msg[0]];
    u8 *state;
    u8 mode;

    if (object != NULL && object[0x20] != 0xFE && object[0x20] != 0xFD) {
        state = *(u8 **)(object + 0xAC);
        mode = msg[1];
        if (state[0xBC] == 0 || mode == 2) {
            state[0xBC] = mode;
        }
    }
    return 3;
}
