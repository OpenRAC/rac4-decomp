/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x28A];
    u8 count;
    u8 pad28B[0x310 - 0x28B];
    vu0_q aim;
    s32 target;
    u8 pad324[0x6A0 - 0x324];
    s32 f6A0;
} StationBossVars;

typedef struct {
    u8 pad00[0xAC];
    StationBossVars *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q forward;
    vu0_q offset;
} Moby;

extern s32 D_00222B50[2];
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 station_boss_shot_spawn(Moby *, s32, vu0_q *, vu0_q *, vu0_q *, s32, u32, f32, f32, f32, f32);

/* Fires a shot of the station boss from its first joint and sets off an explosion there. */
void station_boss_fire_shot_with_blast(Moby *moby) {
    if (moby != 0) {
        StationBossVars *vars = moby->vars;

        if (vars != 0) {
            vu0_q extra;
            vu0_q position;
            vu0_q velocity;
            vu0_q *at, *kick, *from;

            velocity = vu0_resize_copy(moby->forward, 0.083333336f);
            kick = &extra;
            at = &position;
            from = &vars->aim;
            *kick = *from;
            moby_joint_world_position(moby, 0, at);
            *at = vu0_add_xyz(*at, vu0_scale_xyz(moby->offset, vu0_const_x(0x3F000000)));
            vars->f6A0 = station_boss_shot_spawn(moby, vars->target, at, &velocity, kick, -1, 0xFFFFFFFF, 1.0f, 0.083333336f, 1.0f, (f32)vars->count);
            explosion_spawn(*at, 0, 2, 2, 2, 0x19, 0, 0, 0.4f, 0.0f, 0.0f, 2.0f,
                          0, 1, 0, 0, 0, 0, 0x80800, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                          0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_00222B50);
        }
    }
}
