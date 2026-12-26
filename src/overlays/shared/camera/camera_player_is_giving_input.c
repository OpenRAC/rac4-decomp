#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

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

extern void *local_hero_get(s32 index);

/* Return 1 if any flag except 0x800 is set or either pair of axes
 * has a combined absolute displacement above 0.1. */
s32 camera_player_is_giving_input(void *object)
{
    InputOwner *owner = object;
    Player *player = local_hero_get(owner->playerIndex);
    PlayerInputState *input = player->input;

    if ((input->flags & ~0x800) ||
        fabs_asm(input->first_x) + fabs_asm(input->first_y) > 0.1f ||
        fabs_asm(input->second_x) + fabs_asm(input->second_y) > 0.1f) {
        return 1;
    }
    return 0;
}
