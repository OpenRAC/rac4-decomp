#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    vu0_q position;
    u8 pad40[0x24];
    f32 f64[3];
    void *f70;
    u8 pad74[4];
    f32 f78;
    u8 pad7C;
    u8 f7D;
    s16 f7E;
    u8 pad80[4];
    s16 camera_type;
    u8 pad86[8];
    s16 f8E;
    u8 pad90[4];
    s32 player_index;
    u8 pad98[0x18];
} Camera;

typedef struct {
    vu0_q position;
    u8 pad10[0x40];
    Camera *current_camera;
    Camera *previous_camera;
    u8 pad58[0x2B0 - 0x58];
    s16 f2B0;
    u8 pad2B2;
    u8 f2B3;
    u8 pad2B4[0x14];
    f32 f2C8;
    u8 pad2CC[0xC];
    f32 f2D8;
    u8 pad2DC[0x58];
    s32 f334;
    u8 pad338[0x464 - 0x338];
    s32 f464;
    s32 f468;
    u8 pad46C[4];
} PlayerCamera;

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
} ClassEntry;

extern PlayerCamera cameras[];
extern ClassEntry *D_00221210__pal;
extern u8 D_00234010[];
extern void mem_copy_quadword_pairs(void *, void *, s32);
extern void camera_run_init_handler(void *arg0);
extern void snapshot_camera(s32 arg0);
extern void camera_cut_refresh(s32 arg0);

static inline void set_speed(PlayerCamera *slot, s32 idx, Camera *obj)
{
    f32 speed = obj->f78;

    slot->f2B3 = 0;
    if (speed > 0.0f) {
        cameras[idx].f2D8 = speed;
        cameras[idx].f2C8 = speed;
    } else {
        cameras[idx].f2D8 = 0.018f;
        cameras[idx].f2C8 = 0.018f;
    }
}

/* Makes obj the current object of slot `cameras`[obj->f94]: sets speed or f2B0 or copies the old transform by mode, copies its 0x280-byte D_00234010 block, links both objects and stores the position */
void camera_switch_to(Camera *new_camera, s32 forced)
{
    s32 idx = new_camera->player_index;
    s32 i = idx;
    PlayerCamera *slot = &cameras[idx];
    Camera *old_camera = slot->current_camera;
    s32 transition = old_camera->f7E;
    u8 *info;
    s32 kind;
    s32 off;
    u8 *dst;
    u8 *src;

    if (forced != 0 || slot->f468 > 0)
        transition = 4;
    info = D_00221210__pal[new_camera->camera_type].f1C;
    kind = 0;
    if (info != 0)
        kind = info[0x1D];

    if (transition == 4) {
        slot->f2B0 = 0;
        new_camera->f8E = 1;
    } else if (transition == 2 || kind == 1 || kind == 5) {
        if (kind == 1) {
            set_speed(slot, i, new_camera);
        } else if (kind == 5) {
            f32 speed = new_camera->f78;

            slot->f2B3 = 2;
            if (speed > 0.0f)
                cameras[i].f334 = speed;
            else
                cameras[i].f334 = 40;
        }
        if (slot->f2B0 == 0)
            slot->f2B0 = 1;
        else
            slot->f2B0 = 2;
    } else if (old_camera->f7E == 3 || old_camera->f7E == 5 || kind == 3 || kind == 6) {
        new_camera->position = old_camera->position;
        new_camera->f0 = old_camera->f0;
        new_camera->f10 = old_camera->f10;
        new_camera->f20 = old_camera->f20;
        new_camera->f7D = 2;
        if (old_camera->f7E == 5 || kind == 6)
            set_speed(slot, i, new_camera);
    } else {
        new_camera->f8E = 1;
    }

    off = i * 0x780;
    old_camera->f7E = 0;
    old_camera->f7D = 0;
    old_camera->f8E = 0;
    slot->previous_camera = old_camera;
    dst = off + (D_00234010 - 0x280);
    src = off + (D_00234010 - 0x500);
    mem_copy_quadword_pairs(dst, src, 0x280);
    slot->previous_camera->f70 = dst;
    slot->current_camera = new_camera;
    new_camera->f70 = src;
    slot->f464 = 0;
    old_camera = new_camera;
    camera_run_init_handler(old_camera);
    snapshot_camera(idx);
    slot->position = old_camera->position;
    vec_unpack(old_camera->f64, old_camera->position);
    camera_cut_refresh(idx);
}
