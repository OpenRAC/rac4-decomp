#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x30];
    vu0_q q30;
    u8 pad40[0x24];
    f32 f64[3];
    void *f70;
    u8 pad74[0x9];
    u8 f7D;
    s16 f7E;
    u8 pad80[0xE];
    s16 f8E;
    u8 pad90[0x4];
    s32 f94;
} Type2;

typedef struct {
    vu0_q q0;
    u8 pad10[0x40];
    Type2 *f50;
    u8 pad54[0xC];
    f32 f60[3];
    u8 pad6C[0x124];
    vu0_q q190;
    u8 pad1A0[0xA0];
    void *f240;
    u8 pad244[0x40];
    void *f284;
    u8 pad288[0x28];
    s16 f2B0;
    u8 pad2B2[0x1B2];
    s32 f464;
    u8 pad468[0x8];
} Type1;

typedef struct {
    u8 pad0[0x780];
} Type3;

extern Type1 cameras[];
extern Type3 D_00233B10[];
u8 *moby_array = 0;
extern void *D_0021DE54;
extern void *local_hero_get(s32 arg0);
extern void func_005140F0(Hero *hero);
extern void *func_0043A518(int arg0, int arg1);
extern void camera_update_tracking(s32 arg0, s32 arg1);
extern void func_0043A988(void *arg0);
extern void func_0043A9D0__pal(s32 arg0);
extern void func_0043A068(s32 arg0);

/* Resets camera player: calls func_005140F0 on its hero or copies two globals, replaces its view object and copies the view position */
void camera_reset(s32 player, s32 full_reset)
{
    Type1 *camera = &cameras[player];
    u8 *hero = local_hero_get(player);
    Type2 *active_camera;
    vu0_q q;

    if (*(s32 *)(hero + 0x2EFC) != 0) {
        func_005140F0((Hero *)hero);
    } else {
        camera->f240 = moby_array;
        camera->f284 = D_0021DE54;
    }
    if (camera->f50 != 0) {
        camera->f50->f8E = 0;
        camera->f50->f7D = 0;
        camera->f50->f7E = 0;
    }
    camera->f50 = func_0043A518(player, 0);
    camera->f50->f94 = player;
    camera->f50->f8E = 1;
    camera->f50->f70 = &D_00233B10[player];
    camera->f50->f7D = 0;
    camera->f2B0 = 0;
    camera_update_tracking(player, 1);
    if (full_reset != 0) {
        camera->f464 = 0;
    }
    func_0043A988(camera->f50);
    func_0043A9D0__pal(player);
    active_camera = camera->f50;
    q = active_camera->q30;
    camera->q0 = q;
    vec_unpack(active_camera->f64, q);
    vec_unpack(camera->f60, camera->q190);
    func_0043A068(player);
}
