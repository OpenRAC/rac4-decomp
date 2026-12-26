/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf14 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct Vars {
    s32 saved_mode_bits;
    s32 f4;
    s32 f8;
    s32 extra_count;
    s32 bone_total;
    f32 total_volume;
    f32 radius;
    f32 height;
    s32 bone_count;
    f32 volume;
    f32 own_radius;
    f32 own_height;
    s32 kept_count;
    u8 flags;
    u8 p35[3];
    struct Moby *extras[2];
    s32 extra_mode_bits[2];
    s32 f48[2];
    s32 extra_bone_counts[2];
    f32 extra_volumes[2];
    f32 extra_radii[2];
    f32 extra_heights[2];
    u8 p70[0x130 - 0x70];
    vu0_q bone_volumes[1];
} Vars;

typedef struct Moby {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[3];
    u8 alpha;
    u8 p24[0x30 - 0x24];
    u8 f30;
    u8 f31;
    u8 p32[2];
    u16 mode_flags;
    u8 p36[0xAC - 0x36];
    Vars *pvars;
    u8 pB0[8];
    struct Moby *parent;
    s16 class_id;
    u8 pBE[2];
    vu0_q basis[3];
    vu0_q fF0;
} Moby;

typedef struct Health { u8 p0[0x14]; f32 f14; } Health;
typedef union Point { vu0_q q; struct { f32 x, y, z, w; } f; } Point;
typedef struct Shape { Point a; Point b; } Shape;
typedef struct Part { f32 total; f32 first; f32 second; f32 middle; } Part;
typedef struct Group { Moby *mobys[4]; } Group;

extern Group *moby_get_linked_moby_vars(Moby *);
extern s32 moby_collect_volumes(void *, s32);
extern Moby *moby_spawn(s32, s32);
extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void moby_set_state(Moby *, s32, s32);
extern s32 moby_get_rgb_packed(s32);
extern Health *moby_get_damage_vars(Moby *);
extern s32 sound_play_moby(s32, s32, Moby *);
extern s32 sound_play_class_on_moby(s32, s32, Moby *, s32);

/* Packs three floats into a matrix row. */
static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

/* Sets the axes of a moby from its three angles. */
static __inline__ void set_rows(Moby *moby, const f32 *angle) {
    f32 sc[2];
    vu0_q lanes;
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    lanes = vu0_call_c60(angle[0], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sx = sc[0];
    cx = sc[1];
    lanes = vu0_call_c60(angle[1], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sy = sc[0];
    cy = sc[1];
    lanes = vu0_call_c60(angle[2], vf15);
    sc[0] = vec_x(lanes);
    sc[1] = vec_x(__builtin_prot3w(lanes));
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    moby->basis[0] = make_row(cy * cz, cy * sz, -sy);
    moby->basis[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    moby->basis[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

/* Returns the length of the x, y and z parts of a vector. */
static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_reduce_xyz(vu0_mul(v, v), vu0_ones()), saved));
}

/* Returns the distance between two points. */
static __inline__ f32 distance(vu0_q b, vu0_q a) {
    return length_xyz(vu0_sub_xyz(a, b));
}

/* The volume of a round body: its height (scaled by the caller) times the square of its radius. */
static __inline__ f32 volume_of(f32 height, f32 r) {
    return height * r * r;
}

/* Returns the squared length of the x and y parts of a vector. */
static __inline__ f32 square_xy(vu0_q v) {
    vu0_q sum[1];
    sum[0] = vu0_sum_xy(vu0_mul(v, v));
    return vu0_read_x(sum[0]);
}

/* Stores a minus b in x, y and z. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

/* How far the sphere at p reaches from the centre: sideways (squared) and upwards. */
static __inline__ void extent(f32 *far, f32 *up, const vu0_q *p, const vu0_q *center, f32 r) {
    vu0_q away;

    sub_to(&away, p, center);
    *far = square_xy(away) + r * r;
    *up = fabs_asm(vu0_load_f((const f32 *)p + 2) - vec_z(*center)) + r;
}

/* Raises the value at p to the given value when that is greater. */
static __inline__ void raise(f32 *p, f32 value) {
    *p = *p < value ? value : *p;
}

/* Puts a moby at a position with the given angles and rebuilds its axes. */
static __inline__ void place(Moby *moby, const vu0_q *position, const vu0_q *angle) {
    moby->position = *position;
    moby->fF0 = *angle;
    set_rows(moby, (f32 *)&moby->fF0);
}

/* Makes the effect moby 0x1E29 for a moby and up to two more: gathers their collision spheres and capsules with
 * volumes, radius and height, and hides or moves the moby; returns 1 when the effect was made. The radius and height of
 * either extra moby go to the second place of their tables (slot stays 1), as on the disc. */
s32 bone_effect_spawn(Moby *moby, const vu0_q *position, const vu0_q *angle, Moby **targets, s32 count, s32 hidden) {
    s32 extra_bone_counts[2];
    f32 extra_volumes[2];
    Part parts[64];
    f32 extra_radii[2];
    f32 extra_heights[2];
    Moby *extras[2];
    s32 i;
    s32 own_bone_count;
    s32 slot;
    s32 turn;
    s32 bone_total;
    s32 bone_count;
    Shape *shape;
    f32 total;
    f32 width;
    f32 height;
    f32 volume;

    for (i = 0; i < count; i++) {
        if (targets[i] != 0) {
            extras[i] = targets[i];
        } else {
            count = i;
            break;
        }
    }
    if (count < 2) {
        Group *more = moby_get_linked_moby_vars(moby);

        if (more != 0) {
            s32 j;

            for (j = 0; j < 4; j++) {
                if (more->mobys[j] != 0) {
                    extras[count++] = more->mobys[j];
                    if (count == 2) {
                        break;
                    }
                }
            }
        }
    }
    own_bone_count = 0;
    volume = 0.0f;
    width = 0.1f;
    height = 0.1f;
    for (i = 0; i < 2; i++) {
        extra_bone_counts[i] = 0;
        extra_volumes[i] = 0.0f;
        extra_radii[i] = 0.1f;
        extra_heights[i] = 0.1f;
    }
    bone_count = moby_collect_volumes(moby, 0x70000000);
    bone_total = 0;
    total = 0.0f;
    shape = (Shape *)0x70000000;
    slot = 1;
    if ((u32)(bone_count - 1) < 64) {
        for (turn = 0;; turn++) {
            s32 k;
            s32 next = bone_total + bone_count;
            s32 again = turn < count;
            f32 sum = 0.0f;
            f32 wide = 0.1f * 0.1f;
            f32 high = 0.1f;

            for (k = 0; k < bone_count; k++) {
                f32 r;
                f32 s;
                f32 far;
                const vu0_q *a = &shape[k].a.q;
                const vu0_q *b = &shape[k].b.q;
                f32 up;

                *(s32 *)&parts[bone_total + k].total = 0;
                s = vu0_lane_w(*b);
                r = vu0_lane_w(*a);
                if (s == parts[bone_total + k].total) {
                    vu0_q center = moby->position;

                    parts[bone_total + k].first = volume_of(r * 4.18878f, r);
                    parts[bone_total + k].total = parts[bone_total + k].first + parts[bone_total + k].total;
                    extent(&far, &up, a, &center, r);
                    raise(&wide, far);
                    raise(&high, up);
                } else {
                    f32 middle = (r + s) * 0.5f;
                    vu0_q center;

                    parts[bone_total + k].first = volume_of(r * 2.0944057f, r);
                    parts[bone_total + k].total = parts[bone_total + k].first + parts[bone_total + k].total;
                    parts[bone_total + k].second = volume_of(s * 2.0944057f, s);
                    parts[bone_total + k].total += parts[bone_total + k].second;
                    parts[bone_total + k].middle = volume_of(distance(*b, *a) * 3.1415927f, middle);
                    parts[bone_total + k].total += parts[bone_total + k].middle;
                    center = moby->position;
                    extent(&far, &up, a, &center, r);
                    raise(&wide, far);
                    raise(&high, up);
                    extent(&far, &up, b, &center, s);
                    raise(&wide, far);
                    raise(&high, up);
                }
                sum += parts[bone_total + k].total;
            }
            if (turn != 0) {
                extra_bone_counts[turn - 1] = bone_count;
                extra_volumes[turn - 1] = sum;
                extra_radii[slot] = sqrt_asm(wide);
                extra_heights[slot] = high;
            } else {
                own_bone_count = bone_count;
                width = sqrt_asm(wide);
                height = high;
                volume = sum;
            }
            bone_total = next;
            total += sum;
            if (!again) {
                break;
            }
            shape = (Shape *)0x70000000;
            bone_count = moby_collect_volumes(extras[turn], (s32)shape);
            if ((u32)(bone_count - 1) >= 64) {
                bone_count = 0;
            } else if (bone_count + bone_total > 64) {
                bone_count = 64 - bone_total;
            }
            extra_bone_counts[turn] = bone_count;
        }
    }
    {
        Moby *effect = moby_spawn(0x1E29, bone_total * sizeof(Part) + 0x130);

        if (effect != 0) {
            Vars *vars = effect->pvars;

            fill_words(vars, 0, 0x140);
            vars->flags = hidden;
            vars->f8 = 0;
            moby_set_state(effect, 1, -1);
            effect->f30 = 0xFF;
            effect->f31 = 0;
            effect->mode_flags |= 1;
            effect->parent = moby;
            if (vars->flags != 0) {
                effect->position = moby->position;
                moby->alpha = 0x80;
            } else {
                effect->position = *position;
                if (moby->class_id != 0x205C) {
                    place(moby, position, angle);
                }
                moby->alpha = 0;
            }
            vars->saved_mode_bits = moby->mode_flags;
            vars->f4 = moby_get_rgb_packed((s32)moby);
            count = count < 3 ? count : 2;
            if (bone_total != 0) {
                vars->radius = width;
                vars->height = height;
            } else {
                Health *health = moby_get_damage_vars(moby);

                if (health != 0) {
                    vars->radius = health->f14 * 1.25f;
                    vars->height = health->f14 * 1.5f;
                } else {
                    vars->height = vars->radius = 0.5f;
                }
            }
            vars->bone_total = bone_total;
            vars->total_volume = total;
            copy_aligned(vars->bone_volumes, parts, bone_total * sizeof(Part));
            vars->bone_count = own_bone_count;
            vars->volume = volume;
            vars->own_radius = width;
            vars->own_height = height;
            vars->extra_count = count;
            for (i = 0; i < count; i++) {
                Moby *other = extras[i];

                vars->extras[i] = other;
                vars->extra_mode_bits[i] = other->mode_flags;
                vars->f48[i] = moby_get_rgb_packed((s32)other);
                vars->extra_bone_counts[i] = extra_bone_counts[i];
                vars->extra_volumes[i] = extra_volumes[i];
                vars->extra_radii[i] = extra_radii[i];
                vars->extra_heights[i] = extra_heights[i];
                if (vars->extra_bone_counts[i] != 0) {
                    raise(&vars->radius, extra_radii[i]);
                    raise(&vars->height, extra_heights[i]);
                }
                if (vars->flags != 0) {
                    other->alpha = 0x80;
                } else {
                    other->alpha = 0;
                }
            }
            vars->kept_count = 0;
            sound_play_moby(0, 0, effect);
            return 1;
        }
    }
    if (hidden != 0) {
        moby->alpha = 0;
    } else {
        place(moby, position, angle);
        moby->mode_flags &= ~1;
        moby->f31 = 1;
    }
    sound_play_class_on_moby(0, 0, moby, 0x1E29);
    return 0;
}
