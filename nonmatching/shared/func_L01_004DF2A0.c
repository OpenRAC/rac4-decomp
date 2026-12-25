/* Not matching yet: BYTES 147/2852 (60 words differ) (tools/try_func.py func_L01_004DF2A0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q v[4];
    u32 color[4];
    struct { f32 x, y; } uv[4];
    s64 f70;
    s64 f78[3];
} Quad;

typedef struct {
    vu0_q way;
    u8 p10[0x1C - 0x10];
    f32 roll;
    u8 p20[0x28 - 0x20];
    f32 scroll;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 p20[0xAC - 0x20];
    Vars *vars;
} Obj;

f32 D_00222318 = 0.0f;
f32 D_0022231C = 0.0f;
f32 D_00222320 = 0.0f;
f32 D_00222324 = 0.0f;
s32 D_00222328 = 0;
f32 D_0022232C = 0.0f;
u32 D_00222330 = 0;
s32 D_00222334 = 0;
s32 D_00222338 = 0;
s32 D_0022233C = 0;
f32 D_00222340 = 0.0f;
f32 D_00222344 = 0.0f;
s32 D_00222348 = 0;
s32 D_0022234C[1] = { 0 };
s32 D_00222358 = 0;
s32 D_0022235C = 0;
s32 D_00222360 = 0;
s32 D_00222364 = 0;
s32 D_00222368 = 0;
s32 D_0022236C = 0;
s32 D_00222370 = 0;
s32 D_00222374 = 0;
s32 D_00222378 = 0;
s32 D_0022237C = 0;
s32 D_00222380 = 0;
s32 D_00222388 = 0;
s32 D_0022238C = 0;
s32 D_00222390 = 0;
f32 D_00222398 = 0.0f;
f32 D_0022239C = 0.0f;
extern f32 D_002223A4[];
extern s32 D_00222B10[2];
extern vu0_q D_002301C0;
extern void func_0044DB58(void *, Quad *, vu0_q *, s32);
extern void func_L01_004DF178(Quad *);
extern void func_L01_0055B1C0(Quad *, s32, s32, s32);
extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern f32 func_00453B10(f32, f32);
extern f32 func_00472690(void);
extern void func_00452E98(vu0_q *, s32, u32, s32, f32, f32, f32);

/* Draws a streak shot: a trail of two scrolling strips behind it, four strips along its way that share a rolling texture,
 * and two glows. Only the object is used. */
void func_L01_004DF2A0(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, Obj *shot) {
    Quad quad;
    Vars *vars = shot->vars;
    vu0_q u, view, trail, tail, side, back, edge, v, last;
    f32 roll, c, s;
    s32 i, k, n;

    for (n = 3; n != -1; n--) {
    }
    func_L01_004DF178(&quad);
    func_L01_0055B1C0(&quad, D_00222348, 1, 0x80);
    quad.color[0] = quad.color[1] = (D_00222364 << 24) | (D_00222360 << 16) | (D_0022235C << 8) | D_00222358;
    quad.color[2] = quad.color[3] = (D_00222374 << 24) | (D_00222370 << 16) | (D_0022236C << 8) | D_00222368;
    quad.uv[0].x = 0.0f;
    quad.uv[0].y = 0.0f;
    quad.uv[1].x = 0.0f;
    quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f;
    quad.uv[2].y = 0.0f;
    quad.uv[3].x = 1.0f;
    quad.uv[3].y = 1.0f;
    for (i = 0; i < 4; i++) {
        quad.uv[i].x = quad.uv[i].x - vars->scroll;
        if (quad.uv[i].x <= 7.0f) {
            quad.uv[i].x = quad.uv[i].x + 7.0f;
        }
    }
    vars->scroll = vars->scroll + 0.1f;
    if (4.0f <= vars->scroll) {
        vars->scroll = vars->scroll - 4.0f;
    }
    view = vu0_sub_xyz(shot->pos, D_002301C0);
    v = vu0_resize_copy(vars->way, -D_00222344);
    trail = v;
    tail = vu0_add_xyz(shot->pos, trail);
    v = vu0_cross_xyz(view, trail, view);
    v = vu0_resize_at(&v, D_00222324);
    side = v;
    u = vu0_resize_copy(vars->way, D_002223A4[0]);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, side);
    quad.v[1] = vu0_sub_xyz(v, side);
    quad.v[2] = vu0_add_xyz(tail, side);
    quad.v[3] = vu0_sub_xyz(tail, side);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    quad.color[0] = quad.color[2];
    quad.color[1] = quad.color[3];
    quad.color[2] = quad.color[3] = 0x801010;
    quad.v[0] = quad.v[2];
    quad.v[1] = quad.v[3];
    quad.v[2] = vu0_add_xyz(quad.v[2], trail);
    quad.v[3] = vu0_add_xyz(quad.v[3], trail);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    v = vu0_resize_at(&vars->way, -4.0f);
    back = v;
    quad.uv[0].x = 0.0f;
    quad.uv[0].y = 0.0f;
    quad.uv[1].x = 0.0f;
    quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f;
    quad.uv[2].y = 0.0f;
    quad.uv[3].x = 1.0f;
    quad.uv[3].y = 1.0f;
    roll = vars->roll;
    c = func_00453928(roll);
    s = func_00453940(roll);
    for (k = 0; k < 4; k++) {
        f32 at[2];
        at[0] = quad.uv[k].x - 0.5f;
        at[1] = quad.uv[k].y - 0.5f;
        quad.uv[k].x = at[0] * c - at[1] * s;
        quad.uv[k].y = at[0] * s + at[1] * c;
        quad.uv[k].x += 0.5f;
        quad.uv[k].y += 0.5f;
    }
    vars->roll = func_00453B10(vars->roll, D_00222340 * 0.017453292f);
    func_L01_0055B1C0(&quad, D_0022234C[0], 1, 0x80);
    quad.f70 = 5;
    quad.color[0] = quad.color[1] = (D_00222334 << 24) | (D_00222380 << 16) | (D_0022237C << 8) | D_00222378;
    quad.color[2] = quad.color[3] = (D_00222390 << 16) | (D_0022238C << 8) | D_00222388;
    v = vu0_resize_at(&side, D_00222318);
    edge = v;
    u = vu0_resize_copy(vars->way, D_002223A4[0]);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = vu0_add_xyz(v, back);
    u = vu0_add_xyz(u, back);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222334 << 24) | (D_00222380 << 16) | (D_0022237C << 8) | D_00222378;
    quad.color[2] = quad.color[3] = (D_00222390 << 16) | (D_0022238C << 8) | D_00222388;
    v = vu0_resize_at(&edge, D_0022231C);
    edge = v;
    u = vu0_resize_copy(vars->way, D_00222398);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = vu0_add_xyz(v, back);
    u = vu0_add_xyz(u, back);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_0022233C << 24) | (D_00222380 << 16) | (D_0022237C << 8) | D_00222378;
    quad.color[2] = quad.color[3] = (D_00222390 << 16) | (D_0022238C << 8) | D_00222388;
    v = vu0_resize_at(&edge, D_00222320);
    edge = v;
    u = vu0_resize_copy(vars->way, D_00222398);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    u = vu0_add_xyz(v, back);
    u = vu0_add_xyz(u, back);
    quad.v[2] = vu0_add_xyz(u, edge);
    quad.v[3] = vu0_sub_xyz(u, edge);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    quad.color[0] = quad.color[1] = (D_00222338 << 24) | 0xFFFFFF;
    quad.color[2] = quad.color[3] = (D_00222390 << 16) | (D_0022238C << 8) | D_00222388;
    v = vu0_resize_at(&edge, D_00222318);
    edge = v;
    u = vu0_resize_copy(vars->way, D_0022239C);
    v = vu0_add_xyz(shot->pos, u);
    quad.v[0] = vu0_add_xyz(v, edge);
    quad.v[1] = vu0_sub_xyz(v, edge);
    last = vu0_resize_copy(vars->way, -0.6f);
    tail = vu0_add_xyz(v, last);
    tail = vu0_add_xyz(tail, last);
    quad.v[2] = vu0_add_xyz(tail, edge);
    quad.v[3] = vu0_sub_xyz(tail, edge);
    func_0044DB58(D_00222B10, &quad, 0, 0);
    func_00452E98(&shot->pos, D_00222328, D_00222330, 1, D_0022232C, 0.08f, func_00472690());
    func_00452E98(&shot->pos, D_00222328, 0x80808080, 1, D_0022232C * 0.4f, 0.08f, func_00472690());
}
