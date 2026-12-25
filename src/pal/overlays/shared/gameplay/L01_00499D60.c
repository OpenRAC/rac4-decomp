#include "common.h"

typedef struct {
    u8 pad00[4];
    s32 value;
    u8 pad08[0x4C];
    s32 limit;
    s32 id;
} State;

typedef struct {
    u8 pad00[0xAC];
    State *state;
} Object;

extern s32 D_0021E8A4;
extern s32 D_0021E8A8;

s32 func_L01_00499D60(Object *object)
{
    State *state = object->state;
    if (!D_0021E8A4 && D_0021E8A8 == 1 && state->id == 0x1F7) {
        return 1;
    }
    return state->value >= state->limit;
}
