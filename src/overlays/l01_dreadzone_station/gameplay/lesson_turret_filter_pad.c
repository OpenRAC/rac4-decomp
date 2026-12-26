/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad000[0x100];
    f32 stick_x;
    f32 stick_y;
    u8 pad108[0x19C - 0x108];
    s32 f19C;
    s32 buttons;
    s32 f1A4;
    u8 pad1A8[0x354 - 0x1A8];
    s32 f354[7];
    u8 pad370[0x5C0 - 0x370];
} PadState;

typedef struct {
    u8 pad0000[0x120];
    vu0_q f120;
    u8 pad0130[0x2664 - 0x130];
    u8 item_switch_blocked;
    u8 pad2665[0x2E08 - 0x2665];
    f32 stick_amount;
    u8 pad2E0C[0x2E38 - 0x2E0C];
    f32 stick_raw_length;
    u8 pad2E3C[0x2ED3 - 0x2E3C];
    u8 f2ED3;
    u8 pad2ED4[0x2F00 - 0x2ED4];
    u8 *pad;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 player_index;
} Player;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    s32 hero_index;
    u8 pad04[0x38 - 0x4];
    f32 turn_step;
    u8 pad_copy_index;
    u8 pad3D;
    u8 f3E;
    u8 f3F;
    s16 steering_axes;
    u8 pad42[2];
    Target *target;
    Player *hero;
    PadState *saved_pad;
    u8 pad50[0x68 - 0x50];
    s32 horizontal_step_count;
    s32 vertical_step_count;
} TurretLessonVars;

typedef struct {
    u8 pad00[0x69];
    u8 state_type;
    u8 pad6A[0xAC - 0x6A];
    TurretLessonVars *vars;
} Moby;

extern s32 multiplayer_match_mode[1];
extern s32 coop_campaign_active[1];
extern s32 lesson_turret_steer_steps[1];
extern s32 D_00222B50[2];
extern PadState lesson_pad_copies_full[];
extern s32 ui_player_can_pause(s32);
extern void ui_player_open_menu_page(s32, s32);
extern void pad_reset_input(void *);
extern void fill_words(void *, s32, s32);
extern void moby_damage_sphere(void *, vu0_q, s32, s32, f32, f32, f32, s32, s32);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The same length from a sum of its own. */
static __inline__ f32 length_acc(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* Moves a count one step with the sign of a stick value beyond a limit. */
static __inline__ s32 step_down(s32 count, f32 value, f32 size, f32 limit) {
    if (size > limit) {
        if (value < limit) {
            return count + 1;
        }
        return count - 1;
    }
    return count;
}

static __inline__ s32 step_up(s32 count, f32 value, f32 size, f32 limit) {
    if (size > limit) {
        if (value < limit) {
            return count - 1;
        }
        return count + 1;
    }
    return count;
}

/* Reads the pad for the player who uses a turret: steers it by the stick, counts the steps, and passes the pad on. */
void lesson_turret_filter_pad(Moby *moby) {
    TurretLessonVars *vars = moby->vars;
    PadState *out;

    if (moby->state_type >= 1 && moby->state_type <= 3) {
        lesson_turret_steer_steps[0]++;
        vars->hero->f2ED3 = 1;
        if (vars->saved_pad == 0) {
            return;
        }
        if (ui_player_can_pause(vars->hero_index) && (vars->saved_pad->f1A4 & 0x800)) {
            ui_player_open_menu_page(vars->hero->player_index, 1);
            return;
        }
        if (vars->steering_axes == 0) {
            pad_reset_input(vars->hero->pad);
            fill_words(vars->hero->pad + 0x354, 0, 0x1C);
            vars->hero->f120 = 0;
            return;
        }
        if (vars->steering_axes & 1) {
            vu0_q stick;
            f32 x = vars->saved_pad->stick_x;
            f32 size = fabs_asm(x);
            f32 turn;

            stick = vu0_set_y(vu0_set_x(*(vu0_q *)D_00222B50, vu0_float_x(x)), vu0_float_x(-vars->saved_pad->stick_y));
            vars->hero->stick_raw_length = length_of(stick);
            vars->hero->stick_amount = length_acc(stick);
            if (vars->f3F == 0) {
                vars->horizontal_step_count = step_down(vars->horizontal_step_count, x, size, 0.0f);
            } else {
                vars->horizontal_step_count = step_up(vars->horizontal_step_count, x, size, 0.0f);
            }
            out = &lesson_pad_copies_full[vars->pad_copy_index];
            turn = fabs_asm(vars->saved_pad->stick_x * 0.5f);
            if (vars->f3F == 0) {
                turn = -turn;
            }
            out->stick_x = turn;
            vars->turn_step = fabs_asm(vars->saved_pad->stick_x) * 0.15707964f;
        } else if (vars->steering_axes & 2) {
            f32 y = vars->saved_pad->stick_y;
            Player *player;
            PadState *target;

            vars->hero->stick_raw_length = 0.0f;
            player = vars->hero;
            player->stick_amount = 0.0f;
            vars->vertical_step_count = step_down(vars->vertical_step_count, y, fabs_asm(y), player->stick_amount);
            target = &lesson_pad_copies_full[vars->pad_copy_index];
            target->stick_y = -fabs_asm(vars->saved_pad->stick_y * 0.5f);
            vars->turn_step = fabs_asm(vars->saved_pad->stick_y) * 0.15707964f;
        }
        if (vars->steering_axes & 0x200) {
            vars->hero->item_switch_blocked = 0;
            if ((vars->f3E != 0 && (vars->saved_pad->buttons & 8)) || (vars->saved_pad->buttons & 0x20)) {
                s32 i;

                for (i = 0; i < 7; i++) {
                    lesson_pad_copies_full[vars->pad_copy_index].f354[i] = 0x20;
                }
                if (multiplayer_match_mode[0] == 0 && coop_campaign_active[0] == 1 && vars->hero_index == 1) {
                    moby_damage_sphere(moby, vars->target->position, 0x800, 0, 1.0f, 10.0f, 1.0f, 1, 0);
                }
            }
        }
        out = &lesson_pad_copies_full[vars->pad_copy_index];
        out->f19C = vars->saved_pad->f19C;
    }
}
