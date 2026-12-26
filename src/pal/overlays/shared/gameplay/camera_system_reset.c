#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q axes[3];
    vu0_q clear;
    vu0_q position;
    u8 pad70[0x3C];
    f32 zoom[5];
    s32 fC0;
    s32 fC4;
    s32 fC8;
    s32 fCC;
    u8 padD0[0x14];
    s32 fE4;
    s32 fE8;
    u8 padEC[0x44];
    vu0_q target;
} View;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14[3];
} State;

typedef struct {
    u8 pad0[0x54];
    s32 previous_camera;
    u8 pad58[8];
    View view;
    u8 pad1A0[8];
    f32 default_zoom;
    u8 pad1AC[0x2B0 - 0x1AC];
    s16 blend_stage;
    u8 pad2B2[0x400 - 0x2B2];
    State state;
    vu0_q f420;
    u8 pad430[0x30];
    s32 f460;
    s32 f464;
    u8 pad468[8];
} Camera;

typedef struct {
    s32 speed;
    f32 f4;
    u8 f8;
    u8 f9;
    s16 fA;
    s16 fC;
    s16 fE;
} Sound;

typedef struct {
    u8 pad0[0x74];
    Sound sound;
    s16 id;
    s16 kind;
    u8 pad88;
    u8 f89;
    s16 f8A;
    s16 f8C;
    s16 f8E;
    u8 pad90[4];
    s32 owner;
    u8 pad98[0x18];
} Item;

typedef struct {
    s32 f0;
    Item *item;
    u8 pad8[0x14];
    u8 f1C;
    u8 pad1D[2];
    u8 f1F;
} Info;

typedef struct {
    u8 pad0[0xC];
    u16 kinds[3];
    u8 pad12[0xA];
    Info *info;
} Weapon;

extern s32 D_0023A7D0[16];
extern Camera D_0022CB80[];
extern u8 D_0023A710[][0x30];
extern Item level_camera_objects[][0x30];
f32 camera_arm_blend_full[2] = {0.85f, 0.85f};
extern struct {
    Weapon *list;
    s32 count;
} gameplay_camera_table;
extern s32 D_002221C0[2];
extern void camera_reset_fov_pal(s32);
extern void camera_volumes_clear(s32);
extern s32 camera_mode_index(s32);
extern void camera_reset(s32, s32);

static __inline__ void clear_words(s32 *words, s32 count) {
    s32 n;

    for (n = 0; n < count; n++) {
        words[n] = 0;
    }
}

static __inline__ void set_used(s32 i, s32 j, s32 used) {
    D_0023A710[i][j] = used;
}

/* Reset the four cameras and the item table of each player. */
void camera_system_reset(void) {
    s32 i;
    s32 j;
    s32 k;

    clear_words(D_0023A7D0, 16);
    for (i = 0; i < 4; i++) {
        Camera *camera = &D_0022CB80[i];
        View *view;
        State *state;

        camera->f460 = 0;
        camera->f464 = 0;
        camera_reset_fov_pal(i);
        {
            vu0_q xy = vu0_pair_const_q(0, 0);
            vu0_q unit = pcpyld_asm(vu0_pair_const_q(0x3F800000, 0x3F800000), xy);

            camera->view.axes[0] = unit;
            camera->view.axes[1] = unit;
            camera->view.axes[2] = unit;
        }
        camera->previous_camera = 0;
        camera->f420 = 0;
        camera->blend_stage = 0;
        camera->view.position = camera->view.target;
        qzero_r(&camera->view.clear);
        view = &camera->view;
        view->fC4 = 0;
        view->fE4 = 0;
        view->fC0 = 0;
        view->fCC = 0;
        view->fE8 = 0;
        camera_arm_blend_full[i] = 0.85f;
        view->zoom[0] = view->zoom[1] = view->zoom[2] = view->zoom[3] = view->zoom[4] = camera->default_zoom;
        for (j = 0; j < 0x30; j++) {
            Item *item = &level_camera_objects[i][j];

            item->f8E = 0;
            item->owner = i;
            D_0023A710[i][j] = 0;
        }
        state = &camera->state;
        camera_volumes_clear(i);
        j = 0;
        if (gameplay_camera_table.count > 0) {
            f32 none = -1.0f;
            do {
                Info *info = gameplay_camera_table.list[j].info;
                Item *item = &level_camera_objects[i][j];
                Sound *sound;

                level_camera_objects[i][j].id = j;
                info->item = item;
                level_camera_objects[i][j].f8E = 0;
                level_camera_objects[i][j].f89 = 0;
                level_camera_objects[i][j].f8A = 0;
                sound = &item->sound;
                sound->fE = -1;
                sound->fC = -1;
                sound->f9 = 0;
                sound->fA = 0;
                sound->f4 = none;
                sound->f8 = info->f1C;
                item->sound.speed = info->f1F;
                level_camera_objects[i][j].kind = gameplay_camera_table.list[j].kinds[0];
                set_used(i, j, 1);
                for (k = 1; k < 4; k++) {
                    *(u16 *)&level_camera_objects[k][j].kind = gameplay_camera_table.list[j].kinds[0];
                }
                level_camera_objects[i][j].f8C = camera_mode_index(level_camera_objects[i][j].kind);
                j++;
            } while (j < gameplay_camera_table.count);
        }
        camera_reset(i, 1);
        camera->blend_stage = 0;
        state->fC = 0;
        state->f4 = 0;
        camera->state.f0 = 0;
        state->f10 = 0;
        D_002221C0[i] = 0;
    }
}
