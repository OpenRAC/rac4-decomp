/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 left;
    s32 total;
    f32 radius;
    f32 height;
    f32 turn;
    u8 pad14[0x1C - 0x14];
    f32 now_radius;
    f32 now_height;
    f32 now_turn;
    u8 pad28[0x30 - 0x28];
    vu0_q centre;
    f32 f40;
    f32 ease_in;
    f32 ease_out;
} Swing;

typedef struct {
    f32 state[4];
    f32 pull;
    f32 drag;
    f32 limit;
    s16 on;
    u8 pad1E[2];
} PlaceSpring;

typedef struct {
    f32 state[4];
    u8 pad10[0x10];
    f32 pull;
    f32 drag;
    f32 limit;
    s16 on;
} AngleSpring;

typedef struct {
    vu0_q position;
    f32 angle[4];
} Goal;

typedef struct {
    f32 place_spring[3];
    s32 pad0C;
    f32 place_pull;
    f32 place_drag;
    f32 place_limit;
    s16 place_on;
    u8 pad1E[0x30 - 0x1E];
    AngleSpring angle_spring;
    u8 pad60[0x80 - 0x60];
    Goal goal;
    u8 padA0[0xE0 - 0xA0];
    Swing swing;
} CameraVars;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    f32 angle[4];
    u8 pad50[0x70 - 0x50];
    CameraVars *vars;
    u8 pad74[0x84 - 0x74];
    s16 slot;
    u8 pad86[2];
    u8 kind;
    u8 pad89[0x94 - 0x89];
    s32 player;
} Camera;

typedef struct {
    u8 pad00[0x20];
    u8 warp;
} CameraInfo;

typedef struct {
    u8 pad00[0x1C];
    CameraInfo *info;
} CameraSlot;

typedef struct {
    u8 pad000[0x40];
    vu0_q position;
    u8 pad050[0x338 - 0x50];
    f32 f338;
    u8 pad33C[0x470 - 0x33C];
} Player;

extern s32 timer_tick(void *);
extern vu0_q vector_lerp_cosine_eased(vu0_q, vu0_q, f32);
extern void vector_to_angles_between(f32 *, vu0_q *, vu0_q *);
extern f32 angle_sub(f32, f32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern f32 angle_lerp_cosine_eased(f32, f32, f32);
extern f32 cubic_hermite_scalar(f32, f32, f32, f32, f32);
extern void camera_polar_to_position(vu0_q *, f32 *, vu0_q *);
extern void angles_lerp_cosine_eased(f32 *, f32 *, f32 *, f32);
extern vu0_q vector_spring_towards(vu0_q, vu0_q, CameraVars *, f32, f32, f32);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void screen_warp_draw(void *);
extern CameraSlot *level_camera_records;
extern Player camera_player_records[];
extern s32 D_00222AA4;

static __inline__ vu0_q make_row(f32 x, f32 y, f32 z) {
    return vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z));
}

static __inline__ void euler_basis(vu0_q *m, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;
    vu0_q lanes;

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
    m[0] = make_row(cy * cz, cy * sz, -sy);
    m[1] = make_row(cz * sxsy - cx * sz, cx * cz + sxsy * sz, cy * sx);
    m[2] = make_row(cxsy * cz + sx * sz, -cz * sx + cxsy * sz, cx * cy);
}

static __inline__ Player *player_at(s32 slot) {
    return &camera_player_records[slot];
}

typedef struct {
    vu0_q rows[4];
} Matrix;

/* Moves the scripted camera towards its goal: kinds 1 and 4 jump there, 2 blends over a timer, 3 swings round the
 * player and any other follows with springs. Then it builds the camera's basis and asks for the screen warp. */
void camera_scripted_move(Camera *camera) {
    vu0_q basis[4];
    CameraVars *vars = camera->vars;
    CameraInfo *info = level_camera_records[camera->slot].info;
    AngleSpring *spring = &vars->angle_spring;
    Goal *goal = &vars->goal;
    Swing *swing = &vars->swing;

    if (camera->kind == 1 || camera->kind == 4) {
        camera->position = vars->goal.position;
        *(vu0_q *)camera->angle = *(vu0_q *)vars->goal.angle;
    } else if (camera->kind == 2) {
        f32 t, total;

        timer_tick(swing);
        total = swing->total;
        t = (f32)(swing->total - vars->swing.left) / total;
        camera->position = vector_lerp_cosine_eased(camera->position, vars->goal.position, t);
        angles_lerp_cosine_eased(camera->angle, camera->angle, vars->goal.angle, t);
    } else if (camera->kind == 3) {
        if (timer_tick(swing) != 0) {
            camera->position = vars->goal.position;
            *(vu0_q *)camera->angle = *(vu0_q *)vars->goal.angle;
        } else {
            f32 total = swing->total;
            f32 t = (f32)(swing->total - vars->swing.left) / total;
            f32 goal_turn, player_turn;

            vector_to_angles_between(&vars->swing.radius, &goal->position, &player_at(camera->player)->position);
            goal_turn = angle_sub(swing->radius, swing->now_radius);
            player_turn = angle_sub(goal->angle[2], *(f32 *)((u8 *)&camera_player_records[camera->player] - 0x138));
            if ((goal_turn > 0.34906584f && player_turn < -0.34906584f) ||
                (goal_turn < -0.34906584f && player_turn > 0.34906584f)) {
                f32 d = swing->radius - swing->now_radius;

                if ((d < 0.0f && 0.0f < player_turn) || (0.0f < d && player_turn < 0.0f)) {
                    d = -d;
                }
                swing->now_radius += math_lerp_cosine(0.0f, d, t);
            } else {
                swing->now_radius = angle_lerp_cosine_eased(swing->now_radius, swing->radius, t);
            }
            swing->now_turn += (swing->turn - swing->now_turn) * cubic_hermite_scalar(swing->ease_in, 0.0f, 1.0f, swing->ease_out, t);
            swing->now_height = angle_lerp_cosine_eased(swing->now_height, swing->height, t);
            swing->centre = vector_lerp_cosine_eased(swing->centre, *(vu0_q *)((u8 *)camera_player_records + 0x40 + camera->player * 0x470), t);
            camera_polar_to_position(&camera->position, &swing->now_radius, &swing->centre);
            angles_lerp_cosine_eased(camera->angle, camera->angle, goal->angle, t);
        }
    } else {
        if (vars->place_on == 1) {
            camera->position = vector_spring_towards(camera->position, vars->goal.position, vars, vars->place_pull,
                                                 vars->place_drag, vars->place_limit);
        }
        if (spring->on == 1) {
            camera->angle[0] = camera_spring_angle(spring->state, camera->angle[0], goal->angle[0], spring->pull,
                                             spring->drag, spring->limit);
            camera->angle[1] = camera_spring_angle(&vars->angle_spring.state[1], camera->angle[1], goal->angle[1],
                                             spring->pull, spring->drag, spring->limit);
            camera->angle[2] = camera_spring_angle(&vars->angle_spring.state[2], camera->angle[2], goal->angle[2],
                                             spring->pull, spring->drag, spring->limit);
        }
    }
    euler_basis(basis, camera->angle);
    vu0_store_unit(&basis[3]);
    camera->basis[0] = basis[0];
    camera->basis[1] = basis[1];
    camera->basis[2] = basis[2];
    if (info->warp != 0) {
        callback_list_append(&D_00222AA4, screen_warp_draw, 0);
    }
}
