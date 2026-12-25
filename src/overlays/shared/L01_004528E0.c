/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 u;
    f32 v;
} TexCoord;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0xA0];
    vu0_q fC0[3];
} Target;

typedef struct {
    s32 f0;
    Target *f4;
    f32 f8;
    f32 fC;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *fAC;
} Moby;

extern s32 D_0021DDB8;
extern s32 D_0021DE10;
extern vu0_q *D_00222B10[2];
extern s32 *D_00222B14[2];
extern TexCoord *D_00222B18[2];
extern u8 D_003AC8C0[];
extern void func_0044D2B8(void *, s32, s32, s32);
extern void func_0044D538(void *, s32);
extern void func_0044DAB0(void *, s32);

/* How far a counter is through its cycle. */
static __inline__ f32 cycle(s32 time, s32 length) {
    return (f32)(time % length) / (f32)length;
}

/* Moves a picture on the square. */
static __inline__ void place_picture(const TexCoord *corners, f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222B18[0][i].u = corners[i].u + u;
        D_00222B18[0][i].v = corners[i].v + v;
    }
}

/* An entry of a table of 0x20 byte entries. */
static __inline__ TexCoord *entry(u8 *table, s32 index) {
    return (TexCoord *)(table + index * 0x20);
}

/* One gray for the four corners. */
static __inline__ void set_colors(f32 alpha) {
    s32 color = ((s32)alpha << 24) | 0x101010;

    D_00222B14[0][0] = color;
    D_00222B14[0][1] = color;
    D_00222B14[0][2] = color;
    D_00222B14[0][3] = color;
}

/* Draws a shield: a square on either side of its owner, with a picture that runs along it. */
void func_L01_004528E0(Moby *moby) {
    Vars *vars = moby->fAC;
    Target *owner;
    vu0_q x, y, z, middle, size, twice;
    f32 time;
    s32 period;

    owner = vars->f4;
    func_0044D538(D_00222B10, 0xD);
    x = owner->fC0[0];
    size = vu0_load_x(vars->f8);
    z = vu0_scale_xyz(owner->fC0[2], size);
    x = vu0_scale_xyz(x, size);
    y = vu0_scale_xyz(owner->fC0[1], size);
    middle = vu0_add_xyz(owner->f10, z);
    middle = vu0_add_xyz(middle, x);
    period = 180;
    D_00222B10[0][0] = vu0_add_xyz(middle, y);
    D_00222B10[0][1] = vu0_sub_xyz(middle, y);
    middle = vu0_add_xyz(vu0_sub_xyz(owner->f10, z), x);
    D_00222B10[0][2] = vu0_add_xyz(middle, y);
    D_00222B10[0][3] = vu0_sub_xyz(middle, y);
    time = cycle(D_0021DDB8, period);
    func_0044D2B8(D_00222B10, 1, 1, 1);
    if (D_0021DE10 == 6 || D_0021DE10 == 0x1A || D_0021DE10 == 0x2E || D_0021DE10 == 0x42) {
        set_colors(vars->fC * 191.0f);
    } else {
        set_colors(vars->fC * 223.0f);
    }
    place_picture(entry(D_003AC8C0, 3), 0.0f, time);
    func_0044DAB0(D_00222B10, 1);
    twice = vu0_scale_xyz(x, vu0_const_x(0x40000000));
    D_00222B10[0][0] = vu0_sub_xyz(D_00222B10[0][0], twice);
    D_00222B10[0][1] = vu0_sub_xyz(D_00222B10[0][1], twice);
    D_00222B10[0][2] = vu0_sub_xyz(D_00222B10[0][2], twice);
    D_00222B10[0][3] = vu0_sub_xyz(D_00222B10[0][3], twice);
    place_picture(entry(D_003AC8C0, 4), 0.0f, time);
    func_0044DAB0(D_00222B10, 1);
}
