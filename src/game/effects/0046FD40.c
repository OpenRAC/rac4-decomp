/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

/* One drop: its place in the pattern and the next drop of the list. */
typedef struct Drop {
    vu0_q position;
    struct Drop *next;
    u16 f14;
    u16 f16;
    u8 pad18[8];
} Drop;

/* A matrix of four rows. */
typedef struct {
    vu0_q rows[4];
} Matrix;

/*
 * The falling drops: the view they were set up with, the pool of drops with
 * the head of its list, and the settings of the effect.
 */
typedef struct {
    u8 pad0[0x40];
    Matrix f40;
    u8 pad80[0x40];
    Matrix fC0;
    u8 pad100[0x10];
    vu0_q f110;
    vu0_q f120;
    u8 pad130[0x20];
    vu0_q f150;
    vu0_q f160;
    u8 pad170[4];
    f32 f174;
    u8 pad178[4];
    s32 f17C;
    Drop drops[490];
    s32 f3EC0;
    Drop *f3EC4;
    f32 f3EC8;
    f32 f3ECC;
    f32 f3ED0;
    f32 f3ED4;
    f32 f3ED8;
    u8 pad3EDC[4];
    s16 f3EE0;
    s16 f3EE2;
    u8 pad3EE4[0xC];
    vu0_q f3EF0;
    vu0_q f3F00;
    f32 f3F10;
    f32 f3F14;
    f32 f3F18;
    f32 f3F1C;
    f32 f3F20;
    f32 f3F24;
    u8 pad3F28[8];
} RainState;

/* The view: the two matrices and the vector that the effect copies. */
typedef struct {
    Matrix f0;
    u8 pad40[0x80];
    Matrix fC0;
    u8 pad100[0x40];
    vu0_q f140;
} View;

/* The settings; the effect takes one vector from them. */
typedef struct {
    u8 pad0[0xA0];
    f32 fA0;
    u8 padA4[0xC];
    f32 fB0;
    f32 fB4;
} Settings;

extern RainState D_0026B0C0;
extern u8 D_0026EFF0[];
extern View view_matrices;
extern Settings view_render_params;
extern s32 game_frame_count;
extern s32 func_001633D0(void);
extern void fill_words(void *, s32, s32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The x lane of a second vector added to all four lanes. */
static __inline__ vu0_q add_to_all(vu0_q v, vu0_q x) {
    vu0_q sum;
    __asm__("vaddx.xyzw %0, %1, %2x" : "=j"(sum) : "j"(v), "j"(x));
    return sum;
}

/* Copies a matrix. */
static __inline__ void copy_matrix(Matrix *to, const Matrix *from) {
    *to = *from;
}

/* Four random numbers from 1 to 2. */
static __inline__ vu0_q random_vector(void) {
    vu0_q least, range;
    f32 x, y, z, w;

    range = vu0_const_x(0x30000000);
    least = vu0_const_x(0x3F800000);
    x = func_001633D0();
    y = func_001633D0();
    z = func_001633D0();
    w = func_001633D0();
    return add_to_all(vu0_scale(join(vu0_quad_floats(x, y), vu0_quad_floats(z, w)), range), least);
}

/* Sets up the falling drops: links all of them in one list at random places and fills in the default settings. */
void func_0046FD40(void) {
    Settings *set;
    Drop *drop = D_0026B0C0.drops;
    vu0_q unit, eye;
    s32 i;
    f32 one;

    for (i = 0; i < 490; i++, drop++) {
        drop->position = random_vector();
        drop->f16 = 0xFFFF;
        drop->f14 = 0xFFFF;
        drop->next = &drop[1];
    }
    drop--;
    drop->next = 0;
    D_0026B0C0.f3EE0 = 0x103F;
    D_0026B0C0.f3EC0 = 0;
    D_0026B0C0.f3EC4 = D_0026B0C0.drops;
    set = &view_render_params;
    D_0026B0C0.f150 = join(vu0_load_pair(set->fB0, set->fB4), vu0_load_pair(set->fA0, 0));
    D_0026B0C0.f3EC8 = 3500.0f;
    D_0026B0C0.f3ED0 = 1.0f / 3500.0f;
    D_0026B0C0.f3ECC = 28000.0f;
    D_0026B0C0.f3ED4 = 1.0f / 28000.0f;
    D_0026B0C0.f3EE2 = 0x2FC0;
    unit = vu0_pack(vu0_pair_const(0, 0), vu0_pair_const(0, 0x3F800000));
    D_0026B0C0.f120 = unit;
    one = 1.0f;
    D_0026B0C0.f160 = random_vector();
    D_0026B0C0.f174 = 0.0f;
    copy_matrix(&D_0026B0C0.fC0, &view_matrices.fC0);
    copy_matrix(&D_0026B0C0.f40, &view_matrices.f0);
    eye = view_matrices.f140;
    eye = vu0_scale_xyz(eye, vu0_const_x(0x44800000));
    D_0026B0C0.f110 = eye;
    D_0026B0C0.f17C = game_frame_count;
    D_0026B0C0.f3EF0 = unit;
    D_0026B0C0.f3ED8 = one;
    if (D_0026B0C0.f3F18 == D_0026B0C0.f174) {
        D_0026B0C0.f3F00 = vu0_pack(vu0_pair_const(0x43480000, 0x43480000), vu0_pair_const(0x43480000, 0x42480000));
        D_0026B0C0.f3F10 = one;
        D_0026B0C0.f3F14 = 400.0f;
        D_0026B0C0.f3F1C = 1500.0f;
        D_0026B0C0.f3F20 = 1000.0f;
        D_0026B0C0.f3F24 = 0.5f;
    }
    fill_words(D_0026EFF0, 0, 0x40);
}
