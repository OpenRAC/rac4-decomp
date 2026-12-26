/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

struct CratePvars;

typedef struct Crate {
    u8 pad00[0x10];
    vu0_q position;
    u8 f20;
    u8 group;
    u8 pad22[0xC];
    s16 f2E;
    u8 f30;
    u8 pad31[0x63];
    u16 f94;
    u8 pad96[0x16];
    struct CratePvars *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x22];
    vu0_q fE0;
    f32 rotation_x;
    f32 rotation_y;
    f32 rotation_z;
} Crate;

typedef struct CratePvars {
    u8 pad00[0x130];
    Crate *crate_above;
    Crate *crate_below;
    u8 pad138[0x4];
    s32 flags;
    f32 f140;
    u8 pad144[0x10];
    s32 spline_index;
    s16 f158;
    s16 f15A;
    u8 pad15C[0x14];
    vu0_q local_position;
    vu0_q local_rotation;
    Crate *platform;
    f32 f194;
} CratePvars;

typedef struct {
    s32 point_count;
    s32 pad04[3];
    struct {
        s32 pad00[3];
        s32 fC;
    } points[1];
} Spline;

typedef struct {
    u8 pad00[0x18];
    Crate *hit_moby;
    u8 pad1C[0x4];
    vu0_q hit_position;
} TraceResult;

extern TraceResult trace_result;
extern Spline *level_splines[];

s32 rand_below(s32);
f32 angle_add(f32, f32);
s32 coll_test_line(vu0_q *, vu0_q *, s32, Crate *, s32);
s32 func_004776D8(Crate *);
s32 moby_pvar_header_word08(Crate *);
void joint_to_local_frame(Crate *, Crate *, vu0_q, f32 *, vu0_q *, vu0_q *);
s32 moby_group_get_first(Crate **, s32, s32, s32);
s32 moby_group_get_next(Crate **, Crate *, s32, s32);

static __inline__ void clear_w(vu0_q *v) {
    *v = vu0_set_w(*v, vu0_w_bits(0));
}

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);

    saved[1] = vu0_sqrt_slot_x(sum, &saved[0]);
    return vec_x(saved[1]);
}

static __inline__ f32 distance(vu0_q a, vu0_q b) {
    return length(vu0_sub_xyz(b, a));
}

/* Settles a crate or its whole group into stacks: finds the ground under each, links it to the
   crate below, passes a moving platform up the stack and updates the route counter for some
   crates. */
/* Settles a crate, or its whole group, into stacks: looks for the ground under each one, links it
   to the crate below and passes a moving ground up the stack. A single crate has no member slot yet
   when it is fixed to the ground; the callee does not read that argument. start, the crate given, is
   used again further down for the vars of the crate below. The
   do { } while (0) round the attach call is there for the registers only. */
void crate_stack_settle(void *first_crate) {
    vu0_q top, bottom;
    Crate *crate = first_crate;
    Crate *member;
    vu0_q up, down;
    Crate *other;
    CratePvars *pvars;
    CratePvars *below_pvars;
    vu0_q *at;
    Spline *route;
    s32 group_index, i, kind;

    pvars = crate->pvars;
    group_index = crate->group;
    *(s32 *)((u8 *)pvars + 0x13C) |= 4;
    if (group_index == 0xFF) {
        if (crate->class_id == 0x1F4 && rand_below(2) != 0 && crate->rotation_x == 0.0f && crate->rotation_y == 0.0f) {
            crate->rotation_z = angle_add(crate->rotation_z, 1.5707964f);
        }
        *(s16 *)((u8 *)pvars + 0x158) = crate->f94;
        *(f32 *)((u8 *)pvars + 0x140) = 1.0f;
        *(s32 *)((u8 *)pvars + 0x13C) |= 1;
        at = &crate->position;
        top = *at;
        bottom = *at;
        top = vu0_add_z(top, vu0_float_x(*(f32 *)((u8 *)pvars + 0x140) * 0.5f));
        bottom = vu0_set_z(bottom, vu0_lit_x(0.1f));
        if (coll_test_line(&top, &bottom, 2, 0, 0) == 0) {
            pvars->crate_below = 0;
            return;
        }
        if (trace_result.hit_moby == 0) {
            crate->position = vu0_copy_z(crate->position, trace_result.hit_position);
            pvars->crate_below = 0;
            return;
        }
        if (func_004776D8(trace_result.hit_moby) != 0)
            return;
        pvars->crate_below = 0;
        *(s32 *)((u8 *)pvars + 0x13C) |= 8;
        if (moby_pvar_header_word08(trace_result.hit_moby) != 0) {
            do {
                if (crate != 0) crate->f2E = 0x7F80;
                joint_to_local_frame(member, trace_result.hit_moby, crate->position, &crate->rotation_x, &pvars->local_position, &pvars->local_rotation);
                pvars->f194 = 0;
            } while (0);
            pvars->platform = trace_result.hit_moby;
        }
        return;
    }

    moby_group_get_first(&crate, group_index, 0, 0);
    while (crate != 0) {
        pvars = crate->pvars;
        if (func_004776D8(crate) != 0) {
            if (crate->class_id == 0x1F4 && rand_below(2) != 0 && crate->rotation_x == 0.0f && crate->rotation_y == 0.0f) {
                crate->rotation_z = angle_add(crate->rotation_z, 1.5707964f);
            }
            *(s16 *)((u8 *)pvars + 0x158) = crate->f94;
            *(f32 *)((u8 *)pvars + 0x140) = 1.0f;
            *(s32 *)((u8 *)pvars + 0x13C) |= 1;
            at = &crate->position;
            top = *at;
            bottom = *at;
            top = vu0_add_z(top, vu0_float_x(*(f32 *)((u8 *)pvars + 0x140) * 0.5f));
            bottom = vu0_set_z(bottom, vu0_lit_x(0.1f));
            if (coll_test_line(&top, &bottom, 2, 0, 0) == 0) {
                pvars->crate_below = 0;
            } else if (trace_result.hit_moby == 0) {
                crate->position = vu0_copy_z(crate->position, trace_result.hit_position);
                pvars->crate_below = 0;
            } else if (func_004776D8(trace_result.hit_moby) == 0 && (u16)(trace_result.hit_moby->class_id - 0x128) >= 2) {
                pvars->crate_below = 0;
                crate->f30 = 0xFF;
                *(s32 *)((u8 *)pvars + 0x13C) |= 8;
            } else if (trace_result.hit_moby->pvars == 0) {
                pvars->crate_below = 0;
            } else if (trace_result.hit_moby->group != crate->group) {
                pvars->crate_below = 0;
            } else if (func_004776D8(trace_result.hit_moby) != 0) {
                pvars->crate_below = trace_result.hit_moby;
                crate->position = trace_result.hit_moby->position;
                crate->position = vu0_add_xyz(crate->position, trace_result.hit_moby->fE0);
                pvars = trace_result.hit_moby->pvars;
                if (func_004776D8(crate) != 0) {
                    pvars->crate_above = crate;
                } else {
                    pvars->crate_above = 0;
                }
            } else {
                pvars->crate_below = 0;
                crate->position = vu0_copy_z(crate->position, trace_result.hit_position);
            }
        }
        moby_group_get_next(&crate, crate, 0, 0);
    }
    moby_group_get_first(&member, group_index, 0, 0);
    while (member != 0) {
        pvars = member->pvars;
        if (func_004776D8(member) != 0 && pvars->crate_below == 0) {
            at = &member->position;
            up = *at;
            down = *at;
            up = vu0_add_z(up, vu0_float_x(*(f32 *)((u8 *)pvars + 0x140) * 0.5f));
            down = vu0_set_z(down, vu0_lit_x(0.1f));
            if (coll_test_line(&up, &down, 2, crate, 0) != 0) {
                if (trace_result.hit_moby != 0 && moby_pvar_header_word08(trace_result.hit_moby) != 0) {
                    if (crate != 0) crate->f2E = 0x7F80;
                    joint_to_local_frame(member, trace_result.hit_moby, member->position, &member->rotation_x, &pvars->local_position, &pvars->local_rotation);
                    pvars->f194 = 0;
                    pvars->platform = trace_result.hit_moby;
                    *(s32 *)((u8 *)pvars + 0x13C) |= 8;
                }
            }
            for (crate = member; crate != 0; crate = pvars->crate_above) {
                pvars = crate->pvars;
                first_crate = pvars->crate_below != 0 ? pvars->crate_below->pvars : 0;
                below_pvars = first_crate;
                if (below_pvars != 0) {
                    if (below_pvars->platform != 0) {
                        crate->f30 = 0xFF;
                        *(s32 *)((u8 *)pvars + 0x13C) |= 8;
                        pvars->local_position = below_pvars->local_position;
                        pvars->local_rotation = below_pvars->local_rotation;
                        pvars->platform = below_pvars->platform;
                        pvars->f194 = below_pvars->f194 + 1.0f;
                    }
                }
                if ((pvars->f15A != 0 || crate->class_id == 0x1F5 || crate->class_id == 0x200) && pvars->crate_above != 0 &&
                    pvars->spline_index != -1) {
                    route = level_splines[pvars->spline_index];
                    if (route->point_count == 0) {
                        pvars->spline_index = -1;
                    } else {
                        kind = route->points[0].fC;
                        if (kind == 1 || kind == 3) {
                            pvars->spline_index = -1;
                        } else if (kind == 0x111) {
                            pvars->spline_index = -1;
                        } else if ((u32)(kind - 0x11) < 0x100) {
                            if (kind - 0x10 >= route->point_count) {
                                pvars->spline_index = -1;
                            } else {
                                route->points[0].fC = kind + 1;
                            }
                        } else {
                            route->points[0].fC = 0x11;
                            for (i = 0; i < level_splines[pvars->spline_index]->point_count; i++) {
                                clear_w((vu0_q *)&level_splines[pvars->spline_index]->points[i]);
                            }
                        }
                    }
                }
            }
        }
        moby_group_get_next(&member, member, 0, 0);
    }

    moby_group_get_first(&crate, group_index, 0, 0);
    while (crate != 0) {
        if (func_004776D8(crate) != 0) {
            moby_group_get_next(&other, crate, 0, 0);
            while (other != 0) {
                if (func_004776D8(other) != 0) {
                    distance(other->position, crate->position);
                }
                moby_group_get_next(&other, other, 0, 0);
            }
        }
        moby_group_get_next(&crate, crate, 0, 0);
    }
}
