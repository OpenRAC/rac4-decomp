#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x30];
    vu0_q position;
    u8 pad40[0x24];
    f32 f64[3];
    void *f70;
    u8 pad74[0x9];
    u8 f7D;
    s16 f7E;
    u8 pad80[0xE];
    s16 f8E;
    u8 pad90[0x4];
    s32 player_index;
} Camera;

typedef struct {
    vu0_q position;
    u8 pad10[0x40];
    Camera *current_camera;
    u8 pad54[0xC];
    f32 f60[3];
    u8 pad6C[0x124];
    vu0_q q190;
    u8 pad1A0[0xA0];
    void *mobys;
    u8 pad244[0x40];
    void *f284;
    u8 pad288[0x28];
    s16 f2B0;
    u8 pad2B2[0x1B2];
    s32 f464;
    u8 pad468[0x8];
} PlayerCamera;

typedef struct {
    u8 pad0[0x780];
} Type3;

extern PlayerCamera cameras[];
extern Type3 camera_behavior_vars[];
u8 *moby_array = 0;
extern void *first_player_pad;
extern void *local_hero_get(s32 arg0);
extern void func_005140F0(Hero *hero);
extern void *camera_find_by_class_ntsc(int arg0, int arg1);
extern void camera_update_tracking(s32 arg0, s32 arg1);
extern void camera_run_init_handler(void *arg0);
extern void snapshot_camera(s32 arg0);
extern void camera_reset_fov(s32 arg0);

/* Resets camera player: calls func_005140F0 on its hero or copies two globals, replaces its view object and copies the view position */
void camera_reset(s32 player, s32 full_reset)
{
    PlayerCamera *camera = &cameras[player];
    u8 *hero = local_hero_get(player);
    Camera *active_camera;
    vu0_q q;

    if (*(s32 *)(hero + 0x2EFC) != 0) {
        func_005140F0((Hero *)hero);
    } else {
        camera->mobys = moby_array;
        camera->f284 = first_player_pad;
    }
    if (camera->current_camera != 0) {
        camera->current_camera->f8E = 0;
        camera->current_camera->f7D = 0;
        camera->current_camera->f7E = 0;
    }
    camera->current_camera = camera_find_by_class_ntsc(player, 0);
    camera->current_camera->player_index = player;
    camera->current_camera->f8E = 1;
    camera->current_camera->f70 = &camera_behavior_vars[player];
    camera->current_camera->f7D = 0;
    camera->f2B0 = 0;
    camera_update_tracking(player, 1);
    if (full_reset != 0) {
        camera->f464 = 0;
    }
    camera_run_init_handler(camera->current_camera);
    snapshot_camera(player);
    active_camera = camera->current_camera;
    q = active_camera->position;
    camera->position = q;
    vec_unpack(active_camera->f64, q);
    vec_unpack(camera->f60, camera->q190);
    camera_reset_fov(player);
}
