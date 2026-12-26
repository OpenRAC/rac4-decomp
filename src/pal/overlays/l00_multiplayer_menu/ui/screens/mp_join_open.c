#include "pal/l00_menu_layout.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Widget Widget;

typedef struct WidgetVtable {
    u8 pad0[0x20];
    void (*set_state)(Widget *, s32, s32);
    u8 pad24[0x24];
    void (*set_scale)(Widget *, f32, f32);
    u8 pad4C[0x9C];
    void (*set_text)(Widget *, const char *);
} WidgetVtable;

struct Widget {
    u8 pad0[0x58];
    WidgetVtable *vt;
};

typedef struct MpJoinMenu {
    u8 pad0[0xB0];
    Widget *widgets[108];
    s32 color_count;
    s32 slot_pads[4];
    s32 slot_skins[4];
    s32 slot_colors[4];
    u8 slot_ready[4];
    u8 x298;
    u8 x299;
} MpJoinMenu;

typedef struct Type5 {
    s8 b[0x3C];
    s32 f3C;
} Type5;

typedef struct Type6 {
    u8 pad0[0xBD];
    u8 xBD;
} Type6;

extern u8 *D_L00_0021E070;
extern Type5 net_game_settings_short;
extern Type6 game_settings;
vu0_q *mp_join_player_positions_l00 = 0;

extern void mp_screen_setup_frame(s32 arg0, s32 arg1, u32 arg2);
extern void mp_screen_start_widgets(void *menu);
extern void mp_join_update_rows(MpJoinMenu *self);
extern const char *mp_map_name_for_level(s32 identifier);
extern const char *mp_game_type_name(s32 index);
extern void mp_join_set_map_images(void *arg0, s32 arg1);
extern void music_play_random_in_range(s32 arg0, s32 arg1, s32 arg2);

// Resets four menu slots, sets widget texts from D_L00_0021E070, scales widgets by `game_settings` byte 0xBD.
void mp_join_open(MpJoinMenu *self) {
    s32 i;
    s32 j;

    mp_screen_setup_frame((s32)self, 0x11, 0xFFFFFFFF);
    mp_screen_start_widgets(self);
    self->x299 = net_game_settings_short.b[0x22] != 0;
    for (i = 0; i < 4; i++) {
        self->slot_skins[i] = 0;
        self->slot_ready[i] = 0;
        self->slot_pads[i] = -1;
        if (self->x299) {
            self->slot_colors[i] = 0;
        } else {
            self->slot_colors[i] = i;
        }
    }
    self->slot_pads[0] = 0;
    mp_join_update_rows(self);
    for (j = 0; j < 23; j++) {
        self->widgets[j]->vt->set_state(self->widgets[j], 2, 0);
    }
    if (D_L00_0021E070[0x1A9] == 0) {
        self->color_count = 2;
    } else {
        self->color_count = 4;
    }
    self->widgets[0]->vt->set_text(self->widgets[0], mp_map_name_for_level(*(s16 *)(D_L00_0021E070 + 0x1A4)));
    self->widgets[1]->vt->set_text(self->widgets[1], mp_game_type_name(D_L00_0021E070[0x1A9]));
    mp_join_set_map_images(self, *(s16 *)(D_L00_0021E070 + 0x1A4));
    music_play_random_in_range(1, 1, 0x400);
    self->x298 = 0;
    mp_preview_models_start(vec_x(*mp_join_player_positions_l00), vec_y(*mp_join_player_positions_l00), vec_z(*mp_join_player_positions_l00),
                      self->slot_skins[0], self->slot_colors[0], 10, 500, 150, 400);
    if (game_settings.xBD == 4 || game_settings.xBD == 2) {
        self->widgets[2]->vt->set_scale(self->widgets[2], 0.9f, 0.9f);
        self->widgets[3]->vt->set_scale(self->widgets[3], 0.9f, 0.9f);
        self->widgets[4]->vt->set_scale(self->widgets[4], 0.9f, 0.9f);
        self->widgets[5]->vt->set_scale(self->widgets[5], 0.9f, 0.9f);
        self->widgets[6]->vt->set_scale(self->widgets[6], 0.9f, 0.9f);
    } else if (game_settings.xBD == 5) {
        self->widgets[4]->vt->set_scale(self->widgets[4], 0.85f, 0.85f);
        self->widgets[5]->vt->set_scale(self->widgets[5], 0.9f, 0.9f);
    } else if (game_settings.xBD == 3) {
        self->widgets[5]->vt->set_scale(self->widgets[5], 0.9f, 0.9f);
        self->widgets[6]->vt->set_scale(self->widgets[6], 0.9f, 0.9f);
        self->widgets[3]->vt->set_scale(self->widgets[3], 0.8f, 0.8f);
        self->widgets[4]->vt->set_scale(self->widgets[4], 0.9f, 0.9f);
    }
}
