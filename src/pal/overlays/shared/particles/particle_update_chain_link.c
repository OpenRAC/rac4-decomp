/* cflags: @divpad -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct Particle Particle;

typedef struct Link {
    vu0_q velocity;
    Particle *prev;
    Particle *next;
    s32 pad18;
    s16 hit;
    union {
        s16 flags;
        u8 low;
    } u;
} Link;

struct Particle {
    u8 pad0[4];
    u32 color;
    u8 angle;
    u8 pad9[7];
    vu0_q position;
    Link link;
};

extern vu0_q D_L00_0022CAC0[];
extern vu0_q D_L01_00242470;
extern vu0_q coll_hit_normal;

extern s32 coll_sphere_push(vu0_q *, s32, s32, f32);
extern vu0_q vector_reflect_off_plane(vu0_q, vu0_q);
extern void particle_free(void *);
extern f32 math_atan2_pal(f32, f32);

/* Whether a link moves by itself. */
static __inline__ s32 loose(Link *link) {
    return !(link->u.low & 1);
}

/* The particle that a link points to. */
static __inline__ Particle *get(Particle **at) {
    return *at;
}

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* The way from b to a. */
static __inline__ vu0_q between(const vu0_q *a, const vu0_q *b) {
    return vu0_sub_xyz(*a, *b);
}

/* The point moved by the matrix m. A macro, so that acc is the caller's own variable. */
#define transform(out, v, m, acc)                                                    \
    {                                                                                \
        vu0_q r[1];                                                                  \
        r[0] = vu0_turn4_row(v, (m)[0], (m)[1], (m)[2], (m)[3], acc);                \
        out = r[0];                                                                  \
    }

/* Turns a speed half way to a point. */
static __inline__ void steer(Link *link, vu0_q target, Particle *p) {
    link->velocity = vu0_add_xyz(link->velocity, vu0_sub_xyz(target, p->position));
    link->velocity = vu0_scale_xyz(link->velocity, vu0_const_x(0x3F000000));
}

/* One link of a chain of particles: it is pushed away from those behind it, stays near the one in front, slides along
 * walls, fades out and turns along the chain on the screen. */
void particle_update_chain_link(Particle *p) {
    Link *link = &p->link;
    vu0_q target;

    if (link->u.flags != 0xFF) {
        if (loose(link)) {
            Particle *next = link->next;
            Link *other = NULL;
            vu0_q push = vu0_zero();
            f32 count = 2.0f;
            f32 slow = 0.15f;

            if (next) {
                other = &next->link;
            }
            if (link->hit == 0) {
                while (next && other->hit == 0 && !(other->u.flags & 1)) {
                    target = between(&next->position, &p->position);
                    target = vu0_resize_copy(target, 0.2f / (count * count));
                    push = vu0_add_xyz(push, target);
                    count += 1.0f;
                    slow *= 0.999f;
                    next = get(&other->next);
                    if (next) {
                        other = &next->link;
                    }
                }
            }
            slow = 0.15f - slow + 1.07f;
            if (other == NULL || other->hit == 0) {
                link->velocity = vu0_add_xyz(link->velocity, push);
            } else {
                link->velocity = vu0_scale_xyz(link->velocity, vu0_const_x(0x3F000000));
            }
            if (link->next) {
                link->velocity = vu0_scale_xyz(link->velocity, vu0_float_x(slow));
            } else {
                link->velocity = vu0_scale_xyz(link->velocity, vu0_const_x(0x3F7851EC));
            }
            link->velocity = vu0_sub_z(link->velocity, vu0_const_x(0x3CEBEDFB));
            target = vu0_add_xyz(p->position, link->velocity);
        } else {
            target = p->position;
        }
        if (link->prev) {
            vu0_q way = vu0_copy(between(&target, &link->prev->position));

            if (__builtin_fabsf(length_of(way) - 0.15f) > 0.1f) {
                target = vu0_add_xyz(vu0_resize_copy(way, 0.15f), link->prev->position);
            }
            if (coll_sphere_push(&target, 0, 0, 0.15f)) {
                if (link->hit == 0) {
                    target = D_L01_00242470;
                } else {
                    target = p->position;
                }
                link->hit = 1;
            } else {
                link->hit = 0;
            }
            if (link->hit) {
                link->velocity = vector_reflect_off_plane(link->velocity, coll_hit_normal);
                link->velocity = vu0_scale_xyz(link->velocity, vu0_const_x(0x3F733333));
            } else {
                steer(link, target, p);
            }
            steer(link, target, p);
        }
        p->position = target;
        if (link->u.flags & 2) {
            s32 alpha = (p->color >> 24) - 2;

            if (alpha > 0) {
                p->color = (p->color & 0xFFFFFF) | (alpha << 24);
            } else if (link->next == NULL) {
                if (link->prev) {
                    link->prev->link.next = NULL;
                }
                particle_free(p);
                return;
            }
        }
    }
    if (link->prev) {
        const vu0_q *eye = D_L00_0022CAC0;
        const vu0_q *m = &eye[-8];
        s32 acc;
        vu0_q from, to, way;
        f32 scale;

        transform(from, vu0_sub_xyz(link->prev->position, eye[0]), m, acc);
        scale = 1.0f / vec_w(from);
        from = vu0_scale_xyz(from, vu0_float_x(scale));
        transform(to, vu0_sub_xyz(p->position, eye[0]), m, acc);
        scale = 1.0f / vec_w(to);
        to = vu0_scale_xyz(to, vu0_float_x(scale));
        way = vu0_sub_xyz(from, to);
        p->angle = (s32)(math_atan2_pal(vec_x(way), vec_y(way)) * 128.0f / 3.1415927f) - 0x20;
    }
}
