#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x100];
    f32 first_x;
    f32 first_y;
    f32 second_x;
    f32 second_y;
    u8 pad110[0x90];
    s32 flags;
} PlayerInputState;

typedef struct {
    u8 pad00[0x94];
    s32 playerIndex;
} InputOwner;

typedef struct {
    u8 pad00[0x2F00];
    PlayerInputState *input;
} Player;

extern void *func_00510BE8(s32 index);

/* Return 1 if any flag except 0x800 is set or either pair of axes
 * has a combined absolute displacement above 0.1. */
s32 func_L01_00524DD0(void *object)
{
    InputOwner *owner = object;
    Player *player = func_00510BE8(owner->playerIndex);
    PlayerInputState *input = player->input;

    if ((input->flags & ~0x800) ||
        fabs_asm(input->first_x) + fabs_asm(input->first_y) > 0.1f ||
        fabs_asm(input->second_x) + fabs_asm(input->second_y) > 0.1f) {
        return 1;
    }
    return 0;
}
