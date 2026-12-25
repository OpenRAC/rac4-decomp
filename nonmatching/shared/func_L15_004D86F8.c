/* Not matching yet: SIZE ours 1900 / disc 1944 (tools/try_func.py func_L15_004D86F8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"

/* A texture corner. */
typedef struct {
    f32 u, v;
} TexCoord;

/* One of the nine sheets of the beam: its corners, their texture corners, and the bone it hangs on. */
typedef struct {
    vu0_q corners[4];
    TexCoord texcoords[4];
    u8 pad60[8];
    s32 bone;
    u8 left;
    u8 pad6D[3];
} Sheet;

typedef struct {
    vu0_q f0;
    u8 pad10[0x470 - 0x10];
} View;

typedef struct {
    u8 pad00[0x108];
    void *f108;
    void *f10C;
    u8 pad110[0x1BC - 0x110];
    s32 f1BC;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *fAC;
} Moby;

extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044D668(void *, u64);
extern void func_0044DAB0(void *, s32);
extern void func_00453718(void *, const void *, u32);
extern void func_0046C880(void *, s32, vu0_q *);
extern void func_0046C978(void *, s32, vu0_q *);
extern s32 func_00472560(s32);
extern f32 func_004756D0(f32, f32, f32);
extern u64 func_L15_00518658(void);
extern s32 D_0021DD9C;
extern vu0_q *D_00222490;
extern struct {
    u32 *colors;
    TexCoord *texcoords;
} D_00222494;
extern View D_0022CD80[];
extern Sheet D_003AA6A0[];
extern u8 D_003AAEA0[];

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    vu0_q d = vu0_sub_xyz(a, b);

    return vu0_read_x(vu0_sqrt(vu0_dot_xyz(d, d), saved));
}

/* A row of the table of texture corners. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Gives the four corners one color. */
static __inline__ void set_color(u32 color) {
    D_00222494.colors[0] = color;
    D_00222494.colors[1] = color;
    D_00222494.colors[2] = color;
    D_00222494.colors[3] = color;
}

/* One number as a part of another. */
static __inline__ f32 ratio(f32 a, f32 b) {
    return a / b;
}

/* A value between two limits, held there. */
static __inline__ void lerp_within(f32 *v, f32 low, f32 high, f32 part) {
    *v = func_004756D0(low, high, part);
    *v = fmin_asm(*v, high);
    *v = fmax_asm(*v, low);
}

static __inline__ vu0_q turned(vu0_q v, const vu0_q *m) {
    s32 acc;

    v = vu0_turn4_row(v, m[0], m[1], m[2], m[3], acc);
    return v;
}

static __inline__ vu0_q turned2(vu0_q v, vu0_q x, vu0_q y, vu0_q z, vu0_q w) {
    s32 acc;

    v = vu0_turn4_row(v, x, y, z, w, acc);
    return v;
}

static __inline__ vu0_q raised(vu0_q v, f32 y) {
    v = vu0_set_y(v, vu0_float_x(y));
    return v;
}

static __inline__ vu0_q moved(vu0_q v, vu0_q by) {
    v = vu0_add_xyz(v, by);
    return v;
}

static __inline__ f32 signed_like(f32 v, f32 sign) {
    if (!(0.0f < sign)) {
        v = -v;
    }
    return v;
}

/* The matrix of the bone a sheet hangs on. */
static __inline__ void bone_matrix(Vars *vars, s32 n, vu0_q *m) {
    func_0046C880(D_003AA6A0[n].left ? vars->f108 : vars->f10C, D_003AA6A0[n].bone, m);
}

static __inline__ void draw_a(Vars *vars, f32 scale) {
    s32 n;
    Sheet *sheets;

    for (n = 0; n < 9; n++) {
        vu0_q points[4];
        vu0_q m[4];
        s32 i;
        s32 j;

        sheets = D_003AA6A0;
        for (j = 3; j != -1; j--) {
        }
        func_0046C880(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
        for (i = 0; i < 4; i++) {
            vu0_q corner;

            *(points + i) = sheets[n].corners[i];
            corner = *(points + i);
            {f32 y = scale; if (!(0.0f < vec_y(corner))) { y = -scale; } corner = vu0_set_y(corner, vu0_float_x(y));}
            *(points + i) = corner;
            corner = vu0_turn4(corner, m);
            *(points + i) = corner;
            corner = vu0_add_xyz(corner, m[3]);
            *(points + i) = corner;
            D_00222494.texcoords[i] = sheets[n].texcoords[i];
        }
        D_00222490[0] = points[0];
        D_00222490[1] = points[1];
        D_00222490[2] = points[2];
        D_00222490[3] = points[3];
        func_0044DAB0(&D_00222490, 1);
    }
}

static __inline__ void draw_b(Vars *vars, f32 scale) {
    s32 n;
    Sheet *sheets;

    for (n = 0; n < 9; n++) {
        vu0_q points[4];
        vu0_q m[4];
        s32 i;
        s32 j;

        sheets = D_003AA6A0;
        for (j = 3; j != -1; j--) {
        }
        func_0046C880(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
        for (i = 0; i < 4; i++) {
            vu0_q corner;

            *(points + i) = sheets[n].corners[i];
            corner = *(points + i);
            {f32 y = scale; if (!(0.0f < vec_y(corner))) { y = -scale; } corner = vu0_set_y(corner, vu0_float_x(y));}
            *(points + i) = corner;
            corner = vu0_turn4(corner, m);
            *(points + i) = corner;
            corner = vu0_add_xyz(corner, m[3]);
            *(points + i) = corner;
        }
        D_00222490[0] = points[0];
        D_00222490[1] = points[1];
        D_00222490[2] = points[2];
        D_00222490[3] = points[3];
        func_0044DAB0(&D_00222490, 1);
    }
}

static __inline__ void draw_c(Vars *vars, f32 scale) {
    s32 n;
    Sheet *sheets;

    for (n = 0; n < 9; n++) {
        vu0_q points[4];
        vu0_q m[4];
        s32 i;
        s32 j;

        sheets = D_003AA6A0;
        for (j = 3; j != -1; j--) {
        }
        func_0046C880(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
        for (i = 0; i < 4; i++) {
            f32 y = scale;
            vu0_q corner;

            *(points + i) = sheets[n].corners[i];
            corner = *(points + i);
            if (!(0.0f < vec_y(corner))) {
                y = -y;
            }
            corner = vu0_set_y(corner, vu0_float_x(y));
            *(points + i) = corner;
            corner = vu0_turn4(corner, m);
            *(points + i) = corner;
            corner = vu0_add_xyz(corner, m[3]);
            *(points + i) = corner;
            D_00222494.texcoords[i] = sheets[n].texcoords[i];
        }
        D_00222490[0] = points[0];
        D_00222490[1] = points[1];
        D_00222490[2] = points[2];
        D_00222490[3] = points[3];
        func_0044DAB0(&D_00222490, 1);
    }
}

/* Draws the nine sheets of the beam between the hands, thicker the farther the camera is away. */
void func_L15_004D86F8(Moby *moby) {
    Vars *vars = moby->fAC;
    vu0_q place;
    vu0_q eye;
    f32 scale;

    eye = D_0022CD80[D_0021DD9C].f0;
    func_0046C978(D_003AA6A0[4].left ? vars->f108 : vars->f10C, D_003AA6A0[4].bone, &place);
    lerp_within(&scale, 0.025f, 0.25f, ratio(distance(eye, place), 100.0f));
    if (vars->f1BC == 2 || vars->f1BC == 3) {
        func_0044D668(&D_00222490, func_L15_00518658());
        func_00453718(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
        set_color(0xFF808080);
        func_0044D2B8(&D_00222490, 3, 1, 1);
        {
        s32 n;
    Sheet *sheets;

        for (n = 0; n < 9; n++) {
            {vu0_q points[4];
            vu0_q m[4];
            s32 i;
            s32 j;

            sheets = D_003AA6A0;
            for (j = 3; j != -1; j--) {
            }
            func_0046C880(sheets[n].left ? vars->f108 : vars->f10C, sheets[n].bone, m);
            for (i = 0; i < 4; i++) {
                vu0_q corner;

                *(points + i) = sheets[n].corners[i];
                corner = *(points + i);
                {f32 y = scale; if (!(0.0f < vec_y(corner))) { y = -scale; } corner = vu0_set_y(corner, vu0_float_x(y));}
                *(points + i) = corner;
                corner = vu0_turn4(corner, m);
                *(points + i) = corner;
                corner = vu0_add_xyz(corner, m[3]);
                *(points + i) = corner;
                D_00222494.texcoords[i] = sheets[n].texcoords[i];
            }
            D_00222490[0] = points[0];
            D_00222490[1] = points[1];
            D_00222490[2] = points[2];
            D_00222490[3] = points[3];
            func_0044DAB0(&D_00222490, 1);}
        }
        }
    } else if (vars->f1BC == 1) {
        func_0044D538(&D_00222490, 0x1A);
        func_00453718(D_00222494.texcoords, entry(D_003AAEA0, func_00472560(8)), 0x20);
        set_color(0xFF808080);
        func_0044D2B8(&D_00222490, 3, 1, 1);
        draw_b(vars, scale);
    } else if (vars->f1BC == 4) {
        func_0044D538(&D_00222490, 0x62);
        func_00453718(D_00222494.texcoords, entry(D_003AAEA0, 3), 0x20);
        set_color(0xFF808080);
        func_0044D2B8(&D_00222490, 3, 1, 1);
        draw_c(vars, scale);
    }
}
