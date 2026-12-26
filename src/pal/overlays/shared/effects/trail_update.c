/* cflags: @divpad -mvu0-use-vf0-vf8 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

/* A point of a trail and how far it lies from the one before it. */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 length;
} __attribute__((aligned(16))) Point;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 min_direction_dot;
    u8 pad10[0x25 - 0x10];
    u8 f25;
    u8 pad26[2];
    f32 phase_per_distance;
    f32 phase_per_frame;
    f32 shrink_speed;
    s32 max_age_frames;
    u8 pad38[0x4C - 0x38];
    f32 min_point_distance_sq;
} Def;

typedef struct {
    Def *def;
    Point *points;
    u8 *ages;
    s32 capacity;
    s32 count;
    s32 head;
    f32 phase;
    u8 pad1C[0x30 - 0x1C];
    vu0_q last;
    vu0_q direction;
} Trail;

typedef struct {
    vu0_q way;
    vu0_q direction;
    f32 length;
} Reach;

/* The length of a vector. */
static __inline__ f32 length_of(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* The scalar product of two vectors, in the x lane. */
static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);
    return saved[0];
}

/* Whether a way leads further than a distance (squared) away from an axis. */
static __inline__ s32 is_beside(vu0_q axis, vu0_q way, const Def *def) {
    vu0_q off = vu0_sub_xyz(way, vu0_scale_xyz(axis, dot(axis, way)));

    return vu0_read_x(dot(off, off)) > def->min_point_distance_sq;
}

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Moves a point of the trail. */
static __inline__ void place(Point *p, vu0_q v) {
    p->x = vec_x(v);
    p->y = vec_y(v);
    p->z = vec_z(v);
}

/* The point that is steps behind the one before the newest. */
static __inline__ s32 older(const Trail *trail, s32 steps) {
    s32 last = trail->head + trail->capacity - 1;

    return (last - steps) % trail->capacity;
}

/* The way from one point of the trail to another. */
static __inline__ vu0_q between(const Point *from, const Point *to) {
    vu0_q start = *(const vu0_q *)from;

    return vu0_sub_xyz(*(const vu0_q *)to, start);
}

/* The way from the newest point to the end of the trail, its direction and its length. */
#define MEASURE() \
    way = vu0_sub_xyz(position, *(vu0_q *)head); \
    length = length_of(way); \
    direction = vu0_scale_xyz(way, vu0_float_x(1.0f / length))

/* The flag of a loop, unchanged. */
static __inline__ s32 kept(s32 flag) {
    /* FAKEMATCH: an empty asm. In both loops that walk the trail the disc leaves one issue slot of the changed arm empty,
     * so the addiu behind it stands a place later than its operands allow. This insn fills the slot. It works on the flag
     * because nothing in the arm needs that: sched1 puts it last, so no other register changes. The clobber of $3, which
     * the arm writes again later, gives it the priority to come first in sched2. Copies, casts and tests that leave no
     * code are gone before sched2. */
    __asm__("" : "+r"(flag) : : "$3");
    return flag;
}

/* Updates a trail behind a moving point: shortens it at its old end by speed, by age and by length, adds a point where
 * the way is long or turns, and moves the phase of its texture. */
void trail_update(void *unused, vu0_q position, Trail *trail) {
    Def *def = trail->def;
    Point *head = &trail->points[trail->head];
    vu0_q way, direction;
    f32 length;
    s32 changed, add;
    s32 i, index, newer_index, last;
    Point *point, *newer;
    f32 part;

    MEASURE();
    changed = 0;
    if (def->shrink_speed > 0.0f) {
        f32 step = def->shrink_speed * 0.020000001f;

        if (trail->count == 1) {
            if (step < length) {
                place(head, vu0_add_xyz(*(vu0_q *)head, vu0_scale_xyz(direction, vu0_float_x(step))));
            } else {
                place(head, position);
            }
            changed = 1;
        } else {
            for (i = trail->count - 2; i >= 0 && step > 0.0f; i--) {
                newer_index = (trail->head + trail->capacity - i) % trail->capacity;
                newer = &trail->points[newer_index];
                if (newer->length <= step) {
                    step -= newer->length;
                    trail->count--;
                    newer->length = 0.0f;
                } else {
                    vu0_q along;

                    index = (newer_index + trail->capacity - 1) % trail->capacity;
                    point = &trail->points[index];

                    step += 0.000001f;
                    along = unit_of(vu0_sub_xyz(*(vu0_q *)newer, *(vu0_q *)point));
                    place(point, vu0_add_xyz(*(vu0_q *)point, vu0_scale_xyz(along, vu0_float_x(step))));
                    newer->length -= step;
                    step = 0.0f;
                }
            }
        }
        if (changed) {
            MEASURE();
            changed = 0;
        }
    }
    if (trail->ages != 0 && def->max_age_frames != 0) {
        u8 *age = &trail->ages[trail->head];
        s32 now = *age + 1;

        if (now >= def->max_age_frames) {
            if (now > def->max_age_frames) {
                if (trail->count == 1) {
                    place(head, position);
                    head->length = 0.0f;
                } else {
                    part = (f32)(now - def->max_age_frames) / (f32)now;

                    place(head, vu0_add_xyz(*(vu0_q *)head, vu0_scale_xyz(way, vu0_float_x(part))));
                    head->length *= 1.0f - part;
                }
            }
            trail->ages[trail->head] = def->max_age_frames;
            if (trail->count > 1) {
                trail->count = 1;
                head->length = 0.0f;
            }
            changed = 1;
        } else {
            *age = now;
        }
        if (trail->count > 1) {
            index = trail->head;
            point = head;
            for (i = 0; i < trail->count; i++) {
                newer_index = index;
                newer = point;

                index = older(trail, i);
                point = &trail->points[index];
                now = trail->ages[index] + 1;
                if (now >= def->max_age_frames) {
                    part = (f32)(now - def->max_age_frames) / (f32)(now - trail->ages[newer_index]);

                    place(point, vu0_add_xyz(*(vu0_q *)point, vu0_scale_xyz(vu0_sub_xyz(*(vu0_q *)newer, *(vu0_q *)point),
                                                                            vu0_float_x(part))));
                    point->length = 0.0f;
                    newer->length *= 1.0f - part;
                    trail->ages[index] = def->max_age_frames;
                    last = i;
                    trail->count = last + 1;
                    changed = kept(changed);
                } else {
                    trail->ages[index] = now;
                }
            }
        }
        if (changed) {
            MEASURE();
            changed = 0;
        }
    }
    if (def->f0 > 0.0f) {
        if (length >= def->f0) {
            trail->count = 1;
            place(head, vu0_sub_xyz(position, vu0_scale_xyz(direction, vu0_load_x(def->f0))));
            changed = 1;
        } else {
            if (trail->count > 1) {
                f32 total = length;
                point = head;
                for (i = 0; i < trail->count; i++) {
                    newer = point;
                    if (newer->length <= 0.0f) {
                        last = i;
                        trail->count = last + 1;
                        break;
                    }
                    index = older(trail, i);
                    point = &trail->points[index];
                    total += newer->length;
                    if (total > def->f0) {
                        vu0_q along;
                        f32 over;

                        trail->count = i + 2;
                        changed = kept(changed);
                        along = unit_of(between(point, newer));
                        over = total - def->f0;
                        over += 0.000001f;
                        place(point, vu0_add_xyz(*(vu0_q *)point, vu0_scale_xyz(along, vu0_float_x(over))));
                        point->length = 0.0f;
                        newer->length -= over;
                        break;
                    }
                }
            }
        }
        if (changed) {
            MEASURE();
            changed = 0;
        }
    }
    add = 0;
    if (length > def->f4) {
        add = 1;
    } else if (trail->count == 1) {
        if (length > def->f8) {
            add = 1;
        }
    } else if (length > 0.001f) {
        if (vu0_read_x(dot(trail->direction, direction)) < def->min_direction_dot) {
            add = 1;
        } else {
            s32 beside = 1;

            if (!is_beside(trail->direction, way, def)) {
                beside = 0;
            }
            add = beside;
        }
    }
    if (add) {
        s32 next = (trail->head + 1) % trail->capacity;
        Point *point = &trail->points[next];

        place(point, position);
        point->length = length;
        trail->direction = direction;
        trail->head = next;
        if (trail->ages != 0) {
            trail->ages[next] = 0;
        }
        if (trail->count == trail->capacity) {
            Point *after = &trail->points[(next + 1) % trail->capacity];

            after->length = 0.0f;
        } else {
            s32 count = trail->count + 1;

            if (count > trail->capacity) {
                count = trail->capacity;
            }
            trail->count = count;
        }
    }
    if (def->phase_per_frame != 0.0f) {
        trail->phase += def->phase_per_frame * 1.2f;
    }
    if (def->f25 == 0) {
        trail->phase -= length_of(vu0_sub_xyz(trail->last, position)) * def->phase_per_distance;
    }
    trail->phase -= (f32)(s32)trail->phase;
    trail->last = position;
}
