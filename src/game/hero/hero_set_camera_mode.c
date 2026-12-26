/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x390];
    vu0_q f390;
} View;

typedef struct {
    u8 pad0[0x5F4];
    s16 strafe_timer;
    u8 pad5F6[0x1960 - 0x5F6];
    vu0_q f1960;
    u8 pad1970[0x1A24 - 0x1970];
    f32 view_max_pitch, view_min_pitch;
    s32 f1A2C;
    vu0_q camera_offset, f1A40;
    u16 view_flags;
    u8 pad1A52[0x1A94 - 0x1A52];
    f32 camera_offset_distance;
    u8 pad1A98[0x1AE0 - 0x1A98];
    s32 view_mode;
    u8 pad1AE4[0x1AFC - 0x1AE4];
    f32 camera_height;
    u8 pad1B00[0x2EFC - 0x1B00];
    View *view_camera;
    u8 pad2F00[0x10];
    s32 player_index;
} Player;

typedef struct {
    u8 pad0[0xA8];
    u8 camera_modes[8];
} GameSettings;

extern GameSettings game_settings;
extern s32 current_level[1];
extern s32 D_0021EE28[1];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* Sets the camera of a player to one of three modes: normal, behind the view or fixed. */
void hero_set_camera_mode(Player *p, s32 mode) {
    if (mode == 0) {
        game_settings.camera_modes[p->player_index] = 0;
        p->camera_offset = 0;
        p->f1A40 = 0;
        p->view_flags |= 1;
        p->camera_height = 1.15f;
        p->view_max_pitch = 1.553343f;
        p->view_min_pitch = -1.553343f;
        p->view_mode = 0;
        p->strafe_timer = 0;
    } else {
        p->f1960 = unit_of(p->view_camera->f390);
        p->camera_offset = 0;
        p->f1A40 = 0;
        p->view_flags &= ~1;
        switch (mode) {
        case 2:
            game_settings.camera_modes[p->player_index] = mode;
            p->view_mode = mode;
            if (D_0021EE28[0] != 0) {
                p->view_max_pitch = 1.2217305f;
                p->view_min_pitch = -1.2217305f;
            } else {
                p->view_max_pitch = 1.553343f;
                p->view_min_pitch = -1.553343f;
            }
            p->camera_height = 1.15f;
            break;
        case 1:
            game_settings.camera_modes[p->player_index] = mode;
            p->view_mode = mode;
            if (current_level[0] == mode) {
                p->camera_offset = vu0_set_x(p->camera_offset, vu0_const_x(0xC0C00000));
                p->camera_offset_distance = 6.0f;
            } else {
                p->camera_offset = vu0_set_x(p->camera_offset, vu0_const_x(0xC0C00000));
                p->camera_offset_distance = 6.0f;
            }
            p->camera_offset = vu0_set_z(p->camera_offset, vu0_const_x(0));
            p->view_max_pitch = 1.2217305f;
            p->view_min_pitch = -1.2217305f;
            p->camera_height = 2.0f;
            break;
        }
    }
}
