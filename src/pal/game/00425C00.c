/* cflags: @divpad -mvu0-use-vf0-vf9 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* One textured square as `gfx_draw_textured_quad` takes it: corners, colours, places in the texture and the four
 * registers of the GS that are set in front of it. */
typedef struct {
    vu0_q corner[4];
    u32 color[4];
    f32 uv[4][2];
    u64 registers[4];
} Quad;

/* The two joints of the pack that a flame stands between. */
typedef struct {
    s32 joint[2];
} Joints;

/* What a flame keeps: f04 picks one of the two nozzles, f20 is the size of the cone of 196 points and
 * f2C the size of the two glowing squares. */
typedef struct {
    u8 pad00[4];
    s32 nozzle;
    u8 pad08[0x20 - 8];
    f32 cone_size;
    u8 pad24[0x2C - 0x24];
    f32 glow_square_size;
} ThrusterFlameVars;

/* An object of the game: its place, what its class keeps, its class and its axes. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    ThrusterFlameVars *vars;
    u8 padB0[0xBC - 0xB0];
    s16 classId;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
} Moby;

/* The player: fA0 is his place, f270 an axis of the camera, f19B0 the angle he looks at and f23E0 the pack on his
 * back. */
typedef struct {
    u8 pad00[0xA0];
    vu0_q position;
    u8 padB0[0x270 - 0xB0];
    vu0_q down;
    u8 pad280[0x19B0 - 0x280];
    f32 camera_heading;
    u8 pad19B4[0x23E0 - 0x19B4];
    Moby *f23E0;
} Player;

/* A point as `vu1_add_vertex_streams_packet` reads it. */
typedef struct {
    f32 x, y, z;
} Vertex;

/* `texture_cache_get_tex0` makes the word of a setting, `gs_set_register_cached_pal` sends one to the GS, `gfx_draw_textured_quad` draws a square and
 * `vu1_add_vertex_streams_packet` the points of the cone. */
extern u64 texture_cache_get_tex0(s32, s32);
extern void vu1_sprite_program_setup(void);
extern void vu1_add_vertex_streams_packet(s32, void *, void *, void *, s32);
extern void gfx_draw_textured_quad(void *, Quad *, vu0_q *, s32);
extern void gs_set_register_cached_pal(void *, s32, u64, s32);
extern f32 angle_add_pal(f32, f32);
extern void moby_joint_world_positions(Moby *, s32, Joints *, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern s32 func_00526388(Player *);
extern Player *D_0021EE38;
extern vu0_q thruster_cone_mesh_positions[], thruster_first_square_mesh[], thruster_second_square_mesh[];

/* The points of the cone and the corners of the two squares. */
vu0_q *thruster_flame_cone_vertices = thruster_cone_mesh_positions;
vu0_q *thruster_flame_first_square_corners = thruster_first_square_mesh;
vu0_q *thruster_flame_second_square_corners = thruster_second_square_mesh;

/* The places of the nozzles while the player state is 2: how far behind, how far up and how far to the side
 * of the player, and the length of the flame. */
f32 thruster_flame_back_offset = 0.25f;
f32 thruster_flame_height_offset = 0.25f;
f32 thruster_flame_side_offset = 0.25f;
f32 thruster_flame_end_spacing = 0.11f;

/* The joints of the two nozzles. */
extern Joints D_0021E770[];
extern Joints D_0021E778[];
extern s32 D_00221370[2];

/* The camera, and the points, colours and places in the texture of the cone. */
extern Vertex thruster_flame_cone_positions[];
extern vu0_q camera_position[];
extern f32 thruster_cone_mesh_uvs[][2];
extern u32 thruster_cone_mesh_colors[];
extern f32 thruster_square_uvs[][2];

/* The way from b to a. */
static __inline__ void sub_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_sub_xyz(*a, *b);
}

static __inline__ vu0_q apart(vu0_q a, vu0_q b) {
    vu0_q r;

    sub_to(&r, &a, &b);
    return r;
}

/* The sum of two vectors. */
static __inline__ void add_to(vu0_q *out, const vu0_q *a, const vu0_q *b) {
    *out = vu0_add_xyz(*a, *b);
}

static __inline__ vu0_q added(vu0_q a, vu0_q b) {
    vu0_q r;

    add_to(&r, &a, &b);
    return r;
}

/* A little of an axis, backwards. The line of the constant orders the spill slots (GCSE hashes it), so it stands up here. */
static __inline__ vu0_q shortened(vu0_q axis) {
    return vu0_scale_xyz(axis, vu0_const_x(0xBE051EB8));
}

/* The axes and the origin of a new coordinate system. */
static __inline__ void unit_matrix(vu0_q *matrix) {
    vu0_q w = vu0_unit_r();
    vu0_q z = vu0_rotate_lanes(w);
    vu0_q y = vu0_rotate_lanes(z);
    vu0_q x = vu0_rotate_lanes(y);

    matrix[3] = w; matrix[2] = z; matrix[1] = y; matrix[0] = x;
}

/* A flat vector of a length at an angle. */
static __inline__ vu0_q at_angle(vu0_q v, f32 angle, f32 length) {
    f32 sc[2];
    s32 vf15;
    vu0_q q = vu0_call_c60(angle, vf15);

    sc[0] = vec_x(q);
    sc[1] = vec_x(__builtin_prot3w(q));
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(sc[1] * length, sc[0] * length), vu0_pair_const_q(0, 0)));
}

/* A vector turned and moved by a matrix. */
static __inline__ void turn_to(vu0_q *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    *out = r[0];
}

/* A point moved down. */
static __inline__ void lower(vu0_q *v, f32 z) {
    *v = vu0_sub_z(*v, vu0_float_x(z));
}

/* The three axes of a matrix. */
static __inline__ void copy_rows(vu0_q *out, const vu0_q *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
}

/* The places of two joints. */
static __inline__ void joint_points(Moby *moby, const Joints *list, vu0_q *points) {
    Joints joints = *list;

    moby_joint_world_positions(moby, 2, &joints, points);
}

/* A point of the cone, turned and moved by a matrix. */
static __inline__ void turn_vertex(Vertex *out, vu0_q v, const vu0_q *m) {
    vu0_q r[1];

    r[0] = vu0_turn4(v, m);
    vec_unpack((f32 *)out, r[0]);
}

/* Draws the flame of a thruster of the player's pack (class 0x260 or 0x96C). It takes the places of the two ends of the
 * flame, from two joints of the pack or, in state 2, from the angle of the player, and makes the axes of the moby from
 * them. Then it draws two squares across the flame, one square that faces the camera, and the cone, whose texture
 * moves on by 0.025 a frame.
 * Read before they are set, as on the disc: glow[3] and the last row of matrix (the camera square and the place of the
 * moby use what is left in those slots), and back and offset, of which only the w is left. */
void thruster_flame_draw(Moby *moby) {
    Quad quad;
    vu0_q matrix[4];
    vu0_q points[2];
    vu0_q front, side, forward, back, offset, up, right;
    Moby *pack;
    ThrusterFlameVars *flame;
    s32 left, i, acc, two;
    vu0_q w;

    /* Two constructors that do nothing: the corners of the square and the two points. */
    for (left = 3; left != -1; left--) {
    }
    flame = moby->vars;
    for (left = 1; left != -1; left--) {
    }

    two = 2;
    pack = D_0021EE38->f23E0;
    if (pack == 0) {
        return;
    }
    if (pack->classId != 0x260 && pack->classId != 0x96C) {
        return;
    }
    quad.registers[2] = 0xFF9000000260UL;
    quad.registers[3] = 0x8000000048UL;
    quad.registers[0] = 0;

    if (func_00526388(D_0021EE38) == 2) {
        offset = at_angle(offset, angle_add_pal(D_0021EE38->camera_heading, flame->nozzle ? 1.5707964f : -1.5707964f), thruster_flame_side_offset);
        back = at_angle(back, angle_add_pal(D_0021EE38->camera_heading, 3.1415927f), thruster_flame_back_offset);
        back = added(back, D_0021EE38->position);
        back = added(back, offset);
        back = vu0_add_z(back, vu0_load_x(thruster_flame_height_offset));
        points[0] = points[1] = back;
        points[1] = vu0_add_z(points[1], vu0_load_x(thruster_flame_end_spacing));
    } else if (flame->nozzle != 0) {
        joint_points(pack, D_0021E770, points);
    } else {
        joint_points(pack, D_0021E778, points);
    }
    {
        vu0_q lanes = vu0_pair_const_q(0, 0x3F800000);

        up = vu0_join(lanes, vu0_pair_const_q(0, 0));
    }
    front = apart(points[0], points[1]);
    vu0_normalize(&front);
    front = vu0_set_w(front, vu0_w_bits(0));
    side = vu0_cross_xyz(up, front, up);
    vu0_normalize(&side);
    w = vu0_w_bits(0);

    /* FAKEMATCH: the next two stores repeat the one of front further down. All three put the same value in the same place, so
     * reload_cse_regs drops two of them and no code is left. Until then they are three memory instructions, and the first
     * scheduler takes one of those a cycle: the later stores of the rows and the copies in moby->basis start two cycles
     * later, as on the disc, and that gives the first matrix product below its order and its registers. */
    matrix[2] = front;
    side = vu0_set_w(side, w);
    matrix[2] = front;
    matrix[0] = side;
    matrix[1] = vu0_set_w(vu0_cross_xyz(front, side, front), w);
    matrix[2] = front;
    ((f32 *)points)[0] = 1.0f;

    /* matrix[3] is read before it is set, as on the disc. */
    copy_rows(moby->basis, matrix);
    moby->position = matrix[3];
    {
        vu0_q view[4];
        vu0_q local[4];
        vu0_q glow[4];
        vu0_q place;
        s32 j;

        unit_matrix(local);
        {
            u64 lanes = vu0_pair_const(0, 0);

            local[3] = vu0_join(lanes, vu0_pair_const_q(0xBD99999A, 0x3F800000));
        }
        view[0] = vu0_turn4_row(local[0], matrix[0], matrix[1], matrix[2], matrix[3], acc);
        view[1] = vu0_turn4_row(local[1], matrix[0], matrix[1], matrix[2], matrix[3], acc);
        view[2] = vu0_turn4_row(local[2], matrix[0], matrix[1], matrix[2], matrix[3], acc);
        view[3] = vu0_turn4_row(local[3], matrix[0], matrix[1], matrix[2], matrix[3], acc);

        quad.registers[1] = texture_cache_get_tex0(12, 1);

        /* The first square across the flame. */
        for (i = 0; i < 4; i++) {
            quad.color[i] = 0x80808080;
            if (i == 0 || i == two) {
                quad.corner[i] = vu0_scale_xyz(thruster_flame_first_square_corners[i], vu0_load_x(flame->glow_square_size));
            } else {
                quad.corner[i] = vu0_scale_xyz(thruster_flame_first_square_corners[i], vu0_load_x(flame->glow_square_size));
                lower(&quad.corner[i], rand_range_pal(0.0f, 0.1f));
            }
            quad.uv[i][0] = thruster_square_uvs[i][0];
            quad.uv[i][1] = thruster_square_uvs[i][1];
        }
        gfx_draw_textured_quad(D_00221370, &quad, view, 0);

        /* The second one. */
        for (i = 0; i < 4; i++) {
            if (i == 0 || i == 2) {
                quad.corner[i] = vu0_scale_xyz(thruster_flame_second_square_corners[i], vu0_load_x(flame->glow_square_size));
            } else {
                quad.corner[i] = vu0_scale_xyz(thruster_flame_second_square_corners[i], vu0_load_x(flame->glow_square_size));
                lower(&quad.corner[i], rand_range_pal(0.0f, 0.1f));
            }
        }
        gfx_draw_textured_quad(D_00221370, &quad, view, 0);

        quad.registers[1] = texture_cache_get_tex0(11, 1);
        place = vu0_add_xyz(shortened(matrix[2]), matrix[3]);
        forward = apart(camera_position[0], glow[3]);
        vu0_normalize(&forward);

        right = vu0_cross_xyz(forward, D_0021EE38->down, forward);
        right = vu0_resize_at_slot(&right, -1.0f);
        up = vu0_cross_xyz(right, forward, right);

        /* The square that faces the camera, a tenth of the size: its axes and its place. */
        glow[0] = forward;
        glow[1] = right;
        glow[2] = up;
        glow[3] = place;

        quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x7F2020FF;

        for (j = 0; j < 4; j++) {
            quad.corner[j] = vu0_scale_xyz(thruster_flame_first_square_corners[j], vu0_const_x(0x3DCCCCCD));
            turn_to(&quad.corner[j], quad.corner[j], glow);
        }
        gfx_draw_textured_quad(D_00221370, &quad, 0, 0);
        gs_set_register_cached_pal(D_00221370, 6, texture_cache_get_tex0(13, 1), 0);
        gs_set_register_cached_pal(D_00221370, 0x42, quad.registers[3], 0);
        gs_set_register_cached_pal(D_00221370, 8, 0, 0);
        gs_set_register_cached_pal(D_00221370, 0x14, 0xFF9000000260UL, 0);
        gs_set_register_cached_pal(D_00221370, 0x4A, 0, 0);
        vu1_sprite_program_setup();

        /* The cone. */
        for (i = 0; i < 196; i++) {
            turn_vertex(&thruster_flame_cone_positions[i], vu0_scale_xyz(thruster_flame_cone_vertices[i], vu0_load_x(flame->cone_size)), matrix);

            thruster_cone_mesh_uvs[i][1] -= 0.025f;
            if (thruster_cone_mesh_uvs[i][1] < -7.0f) {
                thruster_cone_mesh_uvs[i][1] += 7.0f;
            }
        }
        vu1_add_vertex_streams_packet(0x94, thruster_flame_cone_positions, thruster_cone_mesh_colors, thruster_cone_mesh_uvs, 1);
        vu1_add_vertex_streams_packet(0x32, &thruster_flame_cone_positions[0x92], &thruster_cone_mesh_colors[0x92], &thruster_cone_mesh_uvs[0x92], 1);
    }
}
