/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

extern vu0_q D_00229BC0;
extern s32 *D_00221E20;
extern s32 *D_00221D2C;
extern s32 D_0021DA30;
extern s32 D_0021DA34;
extern void func_004E78D0(u32, s32, u32);
extern void func_004FE4A0(void);
extern void func_00126E20(s32);
extern void func_004E3038(void);
extern void func_004E2D20(void);
extern void func_004FE4D8(void);
extern u8 D_00324480[];
extern void func_00453868(void *, s32, s32);

/* The unit matrix, each row the next one turned by a lane. */
static __inline__ void unit_matrix(vu0_q *m) {
    vu0_q w = vu0_unit_r();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    m[3] = w;
    m[2] = z;
    m[1] = y;
    m[0] = x;
}

/* The product of two matrices, out = b * a. */
static __inline__ void multiply(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    vu0_q x = a[0], y = a[1], z = a[2], w = a[3];
    vu0_q r0, r1, r2, r3;
    s32 acc;

    r0 = vu0_turn4_row(b[0], x, y, z, w, acc);
    r1 = vu0_turn4_row(b[1], x, y, z, w, acc);
    r2 = vu0_turn4_row(b[2], x, y, z, w, acc);
    r3 = vu0_turn4_row(b[3], x, y, z, w, acc);
    out[0] = r0;
    out[1] = r1;
    out[2] = r2;
    out[3] = r3;
}

/* Remembers the packet's start and leaves room for four words. */
static __inline__ void mark(void) {
    s32 *q = D_00221E20;

    D_00221D2C = q;
    q += 4;
    D_00221E20 = q;
}

/* Sends the view matrix to the vector unit and draws the world with it. */
void func_004E2ED0(void) {
    vu0_q m[4];

    unit_matrix(m);
    m[3] = vu0_set_w(vu0_scale_xyz(D_00229BC0, vu0_const_x(0xC4800000)), vu0_w_bits(0x3F800000));
    multiply(m, &D_00229BC0 - 16, m);

    D_0021DA30 = D_0021DA34;
    mark();
    func_004E78D0(5, (s32)m, 4);
    func_004E78D0(0x14D, (s32)m, 4);
    func_004FE4A0();
    func_00126E20(0);
    func_004E3038();
    func_004E2D20();
    func_004FE4D8();
    func_00453868(D_00324480, 0x3000, 0x40);
}
