/* Not matching yet: BYTES 48/664 (23 words differ) (tools/try_func.py func_L00_00618C80 --diff). Not part of the build. */
/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "vu0.h"

typedef struct {
    f32 x, y, z;
    s32 color;
    u8 spin;
    u8 life;
    u8 alpha;
    u8 flags;
    u8 reach;
    u8 start_speed;
    u8 end_speed;
    u8 travelled;
    f32 start_size;
    f32 end_size;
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

extern f32 D_0021EDB4[];
extern s32 func_00453508(s16 *);
extern u32 func_00453C68(s32, s32, f32);
extern f32 func_00473AE0(f32);
extern void func_00490AC8(Particle *);
extern void func_004EDD90(vu0_q *, vu0_q *, s32);

/* Two floats in memory as one doubleword. */
#define vu0_load_pair(lo, hi)                             \
    __extension__({                                       \
        u64 pair_;                                        \
        s32 hi_, lo_;                                     \
        __asm__("lw %1, %3\n\tlw %2, %4\n\tpextlw %0, %1, %2" \
                : "=r"(pair_), "=&r"(hi_), "=&r"(lo_)     \
                : "m"(hi), "m"(lo));                      \
        pair_;                                            \
    })

/* Flies along its direction, its speed, size and colour going from one value to another, until it has gone its reach;
 * then spins in place. At the end of its life it fades out over 20 more frames and frees itself. */
void func_L00_00618C80(Particle *p) {
    Vars *vars = &p->vars;
    vu0_q direction;
    f32 start, end, reach, travelled;
    f32 t, fade, speed;

    direction = vu0_pack(vu0_load_pair(vars->x, vars->y), vu0_load_pair(vars->z, D_0021EDB4));
    start = (f32)vars->start_speed * 0.0078125f;
    end = (f32)vars->end_speed * 0.0078125f;
    reach = (f32)vars->reach * 0.0078125f;
    travelled = (f32)vars->travelled * 0.0078125f;
    func_004EDD90(&p->position, &p->position, 0);
    t = 1.0f - (f32)p->life / (f32)vars->life;
    if ((vars->flags & 1) == 0) {
        p->color = func_00453C68(0x103080, vars->color, t) | (vars->alpha << 24);
        speed = start + (end - start) * t;
        p->size = vars->start_size + (vars->end_size - vars->start_size) * t;
    } else {
        fade = func_00473AE0(t);
        speed = end;
        p->color = vars->color | ((s32)((f32)vars->alpha - (f32)vars->alpha * fade) << 24);
    }
    if ((vars->flags & 2) == 0) {
        p->position = vu0_add_xyz(p->position, vu0_scale_xyz(direction, vu0_float_x(speed)));
        travelled = travelled + speed;
        if (travelled <= reach) {
            vars->travelled = (s32)(travelled * 128.0f);
        } else {
            vars->flags = vars->flags | 2;
            direction = vu0_scale_xyz(direction, vu0_float_x(reach - travelled));
            p->position = vu0_add_xyz(direction, p->position);
        }
    }
    p->angle = p->angle + vars->spin;
    if (func_00453508(&p->life) != 0) {
        if ((vars->flags & 1) == 0) {
            vars->flags = vars->flags | 1;
            vars->life = 20;
            p->life = 20;
        } else {
            func_00490AC8(p);
        }
    }
}
