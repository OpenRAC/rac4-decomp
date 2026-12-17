#include "common.h"

typedef struct {
    u8 pad00[0x85C];
    s32 length;
    u8 pad860[0x10E70 - 0x860];
    s32 offset;
    s32 position;
} State;

void func_L00_00717BA8(State *state, s32 position)
{
    if (position == -1) {
        state->position = 0;
        return;
    }
    if (position == -2) {
        state->position = state->length - state->offset;
        return;
    }
    if (position >= 0 && position <= state->length)
        state->position = position;
}
