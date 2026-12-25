/* Not matching yet: SIZE ours 636 / disc 644 (tools/try_func.py func_L01_00422CA0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    vu0_q vertices[4];
    u32 colors[4];
    f32 uv[4][2];
    u64 zero;
    u64 texture;
    u64 alpha;
    u64 test;
} Packet;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x10];
    s32 f30;
    f32 f34;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    u8 pad0[0x2EF0];
    u8 *moby;
} Hero;

extern Hero *D_0021E808;
s32 D_00221160 = 0;
s32 D_00221164 = 0;
s32 D_00221168 = 0;
s32 D_0022116C = 0;
s32 D_00221170 = 0;
s32 D_00221174 = 0;
s32 D_00221178 = 0;
f32 D_002210E0 = 0.0f;
vu0_q *D_0022115C = 0;
extern s16 D_003A59E0[][8];
extern f32 D_003A5DE0[][2];
extern u8 D_00222B10[4];
extern u64 func_00448F98(s32, s32);
extern vu0_q func_0047ACC0(vu0_q, s32);
extern void func_0044DB58(void *, Packet *, s32, s32);

static __inline__ vu0_q *camera_rows(Hero *hero) {
    return (vu0_q *)(hero->moby + 0xC0);
}

/* Draws the wide ring of the blast: 64 textured quads scaled, turned by the hero's matrix and
   lifted along the up vector, twice the radius at +0x34 of the vars. */
void func_L01_00422CA0(Moby *moby) {
    Packet packet;
    vu0_q matrix[3];
    vu0_q lift;
    Vars *vars;
    f32 *u = &packet.uv[0][0];
    f32 *v = &packet.uv[0][1];
    s32 i, j, uv_index;
    s32 n;

    for (n = 3; n != -1; n--) {
    }
    vars = moby->vars;
    packet.texture = func_00448F98(D_00221174, 1);
    packet.test = (u64)D_00221160 | ((u64)D_00221164 << 2) | ((u64)D_00221168 << 4) | ((u64)D_0022116C << 6) |
                  ((u64)D_00221170 << 32);
    packet.alpha = 0xFF9000000260UL;
    qzero_r(&matrix[0]);
    qzero_r(&matrix[1]);
    qzero_r(&matrix[2]);
    packet.zero = 0;
    ((f32 *)&matrix[0])[0] = vars->f34 * 2.0f;
    ((f32 *)&matrix[1])[1] = vars->f34 * 2.0f;
    ((f32 *)&matrix[2])[2] = vars->f34 * 0.25f;
    packet.colors[3] = D_00221178 + (vars->f30 << 24);
    packet.colors[0] = packet.colors[1] = packet.colors[2] = packet.colors[3];
    lift = vu0_scale_xyz(func_0047ACC0(vars->f10, 1), vu0_const_x(0x3E800000));
    for (i = 0; i < 64; i++) {
        f32 *vp = v, *up = u;
        s16 *entry = D_003A59E0[i];
        vu0_q *vertex = packet.vertices;

        j = 3;
        do {
            uv_index = entry[1];
            *vertex = vu0_scale_xyz(D_0022115C[entry[0]], vu0_load_x(D_002210E0));
            j--;
            entry += 2;
            *up = D_003A5DE0[uv_index][0];
            *vp = D_003A5DE0[uv_index][1];
            up += 2;
            *vertex = vu0_turn(*vertex, matrix);
            vp += 2;
            *vertex = vu0_turn(*vertex, camera_rows(D_0021E808));
            *vertex = vu0_add_xyz(*vertex, vars->f10);
            *vertex = vu0_add_xyz(*vertex, lift);
            vertex++;
        } while (j >= 0);
        func_0044DB58(D_00222B10, &packet, 0, 0);
    }
}
