#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x430];
    f32 spring;
    f32 target;
    f32 fov;
    f32 f43C;
    f32 f440;
    f32 f444;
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

extern Camera D_00229C80[];
extern Profile D_00172160;
extern f32 D_002372F0[];

extern f32 func_00453928(f32);
extern f32 func_00453940(f32);
extern f32 func_00473C08(f32, f32, f32);
extern s32 func_00453508(s16 *);
extern f32 func_0043A820(f32 *, f32, f32, f32, f32, f32);
extern void func_00447BA8(void);

/* Advances a player's field of view transition for one frame and, with one player, updates the projection. */
void func_0043A1E0(s32 player)
{
    Camera *camera = &D_00229C80[player];
    f32 halfFov;
    f32 newFov;
    f32 remaining;

    if (camera->active == 1) {
        switch (camera->mode) {
        case 0:
            if (D_00172160.players == 1)
                camera->active = 0;
            camera->fov = camera->target;
            break;
        case 3:
            newFov = func_0043A820(&camera->spring, camera->fov, camera->target, camera->f43C, camera->f440, camera->f444);
            camera->fov = newFov;
            if (fabs_asm(newFov - camera->target) < 0.0001f && D_00172160.players == 1)
                camera->active = 0;
            break;
        case 1:
            if (func_00453508(&camera->frames) != 0)
                camera->active = 0;
            remaining = (f32)camera->frames * camera->rate;
            camera->fov = camera->target + (camera->start - camera->target) * remaining;
            break;
        case 2:
            if (func_00453508(&camera->frames) != 0)
                camera->active = 0;
            camera->fov = func_00473C08(camera->target, camera->start, (f32)camera->frames * camera->rate);
            break;
        }
        if (D_00172160.players == 1) {
            halfFov = camera->fov * 0.5f;
            D_002372F0[0] = func_00453940(halfFov) / func_00453928(halfFov);
            func_00447BA8();
        }
    }
}
