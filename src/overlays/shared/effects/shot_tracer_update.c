/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x20];
    vu0_q velocity;
    u8 p30[0x38 - 0x30];
    s32 frames_left;
    u8 p3C[0x50 - 0x3C];
    vu0_q tail_position;
} Vars;

typedef struct {
    u8 p0[0x10];
    vu0_q pos;
    u8 state;
    u8 p21[0xAC - 0x21];
    Vars *vars;
} Obj;

extern vu0_q gravity_get_direction(vu0_q, s32);
extern s32 timer_tick(s32 *);
extern void moby_delete(void *);
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern s32 rand_below(s32);
extern u8 *particle_spawn_falling_flame(vu0_q *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void callback_list_append(void *, void (*)(void *), void *);
extern void shot_tracer_draw(void *);
f32 shot_tracer_near_distance = 40.0f;
f32 shot_tracer_middle_distance = 80.0f;
f32 D_00220FB8 = 120.0f;
extern s32 D_00222B50;
extern s32 draw_callbacks;
typedef struct { u8 p0[0xD4]; u8 *xD4; } Tbl;
extern Tbl particle_texture_table;

static inline s32 outsideBounds(vu0_q v)
{
    return vec_x(v) < 2.0f || vec_x(v) > 1021.0f ||
        vec_y(v) < 2.0f || vec_y(v) > 1021.0f ||
        vec_z(v) < 2.0f || vec_z(v) > 1021.0f;
}

/* Updates a shot tracer: moves it, removes it when its timer ends, spawns flashes near the camera and queues its draw. */
void shot_tracer_update(Obj *tracer)
{
    Vars *vars = tracer->vars;
    vu0_q *pos = &tracer->pos;
    f32 dist[4];
    u8 *flash;
    s32 spin;
    u8 outside;

    gravity_get_direction(tracer->pos, 1);
    if (tracer->state == 0) {
        vars->tail_position = vu0_add_xyz(vars->tail_position, vars->velocity);
        if (timer_tick(&vars->frames_left)) {
            moby_delete(tracer);
            return;
        }
        if (camera_test_sphere(vu0_set_w(*pos, vu0_w_const(0x3F00)), D_00220FB8, dist) > 0) {
            if (dist[0] < shot_tracer_near_distance * shot_tracer_near_distance) {
                spin = rand_below(0xFF);
                flash = particle_spawn_falling_flame(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *particle_texture_table.xD4;
                }
                spin = (spin + 0x80) % 0xFF;
                flash = particle_spawn_falling_flame(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *particle_texture_table.xD4;
                }
            } else if (dist[0] < shot_tracer_middle_distance * shot_tracer_middle_distance) {
                spin = rand_below(0xFF);
                flash = particle_spawn_falling_flame(&tracer->pos, &D_00222B50, 2, 0x202080, spin, 0x40, 0x10, 420000.0f, 420000.0f, 0.0f, 0);
                if (flash != NULL) {
                    flash[2] = *particle_texture_table.xD4;
                }
            }
            callback_list_append(&draw_callbacks, shot_tracer_draw, tracer);
        }
    }
    outside = outsideBounds(tracer->pos);
    if (outside) {
        moby_delete(tracer);
    }
}
