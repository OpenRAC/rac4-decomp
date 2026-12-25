/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s16 f0;
    u8 f2;
    u8 pad3[0xD];
    u8 f10[0x60];
    u8 f70[0x70];
} Type3;

typedef struct {
    u128 q0;
    u8 pad10[0x2A0];
    Type3 f2B0;
    u128 f390;
    u128 f3A0;
    u128 f3B0;
    u8 pad3C0[0xB0];
} Type1;

typedef struct {
    u128 q0;
    u128 q10;
    u128 q20;
    u128 q30;
    u8 pad40[0x54];
    s32 f94;
} Type2;

extern Type1 cameras[];
extern s32 camera_update_blend(Type2 *, void *);
extern s32 camera_update_orbit_blend(Type2 *, void *);

/* Runs the straight or the orbiting camera transition for a player; when it finishes, copies the
   target camera's axes and position into the player's camera and ends the transition. */
void camera_update_transition(Type2 *target_camera) {
    Type3 *transition = &cameras[target_camera->f94].f2B0;
    s32 done;

    if (transition->f2 == 0) {
        done = camera_update_blend(target_camera, transition->f10);
    } else {
        done = camera_update_orbit_blend(target_camera, transition->f70);
    }
    if (done != 0) {
        Type1 *camera = &cameras[target_camera->f94];
        camera->f390 = target_camera->q0;
        camera->f3A0 = target_camera->q10;
        camera->f3B0 = target_camera->q20;
        camera->q0 = target_camera->q30;
        transition->f0 = 0;
        transition->f2 = 0;
    }
}
