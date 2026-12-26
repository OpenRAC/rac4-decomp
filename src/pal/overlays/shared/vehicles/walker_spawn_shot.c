/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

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

extern u8 cheat_values[8];
extern s32 multiplayer_match_mode;
extern u8 D_L01_003BDE20[];
s32 D_L01_002225D4 = 0x80404040;

extern s32 random_next_int(void);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern Shot *shot_spawn(vu0_q *, vu0_q *, Moby *, s32, s32 *, s32, s32, f32, f32);
extern void shot_set_kind_pal(Shot *, s32);
extern void shot_set_color_pal(Shot *, s32);
extern void shot_set_life_pal(Shot *, s32);
extern void shot_set_flags_pal(Shot *, s32);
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
    shot = shot_spawn(&position, &step, moby, side, &D_L01_002225D4, life, id, 6.0f, *(f32 *)(weapon + 0x318));
    if (shot != 0) {
        if (multiplayer_match_mode != 1) {
            if (cheat_values[6]) {
                shot_set_flags_pal(shot, 0xC00);
            } else {
                shot_set_flags_pal(shot, 0x800);
            }
        }
        shot_set_kind_pal(shot, 0);
        shot_set_color_pal(shot, *(s32 *)(weapon + 0x30C));
        shot_set_life_pal(shot, 0x32);
        if (link != 0) {
            shot->f90 = *link;
        }
        sound_play_moby_pal(1, 0, moby);
        color = *(s32 *)((*(s32 *)(weapon + 0x30C) << 4) + D_L01_003BDE20);
        flash_spawn(moby, vu0_axis_w(), 0.75f, 0.75f, 0, bone, color | 0x40000000, color | 0x80000000, 1.0f);
        other = *(Moby **)(vars + 0x320);
        if (other != 0 && other->kind == 0x20EC) {
            shot_set_flags_pal(shot, 1);
        }
    }
    return shot;
}
