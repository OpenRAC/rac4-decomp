/* cflags: @divpad -mvu0-use-vf0-vf6 */
/* PAL near miss. BYTES 249/800 (84 words differ).
 * Check: python3 tools/check_func.py --version pal func_L00_0061BF78 nonmatching/pal/shared/func_L00_0061BF78.c --diff */
#include "common.h"
#include "vu0.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    Point direction;
    u8 shade;
    u8 flags;
    u8 life;
    u8 speed;
    Point drift;
    u8 start_speed;
    u8 end_speed;
    u8 start_size;
    u8 end_size;
} Vars;

typedef struct {
    u8 f0;
    u8 blend;
    u8 texture;
    u8 render;
    u32 color;
    u8 angle;
    u8 kind;
    s16 life;
    f32 size;
    vu0_q position;
    Vars vars;
} Particle;

extern s32 func_00453D20(s16 *);
extern u32 func_00454480(u32, u32, f32);
extern f32 func_004743C0(f32);
extern void func_004915B0(Particle *);
extern void func_004EEDC8__pal(vu0_q *, vu0_q *, s32);

static __inline__ vu0_q join(vu0_q xy, vu0_q zw) {
    return pcpyld_asm(zw, xy);
}

static __inline__ vu0_q load_point(const Point *p) {
    return join(vu0_load_pair(p->x, p->y), vu0_load_pair(p->z, 0));
}

/* Flies along its direction and drifts to the side while its speed, size and colour change; then fades out over 17 more
 * frames and frees itself. */
void func_L00_0061BF78(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q kept[1], drift, direction, step, moved;
    s32 shade, alpha, fading, spin;
    f32 start_speed, end_speed, start_size, end_size, speed, pace;
    f32 t, fade;

    drift = load_point(&vars->drift);
    kept[0] = drift;
    direction = load_point(&vars->direction);
    shade = vars->shade & 0xF;
    shade |= (shade << 16) | (shade << 8);
    start_speed = (f32)vars->start_speed * 0.0078125f;
    end_speed = (f32)vars->end_speed * 0.0078125f;
    start_size = (f32)vars->start_size * 0.0078125f * 210000.0f;
    end_size = (f32)vars->end_size * 0.0078125f * 210000.0f;
    speed = (f32)vars->speed * 0.0078125f;
    alpha = (vars->shade >> 4) | 0x70;
    fading = vars->flags & 0xF;
    spin = vars->flags >> 4;
    func_004EEDC8__pal(&p->position, &p->position, 0);
    t = 1.0f - (f32)p->life / (f32)vars->life;
    if (fading == 0) {
        p->color = func_00454480(0x103080, shade, t) | (alpha << 24);
        p->size = start_size + (end_size - start_size) * t;
        pace = start_speed + (end_speed - start_speed) * t;
        moved = vu0_scale_xyz(drift, vu0_float_x(speed * func_004743C0(t)));
    } else {
        fade = func_004743C0(t);
        pace = end_speed;
        p->color = shade | ((s32)((f32)alpha - (f32)alpha * fade) << 24);
        moved = vu0_scale_xyz(kept[0], vu0_float_x(speed));
    }
    step = vu0_resize_at_slot(&direction, pace);
    p->position = vu0_add_xyz(moved, vu0_add_xyz(p->position, step));
    p->angle += spin;
    if (func_00453D20(&p->life)) {
        if (fading == 0) {
            vars->life = 17;
            vars->flags |= 1;
            p->life = 17;
        } else {
            func_004915B0(p);
        }
    }
}
