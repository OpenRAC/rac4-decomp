#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[292];
    s32 w124;
    u8 pad128[688 - 296];
    s16 view_state;
    u8 b2B2;
    u8 b2B3;
    u8 pad2B4[712 - 692];
    f32 f2C8;
    u8 pad2CC[728 - 716];
    f32 f2D8;
    u8 pad2DC[1136 - 732];
} PlayerCameraRecord;
extern PlayerCameraRecord mp_players[];
extern void camera_look_restore_pose(u8 *obj);
extern void sound_play_moby(s32, s32, s32);

/* from rac3-decomp's func_L01_003EB158 */
void camera_look_init(u8 *a0) {
    PlayerCameraRecord *e = &mp_players[*(s32 *)(a0 + 148)];
    if (e->view_state != 0) {
        e->view_state = 2;
    } else {
        e->view_state = 1;
    }
    e->b2B3 = 0;
    (mp_players + *(s32 *)(a0 + 148))->f2D8 = 0.075f;
    mp_players[*(s32 *)(a0 + 148)].f2C8 = 0.075f;
    camera_look_restore_pose(a0);
    if (e->w124) {
        sound_play_moby(0, 0, e->w124);
    }
}
