/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q position;
    vu0_q pull;
    vu0_q pad20[2];
} End;

typedef struct {
    u8 pad0[0x14];
    s32 shown_seconds;
    s32 frames_left;
    u8 pad1C[0x14];
    End ends[2];
} TetherCountdownVars;

typedef struct {
    u8 pad0[0xAC];
    TetherCountdownVars *vars;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *moby;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 f2F00;
} Player;

char player_tether_countdown_text[8] __attribute__((section(".sbss"))) = "";
extern s32 libc_sprintf(char *, const char *, ...);
extern void rumble_start_id(s32, s32);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_sub_pal(f32, f32);
extern s32 color_mix_pal(s32, s32, f32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void func_L01_005DBF08(s32, f32);
extern void func_L01_005DBEE8(char *, s32, f32);

/* The heading from one point to another. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return math_atan2_pal(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Stretch the two sparks between two players, and show the seconds that are left: a text that grows and
 * changes colour, a sound and a pad rumble each second. The second spark lies 0x80 bytes behind the first. */
void player_tether_draw_countdown(Moby *moby, Player *first, Player *second) {
    TetherCountdownVars *vars = moby->vars;
    vu0_q position, forward, back, unit;
    TetherCountdownVars *strand;
    s32 i, seconds;
    f32 time, fraction;

    for (i = 0, strand = vars; i < 2; i++, strand = (TetherCountdownVars *)((u8 *)strand + 0x80)) {
        vu0_q way;
        moby_joint_world_position_pal(first->moby, 4, &position);
        strand->ends[0].position = position;
        way = vu0_sub_xyz(first->position, second->position);
        unit = vu0_copy(way);
        forward = unit;
        vu0_normalize(&forward);
        way = vu0_add_z(way, vu0_float_x(fabs_asm(angle_sub_pal(heading(second->position, first->position), 3.14159274f)) / 3.14159274f * 0.2f));
        strand->ends[0].pull = vu0_scale_xyz(way, vu0_float_x(rand_range_pal(0.95f, 1.05f)));
        moby_joint_world_position_pal(second->moby, 4, &position);
        strand->ends[1].position = position;
        way = vu0_sub_xyz(second->position, first->position);
        unit = vu0_copy(way);
        back = unit;
        vu0_normalize(&back);
        way = vu0_add_z(way, vu0_float_x(fabs_asm(angle_sub_pal(heading(first->position, second->position), 3.14159274f)) / 3.14159274f * 0.2f));
        strand->ends[1].pull = way;
    }
    time = (f32)vars->frames_left / 50.0f;
    seconds = (s32)time;
    fraction = time / 10.0f;
    libc_sprintf(player_tether_countdown_text, "%1.2f", time);
    func_L01_005DBEE8(player_tether_countdown_text, color_mix_pal(0x803030F0, 0x80F03030, fraction), lerp_float_pal(2.0f, 1.5f, fraction));
    if (vars->shown_seconds != seconds) {
        sound_play_moby_pal(1, 0, moby);
        rumble_start_id(6, first->f2F00);
        rumble_start_id(6, second->f2F00);
        func_L01_005DBF08(0x80FFFFFF, 1.5f);
        vars->shown_seconds = seconds;
    }
}
