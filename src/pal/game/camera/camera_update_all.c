#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    void *value;
} Data;

typedef struct {
    u8 pad00[0x20];
    u8 type;
    u8 pad21[3];
    Data *data;
    u8 pad28[0x70];
    void *value;
} Moby;

typedef struct {
    u8 pad00[0xF0];
    s32 active;
    Moby *obj;
    u8 padF8[8];
    s32 mode;
} View;

typedef struct {
    vu0_q basis[3];
    vu0_q position;
    u8 pad40[0x54];
    s32 index;
} CameraSource;

typedef struct {
    vu0_q position, vectors[4];
    CameraSource *source;
    s32 index;
    u8 pad58[0xF8];
    View view;
    u8 pad254[0x5C];
    s16 mode;
    u8 pad2B2[0xDE];
    vu0_q matrix[3];
    u8 pad3C0[0x60];
    vu0_q clear;
    u8 pad430[0x34];
    s32 count, timer, last;
} Cam;

extern Moby *camera_ignored_mobys[];
extern s32 *hero_count_ptr, *bot_count_ptr;
extern vu0_q camera_updated_positions[];
extern Cam cameras[];
extern s32 split_screen_mode;
extern void camera_update_scene_fade(s32);
extern void func_0043D878(s32);
extern void camera_update_collision_masks(s32);
extern void camera_update_tracking(s32, s32);
extern s32 camera_select_and_run(s32);
extern void camera_blend_start(s32);
extern void camera_update_transition(CameraSource *);
extern void matrix_get_euler_angles_pal(vu0_q *, vu0_q *);
extern void camera_apply_shake(s32, vu0_q *, s32);
extern void func_0043CF28(s32);
/* PAL passes the current camera at 0x43DCC4. The empty US definition omits the argument. */
extern void func_0043D938(Cam *);
extern void camera_update_fov(s32);
extern s32 timer_tick_pal(s32 *);
extern void camera_update_view_matrix(s32);

/* Temporarily detach the object fields while updating each active camera, then restore them. */
void camera_update_all(void) {
    void *saved[16];
    Moby *moby;
    Cam *camera;
    View *view;
    CameraSource *src;
    s32 i, j, k;
    for (j = 0; j < 16; j++) {
        moby = camera_ignored_mobys[j];
        if (moby) {
            if (moby->type == 254)
                goto detach;
            if (moby->type == 253) {
            detach:
                camera_ignored_mobys[j] = NULL;
            } else {
                saved[j] = moby->value;
                moby->value = NULL;
            }
        }
    }

    for (i = 0; i < *hero_count_ptr + *bot_count_ptr; i++) {
        camera = &cameras[i];
        view = &camera->view;
        if (!view || !view->active)
            continue;
        if (view->mode == 49 && view->obj)
            view->obj->value = NULL;
        camera->count++;
        camera_update_scene_fade(i);
        func_0043D878(i);
        camera_update_collision_masks(i);
        camera_update_tracking(i, 0);
        camera_select_and_run(i);
        src = camera->source;
        if (camera->timer > 0)
            camera->mode = 0;
        if (camera->mode == 1 || camera->mode == 2)
            camera_blend_start(camera->index);
        if (camera->mode == 3)
            camera_update_transition(src);
        else {
            camera->position = src->position;
            camera->matrix[0] = src->basis[0];
            camera->matrix[1] = src->basis[1];
            camera->matrix[2] = src->basis[2];
        }
        matrix_get_euler_angles_pal(camera->matrix, camera->vectors);
        camera_apply_shake(i, camera->vectors + 1, 0);
        camera_apply_shake(i, camera->vectors + 2, 1);
        camera_apply_shake(i, camera->vectors + 3, 2);
        func_0043CF28(i);
        func_0043D938(camera);
        camera_update_fov(i);
        camera->clear = 0;
        if (view->mode == 49 && view->obj)
            view->obj->value = view->obj->data->value;
        camera_updated_positions[i] = camera->position;
        timer_tick_pal(&camera->timer);
    }

    if (!split_screen_mode)
        camera_update_view_matrix(0);
    for (k = 0; k < 16; k++) {
        moby = camera_ignored_mobys[k];
        if (moby)
            moby->value = saved[k];
    }
}
