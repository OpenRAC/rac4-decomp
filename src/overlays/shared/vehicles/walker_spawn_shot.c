/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0xAC];
    u8 *vars;
    u8 padB0[0xC];
    s16 kind;
} Moby;

typedef struct {
    u8 pad0[0x90];
    s32 f90;
} Shot;

typedef struct {
    s16 f0;
    u8 f2;
} Settings;

extern Settings D_0021DE34;
extern s32 multiplayer_match_mode;
extern u8 shot_colors_l01[];
s32 D_00222524 = 0x80404040;

extern s32 random_next_int(void);
extern s32 sound_play_moby(s32, s32, Moby *);
extern Shot *shot_spawn(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, s32, f32, f32);
extern void shot_set_kind(Shot *, s32);
extern void shot_set_color(Shot *, s32);
extern void shot_set_life(Shot *, s32);
extern void shot_set_flags(Shot *, s32);
extern void flash_spawn(Moby *, vu0_q, f32, f32, s32, s32, s32, s32, f32);

/* Fires a shot from a position along a direction, turned to a random side, and sets its options, its sound and its flash. */
Shot *walker_spawn_shot(Moby *moby, s32 bone, vu0_q position, vu0_q step, s32 *link, u8 *target, s32 life) {
    u8 *vars = moby->vars;
    u8 *weapon = *(u8 **)(vars + 0x2E0);
    s32 id = -1;
    s32 side;
    s32 color;
    Shot *shot;
    Moby *other;

    if (target != 0) {
        id = *(s32 *)(target + 0x30);
    }
    side = -1;
    if (!(random_next_int() & 3)) {
        side = 1;
    }
    shot = shot_spawn(&position, &step, moby, side, &D_00222524, life, id, 6.0f, *(f32 *)(weapon + 0x318));
    if (shot != 0) {
        if (multiplayer_match_mode != 1) {
            if (D_0021DE34.f2) {
                shot_set_flags(shot, 0xC00);
            } else {
                shot_set_flags(shot, 0x800);
            }
        }
        shot_set_kind(shot, 0);
        shot_set_color(shot, *(s32 *)(weapon + 0x30C));
        shot_set_life(shot, 0x3C);
        if (link != 0) {
            shot->f90 = *link;
        }
        sound_play_moby(1, 0, moby);
        color = *(s32 *)((*(s32 *)(weapon + 0x30C) << 4) + shot_colors_l01);
        flash_spawn(moby, vu0_axis_w(), 0.75f, 0.75f, 0, bone, color | 0x40000000, color | 0x80000000, 1.0f);
        other = *(Moby **)(vars + 0x320);
        if (other != 0 && other->kind == 0x20EC) {
            shot_set_flags(shot, 1);
        }
    }
    return shot;
}
