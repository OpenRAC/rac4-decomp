/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/level_05.h"

typedef struct {
    u8 pad0[0x114];
    f32 near;
    f32 far;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xAC - 0x21];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
} Hero;

typedef struct {
    u8 pad0[0x1D0];
    Moby *mobys[4];
} Players;

extern s32 D_0021E694, D_0021E698;
extern Hero *hero_list[];
extern Players *func_0047D4E8(void);

/* Distance of two points on the ground plane. */
static __inline__ f32 distance(vu0_q a, vu0_q b)
{
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(vu0_sub_xyz(a, b))), saved));
}

/* Tells whether a point is within the reach that an object has in its state. */
static __inline__ u8 is_within(Moby *moby, Vars *vars, vu0_q position)
{
    u8 result;

    return result = distance(moby->position, position) < (moby->state == 1 ? vars->near : vars->far);
}

/* Tells whether any player or, in a game with more than one, the object that a player steers is within reach. */
s32 func_L05_003E6A18(Moby *moby)
{
    Vars *vars = moby->vars;
    Hero *hero;
    s32 i;
    s32 k;

    for (i = 0; hero = hero_list[i], i < 10; i++) {
        if (hero != 0 && is_within(moby, vars, hero->position)) {
            return 1;
        }
    }
    if (D_0021E694 == 0 && D_0021E698 == 1) {
        return 0;
    }
    for (k = 0; k < 4; k++) {
        Moby *other = func_0047D4E8()->mobys[k];

        if (other != 0 && is_within(moby, vars, other->position)) {
            return 1;
        }
    }
    return 0;
}
