/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xC];
    s16 kind;
} Moby;

f32 D_0022140C = 0;
s32 D_002213C0 = 0;
s32 D_002213C4 = 0;
extern s16 D_00223620[] __attribute__((section(".sdata")));
extern s16 D_00223630[] __attribute__((section(".sdata")));
extern s16 D_00223640[] __attribute__((section(".sdata")));
extern f32 D_0022365C;
extern vu0_q D_00376240[][10];
extern void func_L41_004D4FA0(vu0_q *, s32, s32, s32, f32, f32, f32, s32, s32, s32);

/* *out = *in. */
static __inline__ void vec_copy(vu0_q *out, vu0_q *in) {
    *out = *in;
}

/* Moves the shield's five arcs of ten points with its position, fades each with the time it has left, and draws
 * those that are still on. */
void func_L41_00415C00(Moby *moby) {
    vu0_q position;
    vu0_q steps[10];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 alpha;
    s32 color;

    position = moby->vars->position;
    for (i = 0; i < 5; i++) {
        if (D_00223620[i] != 0) {
            /* The original declared the steps here as an array of vectors with an empty constructor. */
            for (n = 9; n != -1; n--) {
            }
            for (j = 1; j < 10; j++) {
                vu0_q *from = &D_00376240[i][j - 1];
                vu0_q start = *from;
                steps[j] = vu0_sub_xyz(D_00376240[i][j], start);
            }
            vec_copy(&D_00376240[i][0], &position);
            D_00376240[i][0] = vu0_set_w(D_00376240[i][0], vu0_w_bits(0x3D23D70A));
            for (j = 1; j < 10; j++) {
                D_00376240[i][j] = vu0_add_xyz(D_00376240[i][j - 1], steps[j]);
                D_00376240[i][j] = vu0_set_w(D_00376240[i][j], vu0_w_bits(0x3D23D70A));
            }
            if (D_00223620[i] > 0) {
                D_00223630[i] = D_0022140C * ((f32)D_00223620[i] / (f32)D_00223640[i]);
            } else {
                D_00223630[i] = 0;
            }
        }
    }
    for (k = 0; k < 5; k++) {
        if (D_00223620[k] != 0) {
            alpha = D_00223630[k];
            alpha = (s32)((f32)alpha * D_0022365C) << 24;
            color = D_002213C0;
            if (moby->kind == 0x1192) {
                color = D_002213C4;
            }
            func_L41_004D4FA0(D_00376240[k], 0x17, 0xE, 0xA, 0.0f, 4.0f, 0.0f, alpha | 0x7F7F7F, alpha | color, 1);
        }
    }
}
