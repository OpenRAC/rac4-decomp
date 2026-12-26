#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad000[0x430];
    f32 spring;
    f32 target;
    f32 fov;
    f32 fov_acceleration;
    f32 fov_damping;
    f32 fov_speed_limit;
    u8 mode;
    u8 active;
    s16 frames;
    f32 rate;
    f32 start;
    u8 pad454[0x470 - 0x454];
} Camera;

typedef struct {
    u8 pad00[0x14];
    s32 players;
} Profile;

extern Camera cameras[];
extern Profile online_session_state;
extern f32 camera_fov_tangent[];

extern f32 math_cos(f32);
extern f32 math_sin(f32);
extern f32 math_lerp_cosine(f32, f32, f32);
extern s32 timer_tick_short(s16 *);
extern f32 camera_spring_angle(f32 *, f32, f32, f32, f32, f32);
extern void view_setup_projection(void);

/* Advances a player's field of view transition for one frame and, with one player, updates the projection. */
void camera_update_fov(s32 player)
{
    Camera *camera = &cameras[player];
    f32 halfFov;
    f32 newFov;
    f32 remaining;

    if (camera->active == 1) {
        switch (camera->mode) {
        case 0:
            if (online_session_state.players == 1)
                camera->active = 0;
            camera->fov = camera->target;
            break;
        case 3:
            newFov = camera_spring_angle(&camera->spring, camera->fov, camera->target, camera->fov_acceleration, camera->fov_damping, camera->fov_speed_limit);
            camera->fov = newFov;
            if (fabs_asm(newFov - camera->target) < 0.0001f && online_session_state.players == 1)
                camera->active = 0;
            break;
        case 1:
            if (timer_tick_short(&camera->frames) != 0)
                camera->active = 0;
            remaining = (f32)camera->frames * camera->rate;
            camera->fov = camera->target + (camera->start - camera->target) * remaining;
            break;
        case 2:
            if (timer_tick_short(&camera->frames) != 0)
                camera->active = 0;
            camera->fov = math_lerp_cosine(camera->target, camera->start, (f32)camera->frames * camera->rate);
            break;
        }
        if (online_session_state.players == 1) {
            halfFov = camera->fov * 0.5f;
            camera_fov_tangent[0] = math_sin(halfFov) / math_cos(halfFov);
            view_setup_projection();
        }
    }
}
