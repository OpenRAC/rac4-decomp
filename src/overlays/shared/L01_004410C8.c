/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[0x3E];
} Part;

typedef struct {
    u8 pad0[0x45];
    u8 f45;
    u8 pad46[2];
    s16 f48;
    u8 pad4A[2];
    f32 f4C;
    u8 pad50[8];
    f32 f58;
    f32 f5C;
    u8 pad60[0x40];
    vu0_q fA0;
    vu0_q fB0;
    u8 padC0[0x10];
    vu0_q fD0[4];
    Part f110[4];
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[2];
    u8 f23;
    u8 pad24[0x4C];
    f32 f70;
    u8 pad74[0x38];
    Vars *fAC;
    u8 padB0[8];
    s32 fB8;
    u8 padBC[2];
    u8 fBE;
    u8 padBF;
    vu0_q fC0[3];
    u8 padF0[0x10];
} Moby;

extern Moby *moby_array;
extern s32 game_frame_count;
extern vu0_q func_L01_00440A60(Moby *, s32);
extern void func_L01_00440D88(Moby *);
extern s32 func_L01_00440FC0(Moby *);
extern void func_L01_00441060(Moby *, f32);
extern void func_L01_0043FD08(Moby *);
extern f32 rand_range(f32, f32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, Moby *, s32);
extern s32 timer_tick_short(s16 *);
extern s32 rand_int(s32, s32);
extern void moby_set_state(Moby *, s32, s32);
extern void func_004E1A58(Moby *, s32);
extern void func_0046C7D0(Moby *, Part *);
extern void moby_delete(Moby *);

/* Says once for each state that it has just begun. */
static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b, vu0_q ones, vu0_q *saved) {
    vu0_q sum = vu0_sum_lo_xyz(vu0_mul(a, b), ones);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Scales the two level axes and the upright one. */
static __inline__ void stretch(Moby *moby, f32 wide, f32 high) {
    if (wide != 1.0f) {
        moby->fC0[0] = vu0_scale_xyz(moby->fC0[0], vu0_float_x(wide));
        moby->fC0[1] = vu0_scale_xyz(moby->fC0[1], vu0_float_x(wide));
    }
    if (high != 1.0f) {
        moby->fC0[2] = vu0_scale_xyz(moby->fC0[2], vu0_float_x(high));
    }
}

/* A row at the length of the check, a tenth times five. */
static __inline__ vu0_q reach(const vu0_q *row, vu0_q tenth, vu0_q five) {
    vu0_q v = *row;

    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(tenth));
    __asm__("vmulx.xyz %0, %0, %1x" : "+j"(v) : "j"(five));
    return v;
}

/* The last states of a vehicle: it stretches and shrinks back, checks the way above it, fades out, drops its four parts and is removed. */
void func_L01_004410C8(Moby *moby) {
    Vars *vars = moby->fAC;

    switch (moby->f20) {
    case 4: {
        vu0_q five, ones, tenth;
        vu0_q *rows;
        s32 i;
        vu0_q saved[1], from[1], to[1];
        s32 first = first_time(moby);

        tenth = vu0_const_x(0x3DCCCCCD);
        five = vu0_const_x(0x40A00000);
        rows = moby->fC0;
        if (first) {
            qzero(&vars->fA0);
            ones = vu0_ones();
            for (i = 0; i < 4; i++) {
                vars->fD0[i] = func_L01_00440A60(moby, i);
            }
            vars->f4C = rand_range(0.997f, 0.999f);
            sound_play_moby(0, 4, moby);
            vars->f58 = 1.003f;
            vars->f5C = dot(vars->fB0, rows[2], ones, saved) * 1.07f;
        }
        vars->f5C -= 0.007f;
        vars->f5C = vars->f5C < 1.0f ? 1.0f : vars->f5C;
        if (vars->f5C > 1.0f) {
            stretch(moby, vars->f5C, vars->f4C);
        }
        from[0] = vu0_add_xyz(moby->f10, reach(&rows[2], tenth, five));
        to[0] = vu0_sub_xyz(moby->f10, reach(&rows[2], tenth, five));
        if (((moby - moby_array + game_frame_count) & 3) == 0 && coll_test_line(from, to, 0, moby, 0) == 0) {
            func_L01_0043FD08(moby);
            break;
        }
        func_L01_00440D88(moby);
        func_L01_00440FC0(moby);
        func_L01_00441060(moby, -1.0f);
    }
        /* fallthrough */
    case 5:
        if (timer_tick_short(&vars->f48) != 0) {
            func_L01_0043FD08(moby);
        }
        break;
    case 7:
        if (first_time(moby)) {
            vars->f45 = rand_int(1, 3);
        }
        moby->f23 -= vars->f45;
        moby->f70 *= 0.997f;
        if (moby->f23 == 0 || moby->f23 >= 0x80) {
            moby->f23 = 0;
            moby_set_state(moby, 8, -1);
        }
        func_L01_00441060(moby, -1.0f);
        break;
    case 8: {
        s32 i;

        moby->fB8 = 0;
        func_004E1A58(moby, 1);
        for (i = 0; i < 4; i++) {
            if (vars->f110[i].f1 != 0) {
                func_0046C7D0(moby, &vars->f110[i]);
            }
        }
        moby_delete(moby);
        break;
    }
    }
}
