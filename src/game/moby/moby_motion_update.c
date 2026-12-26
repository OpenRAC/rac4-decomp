/* cflags: @divpad -fno-gcse -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[5];
    u8 kind;
} Track;

typedef struct {
    u8 pad00[4];
    Track *f04;
} Sequence;

typedef struct {
    u8 pad00[0x18];
    Sequence *f18;
} Layer;

typedef struct {
    u8 pad00[0x48];
    Layer *layers[1];
} Skeleton;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[4];
    Skeleton *class_data;
    u8 pad28[0x31 - 0x28];
    u8 f31;
    u8 pad32[2];
    u16 flags;
    u8 pad36[0x54 - 0x36];
    u8 layer;
    u8 anim_flags;
    u8 pad56[0xC0 - 0x56];
    vu0_q basis[3];
    f32 angle[2];
    f32 yaw;
    f32 pad;
} Moby;

typedef struct {
    union {
        u64 all;
        struct {
            s32 low;
            s32 high;
        } part;
    } flags;
    u8 pad08[4];
    s32 anim_dirty;
    u8 pad10[0x2C - 0x10];
    f32 f2C;
    u8 pad30[2];
    u8 jump_state;
    u8 action;
    u8 pad34;
    u8 f35;
    u8 pad36[0x5C - 0x36];
    Moby *held;
    u8 pad60[0x70 - 0x60];
    s32 time;
    u8 pad74[0xAC - 0x74];
    f32 flight_max_speed;
    u8 padB0[0xCC - 0xB0];
    f32 landing_speed;
    f32 move_yaw;
    f32 facing_yaw;
    u8 padD8[0xEC - 0xD8];
    s32 ground_check_frame;
    u8 padF0[8];
    f32 liquid_depth;
    u8 padFC[0x104 - 0xFC];
    f32 speed_scale;
    s16 speed_scale_frames;
    u8 pad10A[0x120 - 0x10A];
    vu0_q velocity;
    u8 pad130[0x190 - 0x130];
    vu0_q nav_goal_position;
} Attachment;

extern Attachment *moby_get_motion_vars(Moby *);
extern void moby_update_action(Moby *, Attachment *);
extern void moby_update_jump(Moby *, Attachment *);
extern void moby_motion_find_ground(Moby *, Attachment *, vu0_q *, f32);
extern void moby_update_surface_effects(Moby *);
extern void moby_motion_update_anim(Moby *, Attachment *, Moby *);
extern void moby_stop_action(Moby *, u8, s32);
extern s32 func_00488828(Moby *);
extern vu0_q moby_inverse_rotate_vector(Moby *, vu0_q, const vu0_q *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern void matrix_normalize_columns(vu0_q *);
extern void moby_update_held_moby(Moby *, Attachment *);
extern void *moby_get_nav_path(Moby *);
extern void nav_path_set_start(void *, vu0_q *);
extern void nav_point_locate(vu0_q *, vu0_q *);
extern void nav_path_update(void *, vu0_q *, vu0_q *);
extern s32 game_frame_count;
extern s32 D_00222010[2];

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = make_row(cy * cz, cz * sxsy + cx * sz, -cxsy * cz + sx * sz);
    part->basis[1] = make_row(-cy * sz, cx * cz - sxsy * sz, cz * sx + cxsy * sz);
    part->basis[2] = make_row(sy, -cy * sx, cx * cy);
}

static __inline__ Track *layer_track(Moby *moby) {
    return moby->class_data->layers[moby->layer]->f18->f04;
}

static __inline__ void level_out(f32 *angle) {
    angle[0] = 0.0f;
    angle[1] = 0.0f;
}

static __inline__ vu0_q cross(const vu0_q *a, const vu0_q *b) {
    return vu0_cross_xyz(*b, *a, *b);
}

static __inline__ vu0_q cross_up(const vu0_q *a) {
    vu0_q up[1];

    up[0] = vu0_rotated_axis();
    return vu0_cross_xyz(*a, up[0], *a);
}

/* Runs a moby's movement once per frame: its action, jump, ground check, surface effects,
   animation choice, orientation, carried moby and path. Returns 0 if it has no motion data or
   already ran this frame. */
s32 moby_motion_update(Moby *moby) {
    Attachment *motion = moby_get_motion_vars(moby);

    if (motion == 0) {
        return 0;
    }
    if (motion->time >= game_frame_count) {
        return 0;
    }
    if (motion->action != 0 && !(motion->flags.part.high & 0x100)) {
        moby_update_action(moby, motion);
    }
    if ((motion->flags.part.high & 0x30) && (moby->anim_flags & 2)) {
        motion->anim_dirty = 1;
    }
    if (motion->jump_state != 0 && !(motion->flags.part.high & 0x100)) {
        moby_update_jump(moby, motion);
    }
    if (motion->ground_check_frame < game_frame_count) {
        moby_motion_find_ground(moby, motion, &moby->position, 0.0f);
    }
    if (motion->liquid_depth > 0.0f || motion->landing_speed > 0.0f || (motion->flags.part.high & 0x80000)) {
        moby_update_surface_effects(moby);
    }
    if (motion->anim_dirty != 0 && !(motion->flags.part.high & 0x100) && motion->f35 == 0) {
        s32 kind;
        Track *track;

        moby_motion_update_anim(moby, motion, moby);
        kind = motion->action;
        if (kind != 0 && layer_track(moby)->kind != kind) {
            if (motion->held != 0) {
                track = layer_track(motion->held);
            } else {
                track = layer_track(moby);
            }
            if (track->kind != kind) {
                moby_stop_action(moby, motion->action, 1);
            }
        }
    }
    if (!(motion->flags.part.low & 0x20000)) {
        if (motion->held != 0) {
            moby->yaw = motion->move_yaw;
            motion->held->yaw = motion->facing_yaw;
        } else {
            moby->yaw = motion->facing_yaw;
        }
    }
    if (func_00488828(moby) == 0 && (motion->flags.all & 0x10000040000) == 0x40000 && moby->f31 != 0) {
        vu0_q *basis = moby->basis;
        vu0_q step = moby_inverse_rotate_vector(moby, motion->velocity, 0);

        moby->basis[0] = vector_from_angles(D_00222010, 1.0f, moby->yaw, -(vec_x(step) / motion->flight_max_speed) * motion->f2C);
        moby->basis[1] = cross_up(&moby->basis[0]);
        moby->basis[2] = cross(&moby->basis[0], &moby->basis[1]);
        matrix_normalize_columns(basis);
    } else {
        level_out(moby->angle);
        euler_basis(moby, moby->angle);
    }
    if (moby->flags & 0x8000) {
        moby->basis[1] = vu0_scale_xyz(moby->basis[1], vu0_const_x(0xBF800000));
    }
    if (motion->held != 0) {
        moby_update_held_moby(moby, motion);
    }
    if ((motion->flags.part.low & 8) && (motion->flags.all & 0xC0000000000)) {
        void *path = moby_get_nav_path(moby);

        if (path != 0) {
            nav_path_set_start(path, &moby->position);
            nav_point_locate(&motion->nav_goal_position, &motion->nav_goal_position);
            nav_path_update(path, &moby->position, &motion->nav_goal_position);
        } else {
            motion->flags.part.low &= ~8;
        }
        motion->flags.part.high &= ~0x800;
    }
    if (motion->speed_scale_frames > 0) {
        if (--motion->speed_scale_frames == 0) {
            motion->anim_dirty = 1;
            motion->speed_scale = 1.0f;
        }
    }
    motion->time = game_frame_count;
    motion->flags.part.high &= ~0x100000;
    if (motion->f35 != 0) {
        motion->f35--;
    }
    if (motion->liquid_depth > 0.0f) {
        motion->flags.part.high |= 0x80000;
    } else {
        motion->flags.part.high &= ~0x80000;
    }
    return 1;
}
