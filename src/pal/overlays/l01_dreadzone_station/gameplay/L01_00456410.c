/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad000[0x100];
    f32 stick_x;
    f32 stick_y;
    u8 pad108[0x19C - 0x108];
    s32 f19C;
    s32 f1A0;
    s32 f1A4;
    u8 pad1A8[0x354 - 0x1A8];
    s32 f354[7];
    u8 pad370[0x5C0 - 0x370];
} Pad;

typedef struct {
    u8 pad0000[0x120];
    vu0_q f120;
    u8 pad0130[0x2664 - 0x130];
    u8 f2664;
    u8 pad2665[0x2E08 - 0x2665];
    f32 f2E08;
    u8 pad2E0C[0x2E38 - 0x2E0C];
    f32 f2E38;
    u8 pad2E3C[0x2ED3 - 0x2E3C];
    u8 f2ED3;
    u8 pad2ED4[0x2F00 - 0x2ED4];
    u8 *f2F00;
    u8 pad2F04[0x2F10 - 0x2F04];
    s32 f2F10;
} Player;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Target;

typedef struct {
    s32 f0;
    u8 pad04[0x38 - 0x4];
    f32 f38;
    u8 f3C;
    u8 pad3D;
    u8 f3E;
    u8 f3F;
    s16 f40;
    u8 pad42[2];
    Target *f44;
    Player *f48;
    Pad *f4C;
    u8 pad50[0x68 - 0x50];
    s32 f68;
    s32 f6C;
} Vars;

typedef struct {
    u8 pad00[0x69];
    u8 f69;
    u8 pad6A[0xAC - 0x6A];
    Vars *vars;
} Moby;

extern s32 D_0021E8A4[1];
extern s32 D_0021E8A8[1];
extern s32 D_0021E974[1];
extern s32 D_00222C50[2];
extern Pad D_00397320[];
extern s32 func_0049B0E0(s32);
extern void func_L01_005DBE80(s32, s32);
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
void func_L01_00456410(Moby *moby) {
    Vars *vars = moby->vars;
    Pad *out;

    if (moby->f69 >= 1 && moby->f69 <= 3) {
        D_0021E974[0]++;
        vars->f48->f2ED3 = 1;
        if (vars->f4C == 0) {
            return;
        }
        if (func_0049B0E0(vars->f0) && (vars->f4C->f1A4 & 0x800)) {
            func_L01_005DBE80(vars->f48->f2F10, 1);
            return;
        }
        if (vars->f40 == 0) {
            pad_reset_input(vars->f48->f2F00);
            fill_words(vars->f48->f2F00 + 0x354, 0, 0x1C);
            vars->f48->f120 = 0;
            return;
        }
        if (vars->f40 & 1) {
            vu0_q stick;
            f32 x = vars->f4C->stick_x;
            f32 size = fabs_asm(x);
            f32 turn;

            stick = vu0_set_y(vu0_set_x(*(vu0_q *)D_00222C50, vu0_float_x(x)), vu0_float_x(-vars->f4C->stick_y));
            vars->f48->f2E38 = length_of(stick);
            vars->f48->f2E08 = length_acc(stick);
            if (vars->f3F == 0) {
                vars->f68 = step_down(vars->f68, x, size, 0.0f);
            } else {
                vars->f68 = step_up(vars->f68, x, size, 0.0f);
            }
            out = &D_00397320[vars->f3C];
            turn = fabs_asm(vars->f4C->stick_x * 0.5f);
            if (vars->f3F == 0) {
                turn = -turn;
            }
            out->stick_x = turn;
            vars->f38 = fabs_asm(vars->f4C->stick_x) * 0.18849558f;
        } else if (vars->f40 & 2) {
            f32 y = vars->f4C->stick_y;
            Player *player;
            Pad *target;

            vars->f48->f2E38 = 0.0f;
            player = vars->f48;
            player->f2E08 = 0.0f;
            vars->f6C = step_down(vars->f6C, y, fabs_asm(y), player->f2E08);
            target = &D_00397320[vars->f3C];
            target->stick_y = -fabs_asm(vars->f4C->stick_y * 0.5f);
            vars->f38 = fabs_asm(vars->f4C->stick_y) * 0.18849558f;
        }
        if (vars->f40 & 0x200) {
            vars->f48->f2664 = 0;
            if ((vars->f3E != 0 && (vars->f4C->f1A0 & 8)) || (vars->f4C->f1A0 & 0x20)) {
                s32 i;

                for (i = 0; i < 7; i++) {
                    D_00397320[vars->f3C].f354[i] = 0x20;
                }
                if (D_0021E8A4[0] == 0 && D_0021E8A8[0] == 1 && vars->f0 == 1) {
                    moby_damage_sphere(moby, vars->f44->position, 0x800, 0, 1.0f, 10.0f, 1.0f, 1, 0);
                }
            }
        }
        out = &D_00397320[vars->f3C];
        out->f19C = vars->f4C->f19C;
    }
}
