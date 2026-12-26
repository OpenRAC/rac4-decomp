/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    vu0_q velocity;
    vu0_q spin;
    u8 pad20[0x2C];
    s32 owner;
    u8 *ground_piece;
    u8 f54;
} ThrownPieceVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    Class *class_data;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    s16 f32;
    u16 flags;
    u8 pad36[0x3A];
    f32 scale;
    u8 pad74[0x38];
    ThrownPieceVars *vars;
} Moby;

extern s32 D_00222010[2];
extern Moby *moby_spawn_pal(s32, s32);
extern s32 moby_change_class(Moby *, s32);
extern void moby_set_rgb_packed(Moby *, u32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern vu0_q vector_level_from_angle(void *, f32, f32);
extern s32 rand_below_pal(s32);
extern void func_00474368(Moby *, s32, s32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern f32 hero_find_nearest(const vu0_q *, u8 **);
extern void moby_update_bounds(Moby *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The quaternion of a turn about an axis. */
static __inline__ vu0_q turn_about(vu0_q axis, f32 angle) {
    vu0_q lanes, half;
    s32 vf15;

    lanes = vu0_call_c60(angle * 0.5f, vf15);
    half = vu0_from_quad(lanes);
    return vu0_sub_y_w(vu0_scale_xyz(axis, half), vu0_clear(), half);
}

/* Moves a point up or down. */
static __inline__ void raise(vu0_q *point, f32 z) {
    *point = vu0_add_z(*point, vu0_lit_x(z));
}

/* Throws a small piece out of a point in a random direction, spinning about a random axis, and notes the ground piece it starts over. */
Moby *thrown_piece_spawn(s32 owner, s32 sequence, vu0_q position) {
    Moby *piece = moby_spawn_pal(0x24EA, 0x80);

    if (piece != 0) {
        ThrownPieceVars *vars;
        vu0_q end;
        vu0_q axis;
        f32 speed;
        f32 x, y, z;

        moby_change_class(piece, sequence);
        piece->f30 = 0xFF;
        piece->f32 = 0x40;
        piece->f31 = 1;
        piece->flags = (piece->flags & ~5) | 0x100;
        piece->scale = piece->class_data->scale * 0.5f;
        moby_set_rgb_packed(piece, 0x80181010);
        vars = piece->vars;
        vars->owner = owner;
        speed = rand_range_pal(0.020000001f, 0.060000002f);
        vars->velocity = vector_level_from_angle(D_00222010, speed, rand_angle_pal());
        z = rand_range_pal(0.060000002f, 0.10000001f);
        vars->velocity = vu0_set_z(vars->velocity, vu0_float_x(z));
        piece->position = vu0_add_xyz(position, vu0_resize_at(&vars->velocity, 0.5f));
        x = rand_range_pal(0.0f, 1.0f);
        y = rand_range_pal(0.0f, 1.0f);
        z = rand_range_pal(0.0f, 1.0f);
        axis = unit_of(vu0_pack(vu0_xy_floats(x, y), vu0_z_float(z)));
        vars->spin = turn_about(axis, rand_range_pal(0.06283186f, 0.25132743f));
        vars->f54 = rand_below_pal(2);
        vars->ground_piece = 0;
        end = piece->position;
        raise(&end, -20.0f);
        func_00474368(piece, 0, 0);
        if (coll_test_line(&piece->position, &end, 2, 0, 0) == 0) {
            u8 *ground = 0;

            hero_find_nearest(&piece->position, &ground);
            if (ground != 0) {
                vars->ground_piece = ground;
                func_00474368(piece, 3, 1);
            }
        }
        moby_update_bounds(piece);
    }
    return piece;
}
