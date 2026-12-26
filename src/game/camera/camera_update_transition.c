/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 is_active;
    u8 mode;
    u8 pad3[0xD];
    u8 straight[0x60];
    u8 orbit[0x70];
} CameraTransition;

typedef struct {
    u128 position;
    u8 pad10[0x2A0];
    CameraTransition transition;
    u128 f390;
    u128 f3A0;
    u128 f3B0;
    u8 pad3C0[0xB0];
} PlayerCamera;

typedef struct {
    u128 q0;
    u128 q10;
    u128 q20;
    u128 position;
    u8 pad40[0x54];
    s32 player_index;
} Camera;

extern PlayerCamera cameras[];
extern s32 camera_update_blend(Camera *, void *);
extern s32 camera_update_orbit_blend(Camera *, void *);

/* Runs the straight or the orbiting camera transition for a player; when it finishes, copies the
   target camera's axes and position into the player's camera and ends the transition. */
void camera_update_transition(Camera *target_camera) {
    CameraTransition *transition = &cameras[target_camera->player_index].transition;
    s32 done;

    if (transition->mode == 0) {
        done = camera_update_blend(target_camera, transition->straight);
    } else {
        done = camera_update_orbit_blend(target_camera, transition->orbit);
    }
    if (done != 0) {
        PlayerCamera *camera = &cameras[target_camera->player_index];
        camera->f390 = target_camera->q0;
        camera->f3A0 = target_camera->q10;
        camera->f3B0 = target_camera->q20;
        camera->position = target_camera->position;
        transition->is_active = 0;
        transition->mode = 0;
    }
}
