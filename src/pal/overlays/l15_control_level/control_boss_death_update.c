/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

typedef struct ControlBossVars ControlBossVars;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x55 - 0x20];
    u8 anim_flags;
    u8 pad56[0x6A - 0x56];
    u16 state_frames;
    u8 pad6C[0xAC - 0x6C];
    ControlBossVars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

struct ControlBossVars {
    u8 pad000[0x108];
    Moby *first_part;
    Moby *second_part;
    u8 pad110[0x1CC - 0x110];
    s32 spark_timer;
    u8 pad1D0[0x2F0 - 0x1D0];
    vu0_q f2F0;
    u8 pad300[0x302 - 0x300];
    s16 f302;
    u8 pad304[0x32C - 0x304];
    f32 f32C;
};

extern s32 D_002225A0;
extern s32 zero_vector;

extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void moby_emit_drifting_volume_particles(void *, Moby *, vu0_q, s32, s32, s32, s32, f32);
extern s32 timer_tick_pal(s32 *);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern void moby_set_anim(Moby *, s32, s32, f32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern vu0_q moby_get_random_surface_point(Moby *, s32);
extern void ui_overlays_request(s32, s32, s32);
extern s32 sound_play_class_at(s32, s32, Moby *, s32, s32);
extern void func_L15_004DF1B8(Moby *, s32, f32);

/* Whether the object enters its state in this frame; marks it as entered. */
static __inline__ s32 enter_state(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Per-frame update of an object with two parts that is breaking down: sparks at one of the three at random times, then one large burst, and it goes three seconds later. */
void control_boss_death_update(Moby *moby) {
    ControlBossVars *vars = moby->pvars;

    if (enter_state(moby)) {
        moby_set_anim(vars->first_part, 0x20, 8, 0.0f);
        vars->first_part->anim_flags |= 0x10;
        func_L15_004DF1B8(moby, 4, 0.0f);
        vars->spark_timer = 8;
        moby->state_frames = 0;
        vars->f2F0 = 0;
        moby_break_into_pieces(moby, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
    }
    if (timer_tick_pal(&vars->spark_timer)) {
        Moby *part = 0;

        switch (rand_int_pal(1, 3)) {
        case 1:
            part = moby;
            break;
        case 2:
            part = vars->first_part;
            break;
        case 3:
            part = vars->second_part;
            break;
        }
        if (vars->f302 == 0) {
            vu0_q place = vu0_add_xyz(moby_get_random_surface_point(part, -1), vars->f2F0);

            explosion_spawn(place, 0, 0xA, 0xA, 0xA, 0xA, 0xA, 0, rand_range_pal(0.5f, 2.0f), 0.0f, 0.0f, 0.0f, 0, 1, 0, 0, 0, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&zero_vector);
        }
        moby_emit_drifting_volume_particles(&D_002225A0, part, vu0_zero_r(), 0xFFFF, 0x4F208080, 2, 3, 1.0f);
        vars->spark_timer = rand_int_pal(2, 8);
    }
    if (vars->f32C != 0.0f) {
        if (moby->state_frames == 0) {
            sound_play_class_at(0x23, 0, moby, 0, 0x260B);
            explosion_spawn(moby->position, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 4, 4.0f, 4.0f, 0.0f, 0.0f, 1, 1, 1, 1, 1, 0, 0, 0,
                          0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)&zero_vector);
            moby_break_into_pieces(moby, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            moby_break_into_pieces(vars->second_part, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            moby_break_into_pieces(vars->first_part, 0xFFFF, vu0_zero_r(), 5.0f, 10.0f, 6.0f, 10.0f, 0xFF, -1.0f, -1.0f, 0xFA, 1, 6, 0x64, 1.0f, 1.0f, 3, 3, 0, 0);
            ui_overlays_request(0, 0x400, 0);
        }
        moby->state_frames++;
        if (moby->state_frames > 0x96) {
            moby->fBE |= 4;
        }
    }
}
