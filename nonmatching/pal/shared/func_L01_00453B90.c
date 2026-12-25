/* cflags: @divpad -mvu0-use-vf0-vf5 */
/* PAL near miss. BYTES 96/740 (30 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_00453B90 nonmatching/pal/shared/func_L01_00453B90.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    struct Vars *vars;
    u8 padB0[0x10];
    vu0_q matrix[3];
} Moby;

typedef struct Vars {
    s32 f0;
    Moby *panel;
    f32 size;
    f32 alpha;
} Vars;

extern vu0_q *D_00222C10[1];
extern struct {
    u32 *colors;
    f32 (*texcoords)[2];
} D_00222C14;
extern u8 D_003AC8C0[];
extern struct {
    s32 value;
} D_0021DE40, D_0021DE98;
extern void func_0044DBE0(void *, s32);
extern void func_0044D960(void *, s32, s32, s32);
extern void func_0044E158(void *, s32);

/* An entry of a table of 0x20 byte entries. */
static __inline__ const u8 *entry(const u8 *table, s32 index) {
    return table + index * 0x20;
}

/* Sets the four texture coordinates of a quad, moved by an offset. */
static __inline__ void set_uv(const f32 (*uv)[2], f32 u, f32 v) {
    s32 i;

    for (i = 0; i < 4; i++) {
        D_00222C14.texcoords[i][0] = uv[i][0] + u;
        D_00222C14.texcoords[i][1] = uv[i][1] + v;
    }
}

/* Gives the four corners of a quad one colour. */
static __inline__ void set_color(u32 color) {
    D_00222C14.colors[0] = color;
    D_00222C14.colors[1] = color;
    D_00222C14.colors[2] = color;
    D_00222C14.colors[3] = color;
}

/* Draws the two halves of a panel with a texture that moves every 150 frames through its height. */
void func_L01_00453B90(Moby *moby) {
    Vars *vars = moby->vars;
    Moby *panel = vars->panel;
    vu0_q side;
    vu0_q up, along, point, corner, size, two, twice;
    const f32 (*uv)[2];
    s32 i;
    f32 shift;
    s32 period;

    func_0044DBE0(D_00222C10, 0xD);
    side = panel->matrix[0];
    size = vu0_scalar(vu0_bits(vars->size));
    up = vu0_scale_xyz(panel->matrix[2], size);
    along = vu0_scale_xyz(panel->matrix[1], size);
    point = vu0_scale_xyz(side, size);
    side = point;
    point = vu0_add_xyz(vu0_add_xyz(panel->position, up), side);
    corner = vu0_add_xyz(point, along);
    D_00222C10[0][0] = corner;
    D_00222C10[0][1] = vu0_sub_xyz(point, along);
    point = vu0_add_xyz(vu0_sub_xyz(panel->position, up), side);
    D_00222C10[0][2] = vu0_add_xyz(point, along);
    D_00222C10[0][3] = vu0_sub_xyz(point, along);
    period = 150;
    shift = (f32)(D_0021DE40.value % period) / (f32)period;
    func_0044D960(D_00222C10, 1, 1, 1);
    if (D_0021DE98.value == 6 || D_0021DE98.value == 0x1A || D_0021DE98.value == 0x2E || D_0021DE98.value == 0x42) {
        set_color(((s32)(vars->alpha * 191.0f) << 24) | 0x101010);
    } else {
        set_color(((s32)(vars->alpha * 223.0f) << 24) | 0x101010);
    }
    uv = (const f32 (*)[2])entry(D_003AC8C0, 3);
    for (i = 0, two = vu0_const_x(0x40000000); i < 4; i++) {
        D_00222C14.texcoords[i][0] = uv[i][0] + 0.0f;
        D_00222C14.texcoords[i][1] = uv[i][1] + shift;
    }
    func_0044E158(D_00222C10, 1);
    twice = vu0_scale_xyz(side, two);
    D_00222C10[0][0] = vu0_sub_xyz(D_00222C10[0][0], twice);
    D_00222C10[0][1] = vu0_sub_xyz(D_00222C10[0][1], twice);
    D_00222C10[0][2] = vu0_sub_xyz(D_00222C10[0][2], twice);
    D_00222C10[0][3] = vu0_sub_xyz(D_00222C10[0][3], twice);
    set_uv((const f32 (*)[2])entry(D_003AC8C0, 4), 0.0f, shift);
    func_0044E158(D_00222C10, 1);
}
