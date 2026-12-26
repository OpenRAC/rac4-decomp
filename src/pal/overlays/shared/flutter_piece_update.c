/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity[1];
    u8 pad10[0xC];
    s32 life;
    f32 min_fall;
    s32 direction;
    f32 spin;
    f32 swing;
} Vars;
typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0xD];
    u8 f31;
    u8 pad32[0x7A];
    Vars *vars;
    u8 padB0[0x40];
    f32 roll;
    u8 padF4[4];
    f32 yaw;
} Moby;

f32 D_L01_00220E48[1] = {0.97f};

extern f32 angle_add_pal(f32, f32);
extern s32 timer_tick_pal(s32 *);
extern s32 timer_tick_byte(u8 *);
extern void moby_delete_pal(Moby *);

/* Moves a fluttering piece: it slows down, falls no faster than its limit, swings from side to side and fades out at the end. */
void flutter_piece_update(Moby *moby) {
    Vars *vars = moby->vars;

    moby->position = vu0_add_xyz(moby->position, vars->velocity[0]);
    vars->velocity[0] = vu0_scale_x(vars->velocity[0], vu0_load_x(D_L01_00220E48[0]));
    vars->velocity[0] = vu0_scale_y(vars->velocity[0], vu0_load_x(D_L01_00220E48[0]));
    vars->velocity[0] = vu0_sub_z(vars->velocity[0], vu0_const_x(0x3B83126F));
    vars->velocity[0] = vu0_max_z(vars->velocity[0], vu0_load_x(vars->min_fall));
    moby->yaw = angle_add_pal(moby->yaw, vars->spin);
    moby->roll = angle_add_pal(moby->roll, vars->swing * (f32)vars->direction);
    if (0.7853982f < fabs_asm(moby->roll)) {
        vars->direction = -vars->direction;
    }
    if (timer_tick_pal(&vars->life) != 0 || moby->f31 == 0) {
        moby_delete_pal(moby);
    } else if (vars->life < 25 && timer_tick_byte(&moby->opacity) != 0) {
        moby_delete_pal(moby);
    }
}
