/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 4/1048 (4 words differ).
 * Check: python3 tools/check_func.py --version pal func_L41_00416F28 nonmatching/pal/l41_battledome_tower/func_L41_00416F28.c --diff */
#include "common.h"
#include "vu0.h"

/*
 * c60_held(angle, vf15): vu0_c60_apart with vf15 as a float that the call reads and writes back. No instruction names the
 * float; it stands for vf15 between the two asms. SN 2.95.3, this function (1048 bytes), only this macro changed, differing
 * bytes before the order of the stack slots was right:
 *   this macro                                  42
 *   vf15 as a vu0_q in "j", read and written    54
 *   vu0_c60_apart_vf (vf15 only read)           85
 *   vf15 in "h" or "l", read and written      size
 */
#define c60_held(angle, vf15)                                                 \
    __extension__({                                                          \
        vu0_q word_;                                                         \
        vu0_q lanes_;                                                        \
        __asm__("mfc1 %0, %1" : "=r"(word_) : "f"(angle));                   \
        __asm__("qmtc2.ni %1, $vf15" : "=f"(vf15) : "r"(word_) : "vf15");    \
        __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(lanes_), "=f"(vf15) : "1"(vf15) : "vf15", "lo"); \
        lanes_;                                                              \
    })

typedef struct {
    u8 pad0[2];
    u8 f2;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 size;
} Effect;

typedef struct {
    u8 pad0[8];
    s32 alpha;
    u8 padC[0x30 - 0xC];
    vu0_q position;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0xF8];
    u8 *fF8;
} Textures;

/* The trails (points relative to the moby), their axes and the number of points of each. */
extern vu0_q D_00375D00[4][20];
extern vu0_q D_00376200[4];
extern s32 D_00223710[4] __attribute__((section(".sdata")));
extern Textures D_002775D8;

f32 D_00221490 = 1.0f;
s32 D_00221494 = 0x20000000;
s32 D_00221498 = 0x207F7F7F;
s32 D_0022149C = 0x20000000;
f32 D_002214A0 = 0.6f;
f32 D_002214A4 = 1.3f;

extern vu0_q func_004784B8(f32);
extern Effect *func_L01_005CE9C0(vu0_q *, s32, s32, s32);
extern void func_L41_00417340__pal(vu0_q *points, s32 count, s32 a2, s32 a3, s32 color0, s32 color1, s32 color2, s32 color3,
                                   f32 f12, f32 f13, f32 f14, s32 s0, s32 s8, s32 s10);

/* The constructor of an array of points does nothing. */
static __inline__ void points_init(vu0_q *points, s32 count) {
    s32 n;

    for (n = count - 1; n != -1; n--) {
    }
}

/* Writes a colour word through a plain pointer. */
static __inline__ void set_word(s32 *p, s32 word) {
    *p = word;
}

/* The length of a vector. The ones of the sum are made here: the order of the stack slots of the cleared vector, the counter
 * and the ones comes from a hash over file name and line of the asm, and vu0_ones() of vu0.h falls in the wrong place. */
static __inline__ f32 length_of(vu0_q v, vu0_q *saved) {
    vu0_q ones;

    __asm__("vmaxw.xyzw %0, $vf0, $vf0w" : "=j"(ones));
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_square(v), ones), saved));
}

/* Moves the four trails behind a moby, turns their heads about their axes and draws them. */
void func_L41_00416F28(Moby *moby) {
    vu0_q points[20];
    Vars *vars = moby->vars;
    vu0_q position, base;
    s32 i, k, n, last, end;

    points_init(points, 20);
    position = vars->position;
    for (i = 0; i < 4; i++) {
        Effect *effect;
        f32 length;
        vu0_q saved[2];
        vu0_q *at, *tip, kick;

        D_00223710[i]++;
        if (D_00223710[i] >= 20) {
            D_00223710[i] = 20;
        }
        last = D_00223710[i] - 1;
        for (k = last, n = 0; k > 0; k--, n++) {
            at = &D_00375D00[i][k];
            base = position;
            points[n] = vu0_add_apart_xyz(base, at[-1]);
            at[0] = at[-1];
            points[n] = vu0_set_w(points[n], vu0_w_bits(0x3D4CCCCD));
        }
        {
            vu0_q clear, quat, lanes, scaled, way = D_00376200[i], from = D_00375D00[i][0];
            s32 word;
            f32 vf15;

            word = vu0_root2_word();
            clear = vu0_clear();
            lanes = c60_held(-0.05235988f, vf15);
            quat = vu0_sub_y_w(vu0_scale_apart_xyz(way, lanes), clear, lanes);
            scaled = vu0_scale_by_word(quat, word);
            D_00375D00[i][0] = vu0_spin(from, scaled);
        }
        kick = func_004784B8(0.025f);
        D_00375D00[i][0] = vu0_add_xyz(D_00375D00[i][0], kick);
        length = length_of(D_00375D00[i][0], saved);
        if (length > D_00221490 * 1.1f) {
            D_00375D00[i][0] = vu0_scale_xyz(D_00375D00[i][0], vu0_float_x(D_00221490 * 1.1f / length));
        } else if (length < D_00221490 * 0.9f) {
            D_00375D00[i][0] = vu0_scale_xyz(D_00375D00[i][0], vu0_float_x(D_00221490 * 0.9f / length));
        }
        base = position;
        *(points + last) = vu0_add_apart_xyz(base, D_00375D00[i][0]);
        points[last] = vu0_set_w(points[last], vu0_w_bits(0x3D4CCCCD));
        end = D_00223710[i] - 1;
        tip = &points[end];
        effect = func_L01_005CE9C0(tip, 2, 0, 1);
        if (effect) {
            set_word(&effect->color, D_00221494 | vars->alpha);
            effect->size = D_002214A0 * 210000.0f;
            effect->f2 = D_002775D8.fF8[1];
        }
        effect = func_L01_005CE9C0(tip, 2, 0, 1);
        if (effect) {
            set_word(&effect->color, 0x407F7F7F);
            effect->size = D_002214A0 * 0.15f * 210000.0f;
        }
        func_L41_00417340__pal(points, 20, 14, 14, D_00221498, D_00221498 & 0xFFFFFF, D_0022149C | vars->alpha, D_0022149C,
                               0.02f, 0.07f, D_002214A4, 0, D_00223710[i] - 1, D_00223710[i]);
    }
}
