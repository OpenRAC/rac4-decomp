#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Hero {
    u8 _p0[0xB0];
    vu0_q rotation;
    f32 fC0;
    f32 fC4;
    u8 _pC8[0x3D6 - 0xC8];
    s16 f3D6;
    u8 _p3D8[0x25C4 - 0x3D8];
    f32 time_scale;
    u8 _p25C8[0x25CC - 0x25C8];
    s32 state;
    u8 _p25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 _p25D8[0x2659 - 0x25D8];
    u8 gravity_mode;
    u8 _p265A[0x266D - 0x265A];
    u8 is_local;
    u8 _p266E[0x2F10 - 0x266E];
    s32 player_index;
} Hero;

extern f32 hero_motion_rate_scale;
extern f32 seconds_per_frame;
extern s32 game_frame_count;
extern u8 remote_hero_tilt_throttle;

extern f32 angle_spring_step(f32 *position, f32 *velocity, s32 mode, f32 target, f32 acceleration, f32 damping, f32 limit);
extern void hero_rotate(Hero *, f32, f32, f32);
extern void hero_tilt_toward_up(Hero *);

// Picks the mode (1 while +0x3D6 is set, else +0x2659). Mode 0 returns early for some +0x25CC/+0x25D4
// values, or when +0x266D is clear, `remote_hero_tilt_throttle` is set and +0x2F10 & 7 differs from `game_frame_count` & 7; else it
// eases +0xC0 and +0xC4 towards zero with `angle_spring_step` and applies them with `hero_rotate`.
// Modes 1 and 2 call `hero_tilt_toward_up`.
void hero_update_tilt(Hero *p)
{
    s32 mode;
    s32 cc;
    vu0_q v;

    mode = p->gravity_mode;
    if (p->f3D6 != 0) {
        mode = 1;
    }
    switch (mode) {
    case 0:
        cc = p->state;
        if (cc == 0x24 || cc == 0x25) {
            return;
        }
        if (p->state_type == 0x11 || cc == 0x76 || cc == 0x30 || cc == 0x2C || cc == 0x2B) {
            return;
        }
        if (p->is_local == 0 && remote_hero_tilt_throttle != 0) {
            if ((p->player_index & 7) != (game_frame_count & 7)) {
                return;
            }
        }
        v = p->rotation;
        angle_spring_step((f32 *)&v, &p->fC0, 0, 0.0f, hero_motion_rate_scale * 0.015f * p->time_scale,
                      hero_motion_rate_scale * 0.3f * p->time_scale, seconds_per_frame * 5.2359877f * p->time_scale);
        angle_spring_step((f32 *)&v + 1, &p->fC4, 0, 0.0f, hero_motion_rate_scale * 0.015f * p->time_scale,
                      hero_motion_rate_scale * 0.3f * p->time_scale, seconds_per_frame * 5.2359877f * p->time_scale);
        hero_rotate(p, p->fC0, p->fC4, 0.0f);
        break;
    case 1:
    case 2:
        hero_tilt_toward_up(p);
        break;
    }
}
