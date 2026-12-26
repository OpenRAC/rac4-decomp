/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x20];
    s16 f20;
    u8 f22;
    u8 f23;
    f32 f24;
    f32 f28;
    u8 f2C;
    u8 f2D;
    u8 f2E;
    u8 f2F;
    u8 f30;
    u8 f31;
} ChargeBlastVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x13];
    u16 mode_flags;
    u8 pad36[0x76];
    ChargeBlastVars *vars;
    u8 padB0[0xC];
    s16 class_id;
    u8 fBE;
} Moby;

typedef struct {
    vu0_q velocity;
    s32 owner;
    s32 flags;
    u8 pad18[0x18];
} Damage;

extern s32 game_frame_count;
extern vu0_q ground_sheet_normal[];
extern vu0_q ground_sheet_lift_axis[];
vu0_q *ground_sheet_normal_ptr = ground_sheet_normal;
vu0_q *ground_sheet_lift_axis_ptr = ground_sheet_lift_axis;

extern s32 timer_tick_short(s16 *);
extern s32 timer_tick_byte(void *);
extern void moby_delete_pal(void *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void func_00474368(void *, s32, s32);
extern void moby_damage_queue(Moby *, Damage *);
extern s32 sound_play_moby_pal(s32, s32, void *);
extern vu0_q func_004FF150(vu0_q, vu0_q);
extern Moby **func_L01_004763C0(void);
extern s32 level_loop_exit_is_requested(void);
extern s32 func_L01_004763A0(void);
extern s32 func_L01_004763B8(void);
extern void func_L01_00476390(void);
extern vu0_q charge_blast_get_center(void);
extern void weapon10_fill_damage(Moby *, Damage *, vu0_q);
extern void charge_blast_mark_players(Moby *);
extern void moby_throw_sparks(Moby *);
extern void charge_blast_sparks_spawn(Moby *, vu0_q);
extern void charge_effects_queue_draw(Moby *);

/* Whether this is the first time the object's state is run. */
static __inline__ s32 first(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* v scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(vu0_sub_xyz(a, b)), vu0_ones()), saved));
}

/* Runs a charge that is set, flashes, bursts and fades; in its last state its wave hurts every listed object it reaches. */
void charge_blast_update(Moby *moby) {
    ChargeBlastVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        vars->f2D = 0;
        vars->f30 = 0;
        vars->f22 = 0xC;
        func_00474368(moby, 1, -1);
    case 1:
        if (!timer_tick_byte(&vars->f22)) {
            charge_effects_queue_draw(moby);
            break;
        }
        func_00474368(moby, 2, -1);
    case 2:
        if (first(moby)) {
            vars->f20 = 0x21;
        }
        if (!timer_tick_short(&vars->f20)) {
            charge_effects_queue_draw(moby);
            break;
        }
        func_00474368(moby, 3, -1);
    case 3: {
        vu0_q way = func_004FF150(vu0_scale_xyz(unit_of(*ground_sheet_lift_axis_ptr), vu0_lit_x(-1.0f)), *ground_sheet_normal_ptr);

        if (first(moby)) {
            vars->f20 = 0x19;
            vars->f23 = 0x11;
            vars->f22 = 0xC;
            vars->f2F = 0xC;
            vars->f2D = 6;
            vars->f2E = 3;
            vars->f24 = rand_angle_pal();
            vars->f28 = rand_range_pal(3.5f, 6.0f);
            charge_blast_mark_players(moby);
            charge_blast_sparks_spawn(moby, way);
            moby_throw_sparks(moby);
            if (vars->f31 < 7) {
                sound_play_moby_pal(0, 0, moby);
            }
            if (vars->f31 < 7) {
                sound_play_moby_pal(1, 0, moby);
            }
        }
        timer_tick_byte(&vars->f22);
        timer_tick_byte(&vars->f23);
        timer_tick_byte(&vars->f2F);
        if (vars->f2E >= 6) {
            timer_tick_byte(&vars->f2D);
        } else {
            vars->f2D = vars->f2E = vars->f2E + 1;
        }
        charge_effects_queue_draw(moby);
        if (timer_tick_short(&vars->f20)) {
            func_00474368(moby, 4, -1);
        }
        break;
    }
    case 4:
        if (first(moby)) {
            vars->f20 = 0x19;
        }
        timer_tick_byte(&vars->f23);
        timer_tick_byte(&vars->f2F);
        charge_effects_queue_draw(moby);
        if (timer_tick_short(&vars->f20)) {
            func_00474368(moby, 5, -1);
        }
        break;
    case 5:
        if (first(moby)) {
            vars->f20 = 0x64;
        }
        timer_tick_byte(&vars->f23);
        timer_tick_byte(&vars->f2F);
        if (timer_tick_short(&vars->f20)) {
            if (vars->f2C) {
                func_00474368(moby, 6, -1);
            } else {
                func_00474368(moby, 7, -1);
            }
        } else {
            charge_effects_queue_draw(moby);
            break;
        }
    case 6:
        if (first(moby)) {
            vars->f20 = 0x19;
        }
        if (!timer_tick_short(&vars->f20)) {
            charge_effects_queue_draw(moby);
            break;
        }
        func_00474368(moby, 7, -1);
    case 7:
        moby_delete_pal(moby);
        break;
    case 8: {
        f32 reach;

        if (level_loop_exit_is_requested()) {
            break;
        }
        if (game_frame_count < func_L01_004763A0()) {
            func_L01_00476390();
            break;
        }
        reach = ((f32)game_frame_count - (f32)(func_L01_004763A0() + 0x3A)) / 29.0f;
        if (reach <= 0.0f) {
            break;
        } else {
            Damage damage;
            s32 gone;
            s32 count;
            s32 i;
            Moby **list;

            weapon10_fill_damage(moby, &damage, 0);
            count = func_L01_004763B8();
            list = func_L01_004763C0();
            gone = 0;
            for (i = 0; i < count; i++) {
                Moby *other = list[i];

                if (other == 0 || other->state == 0xFE || other->state == 0xFD || !(other->mode_flags & 0x1000)) {
                    list[i] = 0;
                    gone++;
                } else {
                    f32 part = distance(other->position, charge_blast_get_center());

                    part /= 70.0f;
                    if (part > reach) {
                        continue;
                    }
                    damage.flags |= 0x2000000;
                    if (other->class_id == 0x20B5 || other->class_id == 0x20BE || other->class_id == 0x24BA || other->class_id == 0x2510 ||
                        other->class_id == 0x2606 || other->class_id == 0x260B || other->class_id == 0x260C) {
                        damage.flags &= ~0x2000000;
                    }
                    moby_damage_queue(other, &damage);
                    list[i] = 0;
                }
            }
            if (gone >= count) {
                func_L01_00476390();
                vars->f31 = 0;
            }
        }
        break;
    }
    }
}
