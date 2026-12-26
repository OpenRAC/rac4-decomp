/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[8];
    f32 speed;
    u8 pad0C[8];
    f32 drag;
    f32 boost;
    u8 pad1C[0x30];
    u8 moved[0xA4];
} Vars;

typedef struct {
    vu0_q push;
    u8 pad10[0x30];
} Wheel;

typedef struct {
    u8 pad00[0xF0];
    Wheel wheels[4];
} Wheels;

typedef struct {
    u8 pad00[0x20];
    u8 state;
} Moby;

/* Gives a wheel its push along a direction. */
void missile_push_trail_end(Moby *moby, Vars *vars, s32 wheel, vu0_q direction) {
    Wheels *slot = (Wheels *)((wheel << 6) + (u32)vars);
    f32 amount = (1.0f - vars->drag) * vars->boost * vars->speed;
    f32 push = amount / 10.0f * 5.4166665f;

    if (moby->state == 1) {
        push *= vars->boost;
    }
    slot->wheels[0].push = vu0_scale_xyz(direction, vu0_float_x(push));
    vars->moved[wheel] = 1;
}
