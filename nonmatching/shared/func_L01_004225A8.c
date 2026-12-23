/* Not matching yet: SIZE ours 1764 / disc 1776 (tools/try_func.py func_L01_004225A8 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf2 @divpad */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    u8 pad0[0x28];
    f32 size;
    s32 alpha;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
} Hero;

f32 D_002210E8 = 0;
s32 D_0022113C = 0;
f32 D_00221144 = 0;
f32 D_00221148 = 0;
f32 D_0022114C = 0;
f32 D_00221150 = 0;
f32 D_00221154 = 0;
f32 D_00221158 = 0;
extern Hero *D_0021E808;
extern f32 D_00223B48;
extern f32 D_00223B50;
extern f32 D_00223B54;
extern f32 D_00223B58;
extern f32 D_00223B5C;
extern f32 D_00223B60;
extern f32 D_00223B64;

extern void func_00452E98(vu0_q *, s32, u32, s32, f32, f32, f32);
extern f32 func_004539F0(f32, f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_004725D8(f32, f32);
extern void func_L01_004218E8(vu0_q *, vu0_q *, f32, f32, f32, f32, s32, s32, f32, f32);

/* The sine and the cosine of an angle, from the resident VU0 microprogram at 0xC60. */
static __inline__ void sin_cos(f32 angle, f32 *s, f32 *c) {
    f32 out[4];
    s32 high;
    f32 x, y;
    vu0_q pair;

    __asm__("mfc1 %0, %1" : "=r"(pair) : "f"(angle));
    __asm__("qmtc2.ni %1, $vf15" : "=m"(out[2]) : "r"(pair));
    __asm__("vcallms 0xC60\n\tqmfc2.i %0, $vf15" : "=r"(pair) : "0"(pair), "m"(out[2]) : "vf15");
    x = vec_x(pair);
    __asm__("prot3w %0, %1" : "=r"(high) : "r"(pair));
    __asm__("mtc1 %1, %0" : "=f"(y) : "r"(high));
    out[0] = x;
    out[1] = y;
    *s = x;
    *c = y;
}

/* The rotation matrix of three angles. */
static __inline__ void matrix_from_angles(vu0_q *out, Vec4 *angles) {
    f32 sx, cx, sy, cy, sz, cz;

    sin_cos(angles->x, &sx, &cx);
    sin_cos(angles->y, &sy, &cy);
    sin_cos(angles->z, &sz, &cz);
    out[0] = vu0_pack(vu0_pair(vu0_bits(cy * cz), vu0_bits(cy * sz)), vu0_pair(vu0_bits(-sy), 0));
    out[1] = vu0_pack(vu0_pair(vu0_bits(sx * sy * cz - cx * sz), vu0_bits(cx * cz + sx * sy * sz)), vu0_pair(vu0_bits(sx * cy), 0));
    out[2] = vu0_pack(vu0_pair(vu0_bits(cx * sy * cz + sx * sz), vu0_bits(-cz * sx + cx * sy * sz)), vu0_pair(vu0_bits(cx * cy), 0));
    __asm__("sqc2 $vf0, %0" : "=m"(out[3]));
}

/* The length of v's x and y. */
static __inline__ f32 vu0_length_xy(vu0_q v) {
    vu0_q sum, root;
    vu0_q saved[2];

    sum = vu0_square(v);
    __asm__("vaddy.x %0, %0, %0y" : "+j"(sum));
    __asm__("vsqrt Q, %0x" : : "j"(sum));
    saved[0] = sum;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "=j"(root));
    saved[1] = root;
    return vu0_read_x(root);
}

/* Draws the ball of an eruptor shot: it turns six angles by random steps, draws six sprites at the ball's position,
 * and draws six rings that face the hero. */
void func_L01_004225A8(Moby *moby) {
    vu0_q matrix[4];
    Vec4 angles;
    Vars *vars = moby->vars;
    vu0_q *position = &moby->position;
    vu0_q difference;
    s32 color;

    D_00221144 = func_00453B10(D_00221144, func_004725D8(-1.0f, -2.0f) * 0.017453292f);
    D_00221150 = func_00453B10(D_00221150, func_004725D8(-2.0f, -4.0f) * 0.017453292f);
    D_00221148 = func_00453B10(D_00221148, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_00221154 = func_00453B10(D_00221154, func_004725D8(-3.0f, -5.0f) * 0.017453292f);
    D_0022114C = func_00453B10(D_0022114C, func_004725D8(-1.0f, -3.0f) * 0.017453292f);
    D_00221158 = func_00453B10(D_00221158, func_004725D8(-1.0f, -4.0f) * 0.017453292f);
    func_00452E98(position, 76, (vars->alpha << 26) | 0x200505, 0, D_002210E8 * 1.2f, 0.01f, D_00221154);
    func_00452E98(position, 76, (vars->alpha << 26) | 0xFF0032, 0, vars->size * 0.5f, 0.01f, -D_00221150);
    func_00452E98(position, 76, (vars->alpha << 26) | 0x300505, 0, vars->size * 0.2f, 0.01f, D_00221150);
    func_00452E98(position, 75, 0x2F204080, 0, vars->size * 0.6f, 0.01f, D_00221154);
    func_00452E98(position, 57, ((vars->alpha * 7) << 24) | 0x2040FF, 1, vars->size * 3.0f, 0.01f, D_00221144);
    func_00452E98(position, 57, ((vars->alpha * 7) << 24) | 0x2040FF, 1, vars->size * 3.0f, 0.01f, D_00221148);

    difference = vu0_sub_xyz(moby->position, D_0021E808->moby->position);
    angles.x = 0.0f;
    angles.y = func_004539F0(vu0_length_xy(difference), vec_z(difference)) + -0.34906584f;
    angles.z = func_004539F0(vec_x(difference), vec_y(difference));
    angles.w = 1.0f;
    matrix_from_angles(matrix, &angles);

    color = ((vars->alpha * 6) << 24) | 0x204080;
    D_00223B50 = func_00453B10(D_00223B50, 0.29670596f);
    func_L01_004218E8(&moby->position, matrix, D_00223B50, D_002210E8 * 1.5f * 0.4f, 25.0f, 35.0f, D_0022113C, color, D_00223B48, 180.0f);
    D_00223B54 = func_00453B10(D_00223B54, 0.38397244f);
    func_L01_004218E8(&moby->position, matrix, D_00223B54, D_002210E8 * 1.7f * 0.4f, 10.0f, 20.0f, D_0022113C, color, D_00223B48, 180.0f);
    D_00223B58 = func_00453B10(D_00223B58, 0.47123888f);
    func_L01_004218E8(&moby->position, matrix, D_00223B58, D_002210E8 * 2.0f * 0.4f, -2.0f, 7.0f, D_0022113C, color, D_00223B48, 180.0f);
    D_00223B5C = func_00453B10(D_00223B5C, 0.5061455f);
    func_L01_004218E8(&moby->position, matrix, D_00223B5C, D_002210E8 * 1.8f * 0.4f, -5.0f, -10.0f, D_0022113C, color, D_00223B48, 180.0f);
    D_00223B60 = func_00453B10(D_00223B60, 0.4537856f);
    func_L01_004218E8(&moby->position, matrix, D_00223B60, D_002210E8 * 1.7f * 0.4f, -12.0f, -18.0f, D_0022113C, color, D_00223B48, 180.0f);
    D_00223B64 = func_00453B10(D_00223B64, 0.38397244f);
    func_L01_004218E8(&moby->position, matrix, D_00223B64, D_002210E8 * 1.5f * 0.4f, 5.0f, 15.0f, D_0022113C, color, D_00223B48, 180.0f);
}
