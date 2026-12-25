/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"

typedef struct {
    vu0_q position;
    vu0_q pull;
    vu0_q pad20[2];
} End;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 f18;
    u8 pad1C[0x14];
    End ends[2];
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x2EF0 - 0xB0];
    Moby *f2EF0;
    u8 pad2EF4[0x2F00 - 0x2EF4];
    s32 f2F00;
} Player;

char D_L01_00223DB0[8] __attribute__((section(".sbss"))) = "";
extern s32 libc_sprintf(char *, const char *, ...);
extern void func_00439288(s32, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454370(f32, f32);
extern s32 func_00454480(s32, s32, f32);
extern void func_0046D258(Moby *, s32, vu0_q *);
extern f32 func_00472EB8(f32, f32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern void func_L01_005DBF08(s32, f32);
extern void func_L01_005DBEE8(char *, s32, f32);

/* The heading from one point to another. */
static __inline__ f32 heading(vu0_q to, vu0_q from) {
    return func_00454208(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Stretch the two sparks between two players, and show the seconds that are left: a text that grows and
 * changes colour, a sound and a pad rumble each second. The second spark lies 0x80 bytes behind the first. */
void func_L01_00494B48(Moby *moby, Player *first, Player *second) {
    Vars *vars = moby->vars;
    vu0_q position, forward, back, unit;
    Vars *strand;
    s32 i, seconds;
    f32 time, fraction;

    for (i = 0, strand = vars; i < 2; i++, strand = (Vars *)((u8 *)strand + 0x80)) {
        vu0_q way;
        func_0046D258(first->f2EF0, 4, &position);
        strand->ends[0].position = position;
        way = vu0_sub_xyz(first->position, second->position);
        unit = vu0_copy(way);
        forward = unit;
        vu0_normalize(&forward);
        way = vu0_add_z(way, vu0_float_x(fabs_asm(func_00454370(heading(second->position, first->position), 3.14159274f)) / 3.14159274f * 0.2f));
        strand->ends[0].pull = vu0_scale_xyz(way, vu0_float_x(func_00472EB8(0.95f, 1.05f)));
        func_0046D258(second->f2EF0, 4, &position);
        strand->ends[1].position = position;
        way = vu0_sub_xyz(second->position, first->position);
        unit = vu0_copy(way);
        back = unit;
        vu0_normalize(&back);
        way = vu0_add_z(way, vu0_float_x(fabs_asm(func_00454370(heading(first->position, second->position), 3.14159274f)) / 3.14159274f * 0.2f));
        strand->ends[1].pull = way;
    }
    time = (f32)vars->f18 / 50.0f;
    seconds = (s32)time;
    fraction = time / 10.0f;
    libc_sprintf(D_L01_00223DB0, "%1.2f", time);
    func_L01_005DBEE8(D_L01_00223DB0, func_00454480(0x803030F0, 0x80F03030, fraction), func_00475FB0(2.0f, 1.5f, fraction));
    if (vars->f14 != seconds) {
        func_004E2EF0(1, 0, moby);
        func_00439288(6, first->f2F00);
        func_00439288(6, second->f2F00);
        func_L01_005DBF08(0x80FFFFFF, 1.5f);
        vars->f14 = seconds;
    }
}
