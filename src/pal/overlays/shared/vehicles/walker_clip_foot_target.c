/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Moby;

typedef struct {
    u8 pad00[0x14];
    f32 height;
} Legs;

typedef struct {
    vu0_q point, f10, normal;
} Contact;

extern Contact collision_hit_point;
extern vu0_q coll_normal; /* `collision_hit_point`.normal under its own name */
extern s32 timer_tick_pal(s32 *);
extern f32 walker_get_ride_margin(Moby *, Legs *);
extern s32 walker_trace_first_hit(vu0_q, vu0_q);
extern f32 walker_ground_height(vu0_q, s32 *, f32);
extern s32 walker_surface_is_safe(s32);

/* Copies a vector by address. */
static __inline__ void set(vu0_q *to, const vu0_q *from) {
    *to = *from;
}

/* The x lane of a sum, which is kept on the stack. */
static __inline__ f32 kept_x(vu0_q sum) {
    vu0_q saved[2];

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The square root of a sum. */
static __inline__ f32 root_x(vu0_q sum) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(sum, saved));
}

/* The z lane of the unit normal of the ground found last. */
static __inline__ f32 flatness(void) {
    vu0_normalize(&coll_normal);
    return vu0_lane_z(coll_normal);
}

/* Stores the difference of two vectors. */
static __inline__ void sub_to(vu0_q *out, vu0_q a, vu0_q b) {
    *out = vu0_sub_xyz(a, b);
}

/*
 * vu0_resize_own whose vmulq clobbers HI, as in vu0_resize_at_slot, instead of
 * naming Q as a second output. An asm with two outputs lists its inputs twice,
 * so the copy r counts three references; with the clobber it counts two and
 * the caller's vectors get their registers first.
 * SN 2.95.3, `walker_clip_foot_target` (1352 bytes), only the second of the three
 * calls changed, differing words:
 *   this helper 0, vu0_resize_own 15, vu0_resize_at_slot 145,
 *   vu0_resize_at_acc and vu0_resize_at_acc2 size
 */
static __inline__ vu0_q resize_once(vu0_q v, f32 length) {
    vu0_q out, r, product, weight, sum, scale;
    vu0_q saved[2];
    s32 bits, word, acc, q;

    weight = vu0_ones();
    product = vu0_mul(v, v);
    __asm__("mfc1 %0, %1" : "=r"(word) : "f"(length));
    __asm__("vadday.x ACC, %1, %1y" : "=l"(acc) : "j"(product));
    __asm__("vmaddz.x %0, %1, %2z" : "=j"(sum) : "j"(weight), "j"(product), "l"(acc));
    __asm__("qmtc2 %1, %0" : "=j"(scale) : "r"(word)); r = v; __asm__("vrsqrt Q, %1x, %2x" : "=h"(q) : "j"(scale), "j"(sum));
    saved[0] = sum;
    __asm__("qmfc2.ni %0, %1" : "=r"(bits) : "j"(sum));
    if (bits) {
        __asm__("vwaitq" : : "h"(q));
        __asm__("vmulq.xyz %0, %0, Q" : "=j"(out) : "0"(r) : "hi");
    } else {
        __asm__("vsub.xyz %0, $vf0, $vf0" : "=j"(out) : "0"(v));
    }
    return out;
}

/* Moves a leg's goal to a place that can be reached from the body and where the ground is not too low. */
void walker_clip_foot_target(Moby *moby, Legs *legs, vu0_q *goal) {
    s32 surface, state;
    vu0_q point, old, from, back, way, step, reach, hit, side, spot;
    vu0_q place, hold;
    f32 limit, height;
    s32 i, acc;

    point = *goal;
    point = old = vu0_max_z(point, vu0_float_x(vec_z(moby->position)));
    from = vu0_copy_z(moby->position, point);
    limit = walker_get_ride_margin(moby, legs) - 0.5f;
    state = 0;
    if (walker_trace_first_hit(from, point)) {
        sub_to(&way, point, from);
        step = way;
        hit = vu0_add_xyz(resize_once(step, -0.1f), collision_hit_point.point);
        vu0_normalize(&collision_hit_point.normal);
        reach = vu0_sub_xyz(old, hit);
        side = vu0_sub_xyz(way, vu0_scale_xyz(coll_normal, vu0_float_x(kept_x(vu0_sum_acc(vu0_mul(way, coll_normal), vu0_ones(), acc)))));
        point = vu0_add_xyz(resize_once(side, root_x(vu0_sum_acc(vu0_mul(reach, reach), vu0_ones(), acc))), hit);
        if (walker_trace_first_hit(hit, point)) {
            step = vu0_sub_xyz(point, hit);
            point = vu0_add_xyz(resize_once(step, -0.1f), collision_hit_point.point);
        }
    }
    *goal = point;
    height = walker_ground_height(point, &surface, 1.5f);
    if (walker_surface_is_safe(surface) == 0) {
        height = 0.0f;
        state = 1;
    }
    if (legs->height - height < limit && flatness() > 0.6f) {
        return;
    }
    back = vu0_sub_xyz(point, from);
    for (i = 1; i < 4; i++) {
        spot = vu0_add_xyz(moby->position, vu0_scale_xyz(back, vu0_float_x(1.0f - i * 0.25f)));
        set(&place, &spot);
        set(&hold, &place);
        height = walker_ground_height(hold, &surface, 1.5f);
        if (walker_surface_is_safe(surface) == 0) {
            if (state > 0) {
                *goal = hold;
            } else if (state == 0) {
                state = 1;
            }
        } else if (legs->height - height < limit) {
            if (flatness() > 0.6f) {
                *goal = hold;
                break;
            }
        } else if (state > 0) {
            *goal = hold;
        }
        if (timer_tick_pal(&state)) {
            state = -1;
        }
    }
}
