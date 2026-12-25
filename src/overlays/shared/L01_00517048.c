/* cflags: @divpad -mvu0-use-vf0-vf12 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    f32 x, y;
} Pair;

typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Point;

typedef struct {
    s32 color;
    f32 size;
    f32 f08;
    f32 f0C;
    Pair from;
    Pair to;
    s32 f20;
    s32 f24;
    s32 f28;
} Ring;

typedef struct {
    u8 pad00[0x23];
    u8 f23;
} Body;

typedef struct {
    u8 pad0000[0x2662];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    Body *f2EF0;
} Player;

typedef struct {
    u8 pad00[0x2C];
    s32 timer;
    Player *player;
} Vars;

typedef struct {
    u8 pad00[0xC];
    Vars *vars;
    u8 pad10[0x10];
} Links;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0 - 0x20];
    Links links;
    vu0_q axes[3];
} Moby;

extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern vu0_q *D_00222B10;
extern s32 *D_00222B14;
extern void *D_00222B18;
extern s32 D_00222B28;
extern vu0_q D_002301E0[3];
extern vu0_q D_003AC880[];
extern u8 D_003AC8C0[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern s32 func_00453C68(s32, s32, f32);
extern void func_L01_00555628(void *, vu0_q *, Ring *, s32, s32, f32, f32, s32, s32, s32);

/* A sprite kind's texture coordinates in the table. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* The quadword of two pairs of floats. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* One corner of a sheet. */
static __inline__ vu0_q corner(s32 i) {
    return D_003AC880[i];
}

/* A point turned and moved by a matrix. */
static __inline__ void transform(vu0_q *out, vu0_q point, vu0_q first, const vu0_q *m) {
    vu0_q r[1];
    s32 acc;

    r[0] = vu0_turn4_row(point, first, m[1], m[2], m[3], acc);
    *out = r[0];
}

/* One row of a matrix. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* The rotation matrix of three angles. */
static __inline__ void euler_matrix(vu0_q *m, const f32 *angle, f32 *sc) {
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* A vector resized to a length. */
static __inline__ vu0_q resized(vu0_q v, f32 length) {
    vu0_q saved[2];

    return vu0_resize_in(v, length, saved);
}

/* Draws a sheet that faces the camera. */
static __inline__ void draw_sheet(const vu0_q *at) {
    vu0_q *camera = D_002301E0;
    vu0_q m[4];
    vu0_q *rows = m;
    vu0_q scale = vu0_const_x(0x3F800000);
    vu0_q x, y, z, back;
    s32 i;

    x = camera[0];
    y = vu0_scale_xyz(camera[1], scale);
    z = vu0_scale_xyz(camera[2], scale);
    back = resized(x, -0.1f);
    back = vu0_add_xyz(back, *at);
    rows[0] = x;
    rows[1] = y;
    rows[2] = z;
    rows[3] = vu0_set_w(back, vu0_w_const(0x3F80));
    for (i = 0; i < 4; i++) {
        const vu0_q *p = m;

        transform(&D_00222B10[i], corner(i), p[0], p);
    }
}

/* Draws the light at the top while the beam grows or shrinks. */
static __inline__ void draw_light(Vars *vars, const vu0_q *base) {
    s32 color;

    func_00453718(D_00222B18, entry(D_003AC8C0, 3), 0x20);
    func_0044D538(&D_00222B10, 0x31);
    func_0044D2B8(&D_00222B10, 1, 1, 1);
    color = func_00453C68(0xFF208020, 0x208020, vars->timer / 15.0f);
    D_00222B14[0] = color;
    D_00222B14[1] = color;
    D_00222B14[2] = color;
    D_00222B14[3] = color;
    {
        vu0_q at = vu0_add_xyz(*base, join(vu0_xy_const(0, 0), vu0_z_const(0xC0E00000)));

        draw_sheet(&at);
    }
    func_0044DAB0(&D_00222B10, 1);
}

/* The object's own variables. */
static __inline__ Vars *vars_of(const Links *links) {
    return links->vars;
}

/* Draws the beam of light over the object: it appears, stays and is drawn in again as the timer runs down. */
void func_L01_00517048(Moby *moby) {
    if (D_0021DE10 == 1 || D_0021DE10 == 0x15) {
        Vars *vars;
        Pair from, to;
        vu0_q m[4];
        Point angle;
        vu0_q turn[4];
        f32 sc[2];
        Ring rings[2];
        vu0_q none;
        vu0_q x, y, z, w, offset;
        s32 acc;
        u32 basis;

        /* The rows' address as a number: the second turn below reads them from memory again. */
        basis = (u32)moby->axes;
        m[0] = moby->axes[0];
        from.x = 0.0f;
        none = vu0_z_const(0);
        to.x = 5.0f;
        to.y = 5.0f;
        from.y = 0.0f;
        m[1] = *(vu0_q *)(basis + 0x10);
        m[2] = *(vu0_q *)(basis + 0x20);
        offset = join(vu0_xy_const(0, 0xBE99999A), none);
        *(vu0_q *)&angle = join(vu0_xy_const(0, 0x3FC90FDB), none);
        m[3] = vu0_unit_r();
        euler_matrix(turn, angle.v, sc);
        vu0_store_unit(&turn[3]);
        x = m[0];
        y = m[1];
        z = m[2];
        w = m[3];
        m[0] = vu0_turn4_row(turn[0], x, y, z, w, acc);
        m[1] = vu0_turn4_row(turn[1], x, y, z, w, acc);
        m[2] = vu0_turn4_row(turn[2], x, y, z, w, acc);
        m[3] = vu0_turn4_row(turn[3], x, y, z, w, acc);
        vars = vars_of(&moby->links);
        m[3] = offset;
        m[3] = vu0_turn4_row(offset, x, *(vu0_q *)(basis + 0x10), *(vu0_q *)(basis + 0x20), vu0_unit_r(), acc);
        m[3] = vu0_add_xyz(m[3], moby->position);
        rings[0].size = 6.4f;
        rings[0].f08 = rings[0].f0C = 0.1f;
        rings[0].color = 0xFF208020;
        rings[0].f20 = 0;
        rings[0].f24 = rings[0].f28 = 0;
        rings[0].from = from;
        rings[0].to = to;
        rings[1].f08 = rings[1].f0C = 4.1f;
        rings[1].color = 0x208020;
        rings[1].size = 15.0f;
        rings[1].f20 = 0;
        rings[1].f24 = rings[1].f28 = 0;
        rings[1].from = from;
        rings[1].to = to;
        if (vars->timer >= 0x91) {
            return;
        }
        if (vars->timer >= 0x8C) {
            return;
        }
        if (vars->timer >= 0x65 || vars->timer == -0x50) {
            rings[0].color = func_00453C68(0xFF208020, 0x208020, (abs_asm(vars->timer) - 100.0f) / 40.0f);
        } else if (vars->timer >= 0x3D) {
            rings[0].color = 0xFF208020;
            rings[1].color = func_00453C68(0xFF208020, 0x208020, (vars->timer - 60.0f) / 40.0f);
        } else if (vars->timer >= 0x10) {
            vars->player->f2EF0->f23 = 0;
            vars->player->f2662 = 1;
            rings[0].color = 0xFF208020;
            rings[1].color = 0xFF208020;
            rings[1].f08 = rings[1].f0C = rings[1].f0C - (1.0f - (vars->timer - 15.0f) / 45.0f) * 4.0f;
        } else if (vars->timer >= 2) {
            vars->player->f2662 = 1;
            rings[0].color = 0xFF208020;
            rings[1].color = 0xFF208020;
            rings[1].f0C = 0.1f;
            rings[1].f08 = 0.1f;
            rings[1].size = 15.0f - (1.0f - vars->timer / 15.0f) * 8.6f;
            draw_light(vars, &m[3]);
        } else if (vars->timer == 1 && vars->player != 0) {
            vars->player->f2662 = 1;
            rings[0].color = 0xFF208020;
            rings[1].color = 0xFF208020;
            rings[1].f0C = 0.1f;
            rings[1].f08 = 0.1f;
            rings[1].size = 15.0f - (1.0f - vars->timer / 15.0f) * 8.6f;
            draw_light(vars, &m[3]);
        }
        func_L01_00555628(&D_00222B28, m, rings, 2, 0x20, (D_0021DDB8 % 60) / 60.0f, 0.0f, 1, 0x10, 1);
    }
}
