#include "common.h"
#include "names/pal/game.h"

typedef struct {
    s32 path;
    u8 pad04[0xC];
    f32 progress;
    f32 base_z;
    u8 direction;
    u8 pad19[7];
    s32 target;
    s32 delay;
    s32 timer;
    u8 active;
    u8 pending;
    u8 done;
} MoverState;

typedef struct {
    u8 pad00[0x18];
    f32 z;
    u8 pad1C[0x14];
    u8 marker;
    u8 pad31[0x7B];
    MoverState *state;
} Mover;

typedef struct {
    u8 pad00[2];
    s16 f02;
    u8 pad04[0x2C];
} MoverEntry;

typedef struct {
    u8 pad00[0x30];
    MoverEntry entries[0];
} MoverTable;

extern u8 *D_L05_00222B18;
extern void moby_delete(u8 *moby);
extern void moby_set_state(u8 *moby, u8 state, s32 previous);

/* Initializes a wave spawner: remembers its starting height and goes to state 1, or deletes it
   when it has no path or its path is empty. */
void func_L05_004C37A0(u8 *moby)
{
    Mover *spawner = (Mover *)moby;
    MoverState *vars;
    f32 z;
    s32 path_index;
    s32 invalid;
    u8 direction;

    do {
        direction = 1;
        z = spawner->z;
        do {
            invalid = -1;
        } while (0);
    } while (0);
    vars = spawner->state;
    path_index = vars->path;

    vars->base_z = z;
    vars->direction = direction;
    vars->progress = 0.0f;
    if (path_index == invalid || ((MoverTable *)D_L05_00222B18)->entries[path_index].f02 <= 0) {
        moby_delete(moby);
    } else {
        vars->timer = 0;
        moby_set_state(moby, 1, -1);
    }
}
