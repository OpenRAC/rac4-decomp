/* Not matching yet: BYTES 199/636 (82 words differ) (tools/try_func.py func_L01_00422F28 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    s32 colors[4];
    f32 uv[4][2];
    s64 zero;
    u64 tex;
    u64 alpha;
    u64 test;
} Packet;

typedef struct {
    u8 pad[0x2EF0];
    u8 *moby;
} Hero;

s32 D_00221174 = 0, D_00221160 = 0, D_00221164 = 0, D_00221168 = 0, D_0022116C = 0, D_00221170 = 0, D_00221178 = 0;
vu0_q *D_0022115C = 0;
s32 D_002210E0 = 0;
extern Hero *D_0021E808;
extern s16 D_003A59E0[][8];
extern f32 D_003A5DE0[][2];
extern u8 D_00222B10[];
extern u64 func_00448F98(s32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void func_0044DB58(void *, void *, s32, s32);

static __inline__ vu0_q rotate(vu0_q v, const vu0_q *m) {
    vu0_q result;
    __asm__("vmulax.xyzw ACC, %1, %0x" : "+j"(v) : "j"(m[0]));
    __asm__("vmadday.xyzw ACC, %1, %0y" : "+j"(v) : "j"(m[1]));
    __asm__("vmaddaz.xyzw ACC, %1, %0z" : "+j"(v) : "j"(m[2]));
    __asm__("vmaddw.xyzw %0, $vf0, %1w" : "=&j"(result) : "j"(v));
    return result;
}

/* Draws the narrow ring of quads around the moby's parameters. */
void func_L01_00422F28(u8 *moby) {
    Packet packet;
    vu0_q matrix[3];
    vu0_q lift;
    f32 *u, *v;
    u8 *vars;
    u64 tex;
    s32 i, j, uv_index, k;
    u = &packet.uv[0][0];
    v = &packet.uv[0][1];
    k = 3;
    while (--k != -1) { }
    vars = *(u8 **)(moby + 0xAC);
    packet.tex = func_00448F98(D_00221174, 1);
    packet.test = (u64)D_00221160 | ((u64)D_00221164 << 2) | ((u64)D_00221168 << 4) | ((u64)D_0022116C << 6) | ((u64)D_00221170 << 32);
    packet.alpha = 0xFF9000000260UL;
    qzero(&matrix[0]);
    qzero(&matrix[1]);
    qzero(&matrix[2]);
    packet.zero = 0;
    ((f32 *)&matrix[0])[0] = *(f32 *)(vars + 0x34);
    ((f32 *)&matrix[1])[1] = *(f32 *)(vars + 0x34);
    ((f32 *)&matrix[2])[2] = *(f32 *)(vars + 0x34) * 0.125f;
    packet.colors[3] = D_00221178 + (*(s32 *)(vars + 0x30) << 24);
    packet.colors[2] = packet.colors[3];
    packet.colors[1] = packet.colors[3];
    packet.colors[0] = packet.colors[3];
    lift = func_0047ACC0(*(vu0_q *)(vars + 0x10), 1);
    lift = vu0_scale_xyz(lift, vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        f32 *vp = v, *up = u;
        s16 *entry = D_003A59E0[i];
        vu0_q *vertex = packet.v;
        j = 3;
        do {
            uv_index = entry[1];
            *vertex = vu0_scale_xyz(D_0022115C[entry[0]], vu0_scalar(D_002210E0));
            j--;
            entry += 2;
            *up = D_003A5DE0[uv_index][0];
            *vp = D_003A5DE0[uv_index][1];
            up += 2;
            *vertex = rotate(*vertex, matrix);
            vp += 2;
            *vertex = rotate(*vertex, (vu0_q *)(D_0021E808->moby + 0xC0));
            *vertex = vu0_add_xyz(*vertex, *(vu0_q *)(vars + 0x10));
            *vertex = vu0_add_xyz(*vertex, lift);
            vertex++;
        } while (j >= 0);
        func_0044DB58(D_00222B10, &packet, 0, 0);
    }
}
