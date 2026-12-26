/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 alpha;
    u8 visible;
    s16 range;
} Moby;

/* The scene that runs: its clock and its objects. */
typedef struct {
    u8 pad00[0x74];
    s32 clock;
    u8 pad78[0x1F0 - 0x78];
    Moby *f1F0;
    Moby *f1F4;
    Moby *f1F8;
    u8 pad1FC[0x208 - 0x1FC];
    Moby *f208;
    u8 pad20C[0x21C - 0x20C];
    Moby *f21C;
    Moby *f220;
} ScriptedScene;

extern ScriptedScene scripted_scene;
extern s32 D_002225A0[2];
extern s32 zero_vector[2];
extern vu0_q view_cameras[];

extern s32 explosion_spawn(vu0_q, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern Moby *moby_spawn(s32, s32);
extern void moby_delete(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_break_into_pieces(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32,
    s32, s32, s32);
extern s32 moby_get_random_surface_points(Moby *, vu0_q *, s32, s32);
extern void particle_spawn_growing(vu0_q *, vu0_q *, s32, s32, f32, s32);
extern void *particle_spawn_growing_puff_over_floor(vu0_q *, vu0_q *, s32);
extern void effect_spawn_spark_burst(void *, vu0_q, vu0_q, f32, f32, f32, s32, s32, s32, s32, s32);
extern void scene_fire_joint_shot_l02(Moby *, s32, vu0_q, s32);

/* A vector of its two halves. */
static __inline__ vu0_q join(vu0_q xy, vu0_q zw)
{
    return pcpyld_asm(zw, xy);
}

/* A point two units above another. */
#define ABOVE(point) vu0_add_xyz(join(vu0_xy_const(0, 0), vu0_z_const(0x40000000)), point)

/* The offset of an angle and a length on the ground. */
static __inline__ vu0_q at_angle(f32 angle, f32 length)
{
    f32 pair[2];
    s32 vf15;
    vu0_q lanes;

    lanes = vu0_call_c60(angle, vf15);
    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    return vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0));
}

static __inline__ void set_polar(vu0_q *out, f32 angle, f32 length)
{
    vu0_q level = at_angle(angle, length);

    *out = vu0_set_xyz(*out, level);
}

/* Lets a vector rise by 0.075 a frame. */
static __inline__ void lift(vu0_q *v)
{
    *v = vu0_set_z(*v, vu0_lit_x_once_lo(0.075f));
}

/* The angle on the ground from one place to another. */
static __inline__ f32 angle_xy(vu0_q to, vu0_q from)
{
    return math_atan2(vec_x(to) - vec_x(from), vec_y(to) - vec_y(from));
}

/* Runs the effects of the scene by its clock: shots, three explosions that throw pieces, a cloud of dust that blows
 * away from the camera, smoke from two objects and jets of sparks. The empty loop over points[] is on the disc: it is
 * what is left of a constructor. Only x, y and z of the dust's velocity are set: its w is read before it is set, as on
 * the disc (lqc2 $vf1, 0x340($sp) in the loop). */
void scene_timed_effects_l02(void)
{
    if (scripted_scene.clock == 0x62C) {
        scene_fire_joint_shot_l02(scripted_scene.f208, 0, ABOVE(scripted_scene.f21C->position), 15);
    }
    if (scripted_scene.clock == 0x63B) {
        vu0_q points[40];
        vu0_q velocity;
        vu0_q position;
        Moby *moby;
        s32 i;
        s32 n;

        explosion_spawn(ABOVE(scripted_scene.f21C->position), 1.0f, 1, 25, 20, 0, 20, 45, 2, 0.0f, 0.0f, 2.0f, 1, 1, 1, 0,
            1, 0, 0x80800, 0, 0x88EEF7, 0xEEEEEE, 0x4007FF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F7F7F7F, 0x28EEEEEE,
            0x303030, 0, 0, 0, *(vu0_q *)zero_vector);
        moby = scripted_scene.f21C;
        for (n = 39; n != -1; n--) {
        }
        moby_get_random_surface_points(moby, points, 40, -1);
        for (i = 39; i >= 0; i--) {
            f32 angle = angle_xy(view_cameras[0], moby->position);

            rand_range_signed(1.0f, 2.0f);
            position = points[39 - i];
            set_polar(&velocity, angle_add(angle, rand_range_signed(0.0f, -1.5707964f)), 0.06666667f);
            lift(&velocity);
            particle_spawn_growing_puff_over_floor(&position, &velocity, 225);
        }
    }
    if (scripted_scene.clock == 0x32A) {
        scene_fire_joint_shot_l02(scripted_scene.f220, 0, ABOVE(scripted_scene.f1F0->position), 0);
    }
    if (scripted_scene.clock == 0x334) {
        vu0_q level = vu0_xy_const(0, 0);
        vu0_q place;
        vu0_q velocity;
        Moby *piece;

        place = vu0_add_xyz(join(level, vu0_z_const(0x40000000)), scripted_scene.f1F0->position);
        explosion_spawn(place, 1.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
            0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q
            *)zero_vector);
        piece = moby_spawn(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(level, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DAAAAAB));
        if (piece == NULL) {
            return;
        }
        piece->alpha = 0xFF;
        piece->visible = 1;
        piece->range = 0xFF;
        piece->position = place;
        piece->state = 0;
        moby_break_into_pieces(piece, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f,
            0, 3, 0, 10);
        moby_delete(piece);
    }
    if (scripted_scene.clock == 0x1DB) {
        scene_fire_joint_shot_l02(scripted_scene.f220, 0, ABOVE(scripted_scene.f1F4->position), 45);
    }
    if (scripted_scene.clock == 0x208) {
        vu0_q level = vu0_xy_const(0, 0);
        vu0_q place;
        vu0_q velocity;
        Moby *piece;

        place = vu0_add_xyz(join(level, vu0_z_const(0x40000000)), scripted_scene.f1F4->position);
        explosion_spawn(place, 1.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
            0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q
            *)zero_vector);
        piece = moby_spawn(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(level, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DAAAAAB));
        if (piece == NULL) {
            return;
        }
        piece->alpha = 0xFF;
        piece->visible = 1;
        piece->range = 0xFF;
        piece->position = place;
        piece->state = 0;
        moby_break_into_pieces(piece, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f,
            0, 3, 0, 10);
        moby_delete(piece);
    }
    if (scripted_scene.clock == 0x1B1) {
        scene_fire_joint_shot_l02(scripted_scene.f220, 0, ABOVE(scripted_scene.f1F8->position), 45);
    }
    if (scripted_scene.clock == 0x1D1) {
        vu0_q level = vu0_xy_const(0, 0);
        vu0_q place;
        vu0_q velocity;
        Moby *piece;

        place = vu0_add_xyz(join(level, vu0_z_const(0x40000000)), scripted_scene.f1F8->position);
        explosion_spawn(place, 1.0f, 0, 15, 15, 15, 15, 30, 3, 0.0f, 0.0f, 2.0f, 0, 1, 0, 0, 0, 0, 0x800, 0, 0xF78E38,
            0xF76300, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q
            *)zero_vector);
        piece = moby_spawn(0x2130, 0x80);
        velocity = vu0_scale_xyz(join(level, vu0_z_const(0x3DCCCCCD)), vu0_const_x(0x3DAAAAAB));
        if (piece == NULL) {
            return;
        }
        piece->alpha = 0xFF;
        piece->visible = 1;
        piece->range = 0xFF;
        piece->position = place;
        piece->state = 0;
        moby_break_into_pieces(piece, 0xFF, velocity, 1.0f, 4.0f, 1.0f, 2.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f,
            0, 3, 0, 10);
        moby_delete(piece);
    }
    if (scripted_scene.clock >= 0x404 && scripted_scene.clock < 0x4B0) {
        vu0_q position;
        vu0_q velocity;
        f32 x, y, z;

        moby_joint_world_position(scripted_scene.f220, 0, &position);
        x = rand_range(-0.01f, 0.01f) * 0.016666668f;
        y = rand_range(-0.01f, 0.01f) * 0.016666668f;
        z = rand_range(0.0f, 0.01f) * 0.016666668f;
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 0));
        particle_spawn_growing(&position, &velocity, 0x40404040, 0, 40000.0f, 50);
    }
    if (scripted_scene.clock >= 0x641 && scripted_scene.clock < 0x6CC) {
        vu0_q position;
        vu0_q velocity;
        f32 x, y, z;

        moby_joint_world_position(scripted_scene.f208, 0, &position);
        x = rand_range(-0.01f, 0.01f) * 0.016666668f;
        y = rand_range(-0.01f, 0.01f) * 0.016666668f;
        z = rand_range(0.0f, 0.01f) * 0.016666668f;
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 0));
        particle_spawn_growing(&position, &velocity, 0x40404040, 0, 40000.0f, 50);
    }
    if (scripted_scene.clock >= 0x4B1 && scripted_scene.clock < 0x514) {
        vu0_q position;
        vu0_q velocity;
        f32 x, y, z;

        moby_joint_world_position(scripted_scene.f220, 0, &position);
        position = vu0_add_xyz(join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3D23D70A, 0)), position);
        x = rand_range(0.25f, 0.75f) * 0.016666668f;
        y = rand_range(-0.01f, 0.01f) * 0.016666668f;
        z = rand_range(0.0f, 0.01f) * 0.016666668f;
        velocity = vu0_join(vu0_quad_floats(x, y), vu0_pair_mixed(z, 0));
        particle_spawn_growing(&position, &velocity, 0x40404040, 0, 40000.0f, 50);
    }
    {
        vu0_q position;
        vu0_q velocity;

        moby_joint_world_position(scripted_scene.f1F0, 0, &position);
        position = vu0_add_xyz(join(vu0_pair_const_q(0, 0), vu0_pair_const_q(0x3E19999A, 0)), position);
        velocity = join(vu0_xy_const(0x3CF5C28F, 0), vu0_z_const(0x3CF5C28F));
        if (scripted_scene.clock == 0x343) {
            effect_spawn_spark_burst(D_002225A0, position, vu0_neg_xyz(velocity), 0.05f, 0.016666668f, 0.0f, 10, 15, 30,
                0x40003CFF, 0);
        }
        if (scripted_scene.clock == 0x36C) {
            effect_spawn_spark_burst(D_002225A0, position, velocity, 0.05f, 0.016666668f, 0.0f, 10, 15, 30, 0x40003CFF, 0);
        }
        if (scripted_scene.clock == 0x38E) {
            effect_spawn_spark_burst(D_002225A0, position, vu0_neg_xyz(velocity), 0.05f, 0.0016666668f, 0.0f, 5, 15, 30,
                0x40003CFF, 0);
        }
    }
}
