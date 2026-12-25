/* cflags: @divpad -mvu0-use-vf0-vf4 */
/* PAL near miss. BYTES 53/856 (28 words differ).
 * Check: python3 tools/check_func.py --version pal func_L01_003C8EA8 nonmatching/pal/shared/func_L01_003C8EA8.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    s32 list;
    u8 pad04[0x2C];
    s32 color;
    s32 colorFar;
    s32 squared;
    f32 minimum;
    f32 nx, ny, nz;
    f32 radius;
    f32 x, y, z;
    f32 fade;
    f32 clip;
    u8 pad64[8];
    s32 allSides;
} Vars;

typedef struct {
    u8 pad00[0xAC];
    Vars *vars;
} Moby;

typedef struct {
    vu0_q q;
} Vector;

extern u16 **D_0021E904;
extern vu0_q (*D_00223790)[4];
extern vu0_q *D_00223788;
extern vu0_q D_002302C0;
extern s32 func_004544C8(vu0_q *, f32);
extern void func_L01_003C8E60(vu0_q *, s32 *, vu0_q *, s32 *, s32 *);
extern s32 func_L00_00621600(s32, s32, f32);
extern void func_L01_005A4050(s32, vu0_q *, s32 *, f32, f32);

/* The low halves of two quadwords as one vector. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

/* The w lane, by way of x. */
static __inline__ f32 read_w(vu0_q v) {
    vu0_q r;

    __asm__("vaddw.x %0, $vf0, %1w" : "=j"(r) : "j"(v));
    return vu0_read_x(r);
}

/* A vector scaled to length 1. */
static __inline__ vu0_q unit(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

static __inline__ void advance(vu0_q *p, vu0_q by) {
    *p = vu0_add_xyz(*p, by);
}

/* Draws a glow at every scenery piece of a list that is in view, brighter the more its front faces the camera. */
void func_L01_003C8EA8(Moby *moby) {
    vu0_q positions[70];
    s32 colors[70];
    Vector sphere;
    Vector position;
    s32 count;
    vu0_q toCamera;
    vu0_q front;
    s32 color;
    s32 i;
    Vars *vars;
    u16 *entry;

    for (i = 69; i != -1; i--) {
    }
    vars = moby->vars;
    count = 0;
    entry = D_0021E904[vars->list];
    while (entry && ((s16)entry[-1] >= 0 || entry == D_0021E904[vars->list])) {
        s32 index = *entry & 0x7FFF;
        vu0_q *matrix = D_00223790[index];

        if (!matrix) break;
        sphere.q = D_00223788[index * 2];
        sphere.q = vu0_set_w(sphere.q, vu0_from_quad(vu0_w_float(vars->radius + read_w(sphere.q))));
        if (func_004544C8(&sphere.q, vars->clip) >= 0) {
            position.q = matrix[3];
            advance(&position.q, vu0_turn(join(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, 0)), matrix));
            if (vars->allSides) {
                func_L01_003C8E60(&position.q, &vars->color, positions, colors, &count);
            } else {
                f32 facing;

                toCamera = unit(vu0_sub_xyz(D_002302C0, position.q));
                front = join(vu0_load_pair(vars->nx, vars->ny), vu0_load_pair(vars->nz, 0));
                front = vu0_turn_self(front, matrix);
                front = unit(front);
                facing = dot(toCamera, front);
                if (vars->minimum < facing) {
                    facing = facing * 0.5f + 0.5f;
                    if (vars->squared) facing *= facing;
                    color = func_L00_00621600(vars->colorFar, vars->color, facing);
                    func_L01_003C8E60(&position.q, &color, positions, colors, &count);
                }
            }
        }
        entry++;
    }
    func_L01_005A4050(count, positions, colors, vars->radius, vars->fade);
}
