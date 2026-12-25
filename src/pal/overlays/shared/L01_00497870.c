/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q speed;
    vu0_q f10;
    f32 spin[4];
    vu0_q corners[24];
    vu0_q hits[24];
    f32 gravity;
    f32 f334;
    f32 size;
    u8 pad33C[4];
    s32 f340;
    s32 f344;
    s32 f348;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x49];
    u16 timer;
    u8 pad6C[0x40];
    Vars *vars;
    u8 padB0[8];
    struct Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
    f32 turn[4];
} Moby;

typedef struct {
    u8 pad00[0x10];
    u8 f10;
    u8 pad11[0xB];
    Moby *moby;
} Sound;

typedef struct {
    vu0_q f00;
    Moby *from;
    s32 flags;
    u8 f18;
    u8 f19;
    f32 damage;
    s32 f20;
} Hit;

typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
} Hero;

extern Hero *D_0021EE38;
extern s32 D_00222B9C[2];
extern s32 D_L00_00222390[2];
typedef struct {
    vu0_q place;
    u8 pad10[0x10];
    vu0_q normal;
} Contact;

extern Contact D_00239860;

extern s32 func_0041B550(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, Moby *, s32, vu0_q);
extern s32 func_004416B0(vu0_q *, vu0_q *, s32, Moby *, Hit *);
extern s32 func_004426C8(vu0_q *, f32, s32, s32);
extern void func_00449A28(void *, void (*)(Moby *), Moby *);
extern f32 func_00454328(f32, f32);
extern Sound *func_004546C8(s16);
extern void func_0046C6B0(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern void func_00474BB0(Moby *, vu0_q, s32, s32, f32, f32, f32, s32, s32);
extern f32 func_00476080(f32 *, f32, f32);
extern void func_004E2A48(s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern s32 func_004E3078(s32, s32, Moby *, vu0_q *, s32);
extern void func_L00_005ED460(vu0_q *, vu0_q *, vu0_q *, f32);
extern s32 func_L00_0060C1A0(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);
extern void func_L01_00497FA0(Moby *);
extern void func_L01_00498200(Moby *);

/* The last moby up the chain of parents, eight steps at most. */
static __inline__ Moby *root_of(Moby *m) {
    Moby *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8;

    return (p1 = m->parent) == 0 ? m
         : (p2 = p1->parent) == 0 ? p1
         : (p3 = p2->parent) == 0 ? p2
         : (p4 = p3->parent) == 0 ? p3
         : (p5 = p4->parent) == 0 ? p4
         : (p6 = p5->parent) == 0 ? p5
         : (p7 = p6->parent) == 0 ? p6
         : (p8 = p7->parent) == 0 ? p7 : p8;
}

/* Adds a vector to another in place. */
static __inline__ void add_to(vu0_q *v, vu0_q by) {
    *v = vu0_add_xyz(*v, by);
}

/* The z axis. */
static __inline__ vu0_q up_axis(void) {
    vu0_q r[1];

    r[0] = vu0_rotated_axis();
    return r[0];
}

/* Whether a sound of the moby still plays. */
static __inline__ s32 is_playing(s16 handle, Moby *moby) {
    s32 alive = 0;
    Sound *sound = func_004546C8(handle);

    if (sound != 0 && moby == sound->moby) {
        if (sound->f10) {
            alive = 1;
        }
    }
    return alive;
}

/* The square of a vector's length on the ground. */
static __inline__ f32 ground_square(vu0_q v) {
    vu0_q saved[1];

    saved[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(saved[0]);
}

/* Whether the burst is over: too old, too far from its parent, or nearly at rest. */
static __inline__ s32 is_over(Moby *moby, Vars *vars) {
    s32 over = 0;

    if (moby->timer > 250 || ground_square(vu0_sub_xyz(moby->position, moby->parent->position)) > 4096.0f ||
        ground_square(vars->speed) < 0.00040000005f) {
        over = 1;
    }
    return over;
}

/* Updates a burst of pieces: it flies, grows and marks what its corners hit; then it blows up. */
void func_L01_00497870(Moby *moby) {
    Vars *vars = moby->vars;
    Hit hit;
    vu0_q end;
    vu0_q way;
    vu0_q drag;
    s32 i;

    moby->turn[0] = func_00454328(moby->turn[0], vu0_load_f(&vars->spin[0]));
    moby->turn[1] = func_00454328(moby->turn[1], vu0_load_f(&vars->spin[1]));
    moby->turn[2] = func_00454328(moby->turn[2], vu0_load_f(&vars->spin[2]));
    moby->timer++;
    switch (moby->state) {
    case 0:
        break;
    case 1:
        add_to(&moby->position, vars->speed);
        vars->speed = vu0_sub_z(vars->speed, vu0_load_x(vars->gravity));
        func_00476080(&vars->size, 1.0f, 0.033333335f);
        if (moby->timer > 17 && func_004426C8(&moby->position, 0.4f, 2, 0)) {
            func_L00_005ED460(&vars->speed, &vars->speed, &D_00239860.normal, 1.75f);
        }
        if (!is_playing(vars->f340, moby)) {
            vars->f340 = func_004E2EF0(1, 4, moby);
        }
        if (!is_playing(vars->f344, moby)) {
            vars->f344 = func_004E2EF0(2, 4, moby);
        }
        hit.f18 = 5;
        hit.flags = 0x9800;
        hit.damage = 100.0f;
        hit.f19 = 4;
        hit.from = moby->parent;
        hit.f20 = 0;
        if (vars->size > 0.1f) {
            for (i = 0; i < 24; i++) {
                end = vu0_add_xyz(moby->position, vu0_scale_xyz(vu0_turn_xyz(*(vars->corners + i), moby->basis), vu0_load_x(vars->size)));
                if (func_004416B0(&moby->position, &end, 0, moby, &hit)) {
                    way = vu0_resize_at(&D_00239860.normal, 0.020000001f);
                    way = vu0_set_w(way, vu0_w_bits(0x3E4CCCCD));
                    drag = vu0_add_xyz(way, vu0_scale_lit(up_axis(), 0.040000003f));
                    drag = vu0_set_w(drag, vu0_w_bits(0x3F19999A));
                    func_L00_0060C1A0(&D_00239860.place, &way, &drag, 0xFF202020, 0x202020, 1, 20, 10, -1);
                    *(vars->hits + i) = D_00239860.place;
                } else {
                    qzero_r(vars->hits + i);
                }
            }
        }
        func_00449A28(D_00222B9C, func_L01_00497FA0, moby);
        func_00449A28(D_00222B9C, func_L01_00498200, moby);
        if ((u8)is_over(moby, vars)) {
            func_00474368(moby, 2, -1);
        } else if (moby->timer == 175) {
            vars->f348 = func_004E2EF0(3, 0, moby);
        }
        break;
    case 2:
        if (vars->f340 != -1) {
            if (is_playing(vars->f340, moby)) {
                func_004E2A48(vars->f340);
            }
            vars->f340 = -1;
        }
        if (vars->f344 != -1) {
            if (is_playing(vars->f344, moby)) {
                func_004E2A48(vars->f344);
            }
            vars->f344 = -1;
        }
        func_004E3078(0x16, 0, moby, 0, 0x268B);
        func_0041B550(moby->position, 1, 25, 20, 20, 20, 45, 6, 3.0f, 8.0f, 100.0f, 32.0f, 1, 1, 1, 1, 1, 1, 0x88800,
                      0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 1,
                      moby->parent, 0, *(vu0_q *)D_L00_00222390);
        func_00474BB0(root_of(moby), D_0021EE38->position, 0x88800, 2, 32.0f, 100.0f, 1.0f, 4, 1);
        func_0046C6B0(moby);
        break;
    }
}
