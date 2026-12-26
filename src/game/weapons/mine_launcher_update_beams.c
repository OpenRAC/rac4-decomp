/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    u8 f1C;
    u8 f1D;
    u8 f1E;
    u8 f1F;
    u8 pad20[0x30];
    vu0_q f50[3];
    u8 f80[0x20];
    u8 fA0[0x70];
    u8 main_beam_buffers[3][0x80];
    u8 f290[0x80];
    u8 f310[0x80];
    u8 f390[0x80];
    u8 f410[0x80];
} MineLauncherBeamVars;

typedef struct {
    u8 pad0[0xAC];
    MineLauncherBeamVars *vars;
    u8 padB0[0x10];
    vu0_q basis[3];
} Moby;

extern s32 game_frame_count;
extern u8 *D_0022121C;

extern void beam_set_segments(Moby *, u8 *, vu0_q, vu0_q, vu0_q, vu0_q);
extern void beam_start_stray_arc(Moby *, u8 *, vu0_q, u8 *, u8 *);
extern void beam_swing_update(Moby *, vu0_q, u8 *, u8 *, f32);
extern void mine_launcher_draw(Moby *);
extern void callback_list_append(void *, void (*)(Moby *), Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 rand_below(s32);
extern void vector_random_speed(vu0_q *, f32, f32);
extern vu0_q vector_lerp(vu0_q, vu0_q, f32);

static __inline__ vu0_q any_of(const vu0_q *points) {
    return points[rand_below(3)];
}

static __inline__ void add_to(vu0_q *v, const vu0_q *by) {
    *v = vu0_add_xyz(*v, *by);
}

static __inline__ void take_from(vu0_q *v, const vu0_q *by) {
    *v = vu0_sub_xyz(*v, *by);
}

static __inline__ void scale_ptr(vu0_q *v, const vu0_q *by) {
    *v = vu0_scale_xyz(*v, *by);
}

static __inline__ vu0_q difference(const vu0_q *a, const vu0_q *b) {
    vu0_q result = *a;

    take_from(&result, b);
    return result;
}

/* Keeps three crackling beams running between the tips of a moby and a point, and queues them for drawing. */
void mine_launcher_update_beams(Moby *moby, s32 force) {
    MineLauncherBeamVars *vars = moby->vars;
    vu0_q points[6];
    vu0_q target;
    vu0_q offset;
    s32 i;

    /* Two countdowns that do nothing, one for each half of the points; the disc has them too. */
    {
        s32 left = 2;

        do {
            left--;
        } while (left != -1);
    }
    {
        s32 left = 2;

        do {
            left--;
        } while (left != -1);
    }
    moby_joint_world_position(moby, 0, &target);
    moby_joint_world_position(moby, 2, &points[0]);
    moby_joint_world_position(moby, 3, &points[1]);
    moby_joint_world_position(moby, 4, &points[2]);
    if (force || game_frame_count == game_frame_count / 4 * 4) {
        vu0_q place;
        vu0_q ahead;
        vu0_q closer = vu0_const_x(0x3ECCCCCD);

        vector_random_speed(&offset, 0.0f, 0.7f);
        place = moby->basis[0];
        ahead = vu0_const_x(0x3F666666);
        scale_ptr(&place, &ahead);
        add_to(&place, &offset);
        vars->f50[2] = place;
        vector_random_speed(&offset, 0.0f, 0.7f);
        vars->f50[0] = vector_lerp(points[0], points[2], 0.5f);
        place = difference(&vars->f50[0], &points[1]);
        scale_ptr(&place, &closer);
        add_to(&place, &offset);
        vars->f50[0] = place;
        vector_random_speed(&offset, 0.0f, 0.7f);
        vars->f50[1] = vector_lerp(points[1], points[2], 0.5f);
        place = difference(&vars->f50[1], &points[0]);
        scale_ptr(&place, &closer);
        add_to(&place, &offset);
        vars->f50[1] = place;
    }
    for (i = 0; i < 3; i++) {
        vu0_q middle = points[i];

        add_to(&middle, &vars->f50[i]);
        points[i + 3] = middle;
        beam_set_segments(moby, vars->main_beam_buffers[i], points[i], target, points[i + 3], target);
    }
    beam_start_stray_arc(moby, vars->f290, any_of(points), &vars->f1C, &vars->f1E);
    beam_start_stray_arc(moby, vars->f310, any_of(points), &vars->f1D, &vars->f1F);
    beam_swing_update(moby, any_of(points), vars->f80, vars->f390, 0.03f);
    beam_swing_update(moby, any_of(points), vars->fA0, vars->f410, 0.07f);
    callback_list_append(&D_0022121C, mine_launcher_draw, moby);
}
