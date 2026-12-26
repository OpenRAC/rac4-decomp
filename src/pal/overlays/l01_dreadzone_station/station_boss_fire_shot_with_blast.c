/* cflags: @divpad -mno-split-addresses -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "pal/effect_0041B550.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern PalEffectQuad D_00222C50;
extern void moby_joint_world_position_pal(u8 *, s32, vu0_q *);
extern s32 station_boss_shot_spawn(u8 *, u8 *, vu0_q *, vu0_q *, vu0_q *, s32, u32, f32, f32, f32, f32);

static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_copy_in(v, length, saved);
}

static __inline__ void add_half(vu0_q *point, const vu0_q *way) {
    *point = vu0_add_xyz(*point, vu0_scale_xyz(*way, vu0_scalar(0x3F000000)));
}

/* Fires a shot of the station boss from its first joint and sets off an explosion there. */
void station_boss_fire_shot_with_blast(u8 *object) {
    vu0_q top;
    vu0_q point;
    vu0_q way;
    vu0_q step;
    vu0_q *aim;
    u8 *vars;

    if (object && (vars = *(u8 **)(object + 0xAC))) {
        way = resized(*(vu0_q *)(object + 0xC0), 0.10000001f);
        aim = &top;
        *aim = *(vu0_q *)(vars + 0x310);
        moby_joint_world_position_pal(object, 0, &point);
        step = vu0_scale_xyz(*(vu0_q *)(object + 0xD0), vu0_const_x(0x3F000000));
        point = vu0_add_xyz(point, step);
        *(s32 *)(vars + 0x6A0) = station_boss_shot_spawn(object, *(u8 **)(vars + 0x320), &point, &way, aim, -1, 0xFFFFFFFF, 1.0f, 0.10000001f, 1.0f,
                                                  (f32)vars[0x28A]);
        explosion_spawn(point, 0, 2, 2, 2, 0x19, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                      0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, D_00222C50);
    }
}
