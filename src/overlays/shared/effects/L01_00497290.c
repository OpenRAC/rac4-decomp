/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Type3;

typedef struct {
    vu0_q direction;
    vu0_q f10;
    vu0_q start_position;
    u8 pad30[0x4];
    f32 scale;
    s32 spawn_frame;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x4];
    Type3 *f24;
    u8 pad28[0x8];
    u8 f30;
    u8 f31;
    u16 f32;
    u8 pad34[0x3C];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[0x8];
    s32 fB8;
    u8 padBC[0x34];
    f32 fF0;
    f32 fF4;
    f32 fF8;
} Moby;

extern s32 game_frame_count[1];
extern Moby *moby_spawn(s32 classId, s32 privateSize);
extern f32 math_atan2(f32 x, f32 y);
extern void func_00479580(void *arg0, s32 arg1);
extern void moby_set_state(void *object, u8 state, s32 type);
extern void moby_update_bounds(void *object);

/* Returns the length of a vector in the ground plane. */
static inline f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* Spawns a class 0x267F moby at a position, pointed along a direction, and fills its pvars with
   the direction, a second vector, the start position, the frame and a scale. Returns the moby,
   or 0 when none is free. */
Moby *func_L01_00497290(s32 owner, vu0_q position, vu0_q direction, vu0_q extra, f32 scale) {
    Moby *moby;
    Vars *vars;
    f32 pitch;

    moby = moby_spawn(0x267F, 0x50);
    if (moby != 0) {
        moby->fB8 = owner;
        moby->f10 = position;
        moby->fF0 = 0.0f;
        pitch = math_atan2(flat_length(direction), vec_z(direction));
        moby->fF4 = -pitch;
        moby->fF8 = math_atan2(vec_x(direction), vec_y(direction));
        moby->f30 = 0xFF;
        moby->f32 = 0x40;
        moby->f31 = 1;
        moby->f70 = moby->f24->f24 * 5.0f;
        func_00479580(moby, 0x80103080);
        vars = moby->fAC;
        vars->direction = direction;
        vars->f10 = extra;
        vars->scale = scale;
        vars->start_position = position;
        vars->spawn_frame = game_frame_count[0];
        moby_set_state(moby, 0, -1);
        moby_update_bounds(moby);
    }
    return moby;
}
