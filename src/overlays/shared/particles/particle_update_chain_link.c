/* cflags: -mvu0-use-vf0-vf7 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    vu0_q velocity;
    u8 *anchor;
    u8 *next;
    s16 a18, a1A, collision, flags;
} Vars;

typedef struct {
    vu0_q q;
} Vector;

typedef struct {
    u8 type;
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

extern vu0_q camera_position_l00_menu[];
extern vu0_q coll_push_point[];
extern vu0_q coll_hit_normal[];
extern s32 coll_sphere_push(vu0_q *, f32, s32, s32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern f32 math_atan2(f32, f32);
extern void particle_free(Particle *);

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xyz(vu0_square(v), vu0_ones()), saved));
}

/* The depth of a point in the camera's space, read back from the stack. */
static __inline__ f32 depth_of(vu0_q point) {
    vu0_q r[1];

    r[0] = point;
    return vec_w(r[0]);
}

/* Moves a link's velocity half of the way to the step it has just made. */
static __inline__ void settle(Vars *vars, const vu0_q *to, const vu0_q *from) {
    vars->velocity = vu0_add_xyz(vars->velocity, vu0_sub_xyz(*to, *from));
    vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
}

/* Updates one link of a particle chain: applies the pull of the links behind it, gravity and world collision, holds it
 * within reach of the link it hangs from and turns its sprite to face that link on screen. */
void particle_update_chain_link(Particle *p) {
    Vector position;
    Vars *vars = &p->vars;
    Vars *link_vars;
    u8 *link;
    f32 distance, damping;
    s32 alpha;
    vu0_q pull, away;

    if (vars->flags != 255) {
        if ((*(u8 *)&vars->flags ^ 1) & 1) {
            link_vars = 0;
            link = vars->next;
            pull = vu0_zero();
            distance = 2.0f;
            damping = 0.15f;
            if (link) link_vars = (Vars *)(link + 0x20);
            if (!vars->collision) {
                while (link && !(*(u64 *)((u8 *)link_vars + 0x18) & 0x1FFFF00000000ULL)) {
                    position.q = vu0_sub_xyz(*(vu0_q *)(link + 0x10), p->position);
                    position.q = vu0_resize_at(&position.q, 0.2f / (distance * distance));
                    distance += 1.0f;
                    damping *= 0.999f;
                    pull = vu0_add_xyz(pull, position.q);
                    link = link_vars->next;
                    if (link) link_vars = (Vars *)(link + 0x20);
                }
            }
            damping = (0.15f - damping) + 1.07f;
            if (!link_vars || !link_vars->collision) vars->velocity = vu0_add_xyz(vars->velocity, pull);
            else vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F000000));
            if (vars->next) vars->velocity = vu0_scale_xyz(vars->velocity, vu0_float_x(damping));
            else vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F7851EC));
            vars->velocity = vu0_sub_z(vars->velocity, vu0_const_x(0x3CA3D70A));
            position.q = vu0_add_xyz(p->position, vars->velocity);
        } else {
            position.q = p->position;
        }
        if (vars->anchor) {
            away = vu0_sub_xyz(position.q, *(vu0_q *)(vars->anchor + 0x10));
            if (__builtin_fabsf(length_of(away) - 0.15f) > 0.1f) {
                away = vu0_resize_at(&away, 0.15f);
                position.q = vu0_add_xyz(away, *(vu0_q *)(vars->anchor + 0x10));
            }
            if (coll_sphere_push(&position.q, 0.15f, 0, 0)) {
                if (!vars->collision) position.q = coll_push_point[0];
                else position.q = p->position;
                vars->collision = 1;
            } else {
                vars->collision = 0;
            }
            if (vars->collision) {
                vars->velocity = vector_reflect_off_plane(vars->velocity, coll_hit_normal[0]);
                vars->velocity = vu0_scale_xyz(vars->velocity, vu0_const_x(0x3F733333));
            } else {
                settle(vars, &position.q, &p->position);
            }
            settle(vars, &position.q, &p->position);
        }
        p->position = position.q;
        if (*(u16 *)&vars->flags & 2) {
            alpha = (p->color >> 24) - 2;
            if (alpha > 0) {
                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
            } else if (!vars->next) {
                if (vars->anchor) *(s32 *)(vars->anchor + 0x34) = 0;
                particle_free(p);
                return;
            }
        }
    }
    if (vars->anchor) {
        vu0_q *camera = camera_position_l00_menu;
        vu0_q *matrix = camera - 8;
        vu0_q a, b;
        s32 acc;
        f32 angle, scale;

        a = vu0_sub_xyz(*(vu0_q *)(vars->anchor + 0x10), camera[0]);
        a = vu0_turn4_row(a, matrix[0], matrix[1], matrix[2], matrix[3], acc);
        scale = 1.0f / depth_of(a);
        a = vu0_scale_xyz(a, vu0_float_x(scale));
        b = vu0_sub_xyz(p->position, camera[0]);
        b = vu0_turn4_row(b, matrix[0], matrix[1], matrix[2], matrix[3], acc);
        scale = 1.0f / depth_of(b);
        b = vu0_scale_xyz(b, vu0_float_x(scale));
        a = vu0_sub_xyz(a, b);
        angle = math_atan2(vec_x(a), vec_y(a));
        p->angle = (s32)(angle * 128.0f / 3.1415927f) - 32;
    }
}
