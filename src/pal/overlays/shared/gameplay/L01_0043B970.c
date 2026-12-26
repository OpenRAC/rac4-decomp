#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct State {
    u8 pad0[0x1E0];
    s32 f1E0;
    u8 pad1E4[0x410 - 0x1E4];
    s32 f410;
} State;

typedef struct Obj {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    State *fAC;
} Obj;

extern s32 moby_get_jump_state_pal(void *arg0);
extern void moby_change_state_level(void *arg0, s32 arg1, s32 arg2);

s32 func_L01_0043B970(Obj *arg0)
{
    State *state = arg0->fAC;

    if ((u32)(arg0->f20 - 11) < 3 || moby_get_jump_state_pal(arg0) != 0 || arg0->f20 == 8) {
        return 0;
    }
    switch (state->f410) {
    case 4:
        if (state->f1E0 != 0) {
            moby_change_state_level(arg0, 4, -1);
        }
        return 1;
    case 1:
        if (state->f1E0 != 0) {
            moby_change_state_level(arg0, 5, -1);
        }
        return 1;
    }
    return 0;
}
