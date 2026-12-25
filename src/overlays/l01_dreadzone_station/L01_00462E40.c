/* cflags: -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    s32 pad0[2];
    f32 fill;
    s32 padC;
    f32 top;
    f32 height;
    s32 texture;
    s32 color;
    s32 shine;
    s32 pad24[3];
    vu0_q offset;
} Vars;

typedef struct {
    u8 pad0[0x24];
    f32 size;
} Class;

typedef struct {
    u8 pad00[0x24];
    Class *kind;
    u8 pad28[0x70 - 0x28];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

extern struct { vu0_q *list; } D_00222B10;
extern struct { s32 *list; } D_00222B14;
extern struct { TexCoord *list; } D_00222B18;
extern u64 D_0021DA58;
extern u8 D_003AC8C0[];
extern u64 func_00448F98(s32, s32);
extern void func_0044D668(void *, u64);
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);

/* One entry of a table of four texture coordinates each. */
static __inline__ u8 *entry(u8 *table, s32 i) {
    return table + i * 0x20;
}

static __inline__ void set_colors(s32 color) {
    D_00222B14.list[0] = color;
    D_00222B14.list[1] = color;
    D_00222B14.list[2] = color;
    D_00222B14.list[3] = color;
}

static __inline__ void add_to(vu0_q *v, vu0_q step) {
    *v = vu0_add_xyz(*v, step);
}

static __inline__ void sub_from(vu0_q *v, vu0_q step) {
    *v = vu0_sub_xyz(*v, step);
}

static __inline__ vu0_q scaled(vu0_q v, f32 amount) {
    return vu0_scale_xyz(v, vu0_float_x(amount));
}

/* The two corners on either side of a point. */
static __inline__ void put_edge(s32 k, vu0_q at, vu0_q side) {
    vu0_q corner = at;

    add_to(&corner, side);
    D_00222B10.list[k] = corner;
    sub_from(&at, side);
    D_00222B10.list[k + 1] = at;
}

/* How far above the middle a fill of 0 to 1 stands. */
static __inline__ f32 level_of(f32 fill, f32 high) {
    return (0.5f - fill) * 2.0f * high;
}

/* Draws a gauge on a moby's face in up to three parts: the full part, a soft edge and the empty part, then a shine. */
void func_L01_00462E40(Moby *moby) {
    Vars *vars = moby->vars;
    s32 parts = 0;
    s32 i;
    f32 scale, wide, high;
    vu0_q center;

    if (vars->fill - 0.03f > 0.0f) parts = 1;
    if (vars->fill + 0.03f > 0.0f && vars->fill - 0.03f < 1.0f) parts |= 2;
    if (vars->fill + 0.03f < 1.0f) parts |= 4;
    scale = moby->scale / moby->kind->size;
    wide = scale * 0.88f;
    high = scale * 0.68f;
    center = vars->offset;
    center = vu0_add_xyz(center, vu0_scale_xyz(moby->axes[1], vu0_float_x(scale * 0.08f)));
    for (i = 0; i < 3; i++) {
        s32 skip = !((parts >> i) & 1);

        if (!skip) {
            s32 color;
            f32 low, top;

            func_0044D668(&D_00222B10, vars->texture == 0x7C ? D_0021DA58 : func_00448F98(vars->texture, 1));
            func_0044D2B8(&D_00222B10, i != 1, 1, 1);
            color = i == 1 ? 0x7F1F1F1F : vars->color;
            set_colors(color);
            D_00222B18.list[0].u = D_00222B18.list[2].u = i == 1 ? 0.03f : 0.0f;
            D_00222B18.list[1].u = D_00222B18.list[3].u = i == 1 ? 0.97f : 1.0f;
            low = vars->fill - 0.03f;
            low = low < 0.0f ? 0.0f : low;
            top = vars->fill + 0.03f;
            top = top > 1.0f ? 1.0f : top;
            if (i == 0) {
                vu0_q a, b, side;

                D_00222B18.list[0].v = D_00222B18.list[1].v = vars->top;
                D_00222B18.list[2].v = D_00222B18.list[3].v = low * vars->height;
                a = center;
                add_to(&a, scaled(moby->axes[2], high));
                side = scaled(moby->axes[0], wide);
                put_edge(0, a, side);
                b = center;
                add_to(&b, scaled(moby->axes[2], level_of(low, high)));
                put_edge(2, b, side);
            } else if (i == 1) {
                vu0_q a, b, side;

                D_00222B18.list[0].v = D_00222B18.list[1].v = low * vars->height;
                D_00222B18.list[2].v = D_00222B18.list[3].v = top * vars->height;
                a = center;
                add_to(&a, scaled(moby->axes[2], level_of(low, high)));
                side = scaled(moby->axes[0], wide);
                put_edge(0, a, side);
                b = center;
                add_to(&b, scaled(moby->axes[2], level_of(top, high)));
                put_edge(2, b, side);
            } else {
                vu0_q a, b, side;

                D_00222B18.list[0].v = D_00222B18.list[1].v = top * vars->height;
                D_00222B18.list[2].v = D_00222B18.list[3].v = vars->height;
                a = center;
                add_to(&a, vu0_scale_here(moby->axes[2], vu0_float_x(level_of(top, high))));
                side = scaled(moby->axes[0], wide);
                b = center;
                sub_from(&b, vu0_scale_here(moby->axes[2], vu0_float_x(high)));
                put_edge(0, a, side);
                put_edge(2, b, side);
            }
            func_0044DAB0(&D_00222B10, 1);
        }
    }
    if (vars->shine) {
        vu0_q a, b, side, up;
        vu0_q high_x, wide_x;
        s32 i;
        const TexCoord *from;

        func_0044D538(&D_00222B10, 0x1C);
        func_0044D2B8(&D_00222B10, 0, 1, 1);
        D_00222B14.list[0] = 0x0AFFFFFF;
        D_00222B14.list[1] = 0x0AFFFFFF;
        D_00222B14.list[2] = 0x0AFFFFFF;
        D_00222B14.list[3] = 0x0AFFFFFF;
        high_x = vu0_float_x(high);
        wide_x = vu0_float_x(wide);
        from = (const TexCoord *)entry(D_003AC8C0, 1);
        for (i = 0; i < 4; i++, from++) {
            D_00222B18.list[i].u = from->u;
            D_00222B18.list[i].v = from->v * 2.2f;
        }
        a = b = center;
        up = vu0_scale_xyz(moby->axes[2], high_x);
        side = vu0_scale_xyz(moby->axes[0], wide_x);
        a = vu0_add_xyz(a, up);
        D_00222B10.list[0] = vu0_add_xyz(a, side);
        D_00222B10.list[1] = vu0_sub_xyz(a, side);
        b = vu0_sub_xyz(b, up);
        D_00222B10.list[2] = vu0_add_xyz(b, side);
        D_00222B10.list[3] = vu0_sub_xyz(b, side);
        func_0044DAB0(&D_00222B10, 1);
    }
}
