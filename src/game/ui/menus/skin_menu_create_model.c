#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    u8 frame_count;
} AnimSequence;

typedef struct {
    u8 pad00[0x48];
    AnimSequence *sequences[1];
} MobyClass;

typedef struct {
    u8 pad00[0x23];
    u8 alpha;
    MobyClass *moby_class;
    u8 pad28[0x4C];
    u16 f74;
} Moby;

typedef struct {
    u8 pad0000[0x13A8];
    f32 slide_step;
    s32 slide_steps;
    u8 pad13B0[0x10];
    s32 anim_tracks[4];
    s32 track_frames;
    s32 track_index;
    s32 f13D8;
    s32 f13DC;
    u8 f13E0;
} SkinMenu;

extern SkinMenu skin_menu;
extern u8 game_settings[];
extern s16 player_skin_class_id[];
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern void hud_moby_delete_all(void);
extern void hud_moby_set_window(s32, s32, s32, s32);
extern Moby *hud_moby_create(s32, s32, const vu0_q *);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void moby_set_skin_bits(Moby *, s32);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern void moby_set_streamed_class(Moby *);
extern void streamed_class_request(s32);

/* Sets up the view and the menu's model, in the place for a normal or a wide screen, and in one state a second model. */
void skin_menu_create_model(void) {
    vu0_q place, xy, zw;
    Moby *model;
    s32 track;

    skin_menu.anim_tracks[0] = 0;
    skin_menu.anim_tracks[1] = 1;
    skin_menu.anim_tracks[2] = 2;
    skin_menu.f13D8 = 3;
    skin_menu.f13DC = 10;
    skin_menu.track_index = 0;
    skin_menu.f13E0 = 0;
    hud_moby_delete_all();
    hud_moby_set_window(0x19, 0xC5, 0x32, 0x16B);
    zw = vu0_pair_const_q(0xBF19999A, 0);
    place = vu0_join(vu0_pair_const_q(0xC0000000, 0), zw);
    if (game_settings[0xB3] != 0) {
        vu0_q x = vu0_pair_const_q(0xC0266666, 0);

        place = vu0_join(x, vu0_pair_const_q(0xBF266666, 0));
    }
    model = hud_moby_create(0, 0x23F7, &place);
    track = skin_menu.anim_tracks[skin_menu.track_index];
    moby_start_anim_blend(model, model->moby_class->sequences[track], track, 0.0f, 0);
    skin_menu.track_frames = model->moby_class->sequences[track]->frame_count;
    model->alpha = 0x80;
    model->f74 |= 0x1003;
    moby_set_skin_bits(model, 1);
    gui_moby_animate_and_draw(model);
    moby_update_pose(model);
    moby_update_bounds(model);
    if (is_online_game == 0 && D_0021EDD8 == 1) {
        vu0_q second;
        const vu0_q *at = &second;

        f32 up = 1.0f;

        xy = vu0_xy_mixed(-2.0f, up);
        second = vu0_join(xy, zw);
        if (game_settings[0xB3] != 0) {
            vu0_q x = vu0_xy_mixed(-2.6f, up);

            second = vu0_join(x, vu0_pair_const_q(0xBF266666, 0));
        }
        model = hud_moby_create(1, 0x23F7, at);
        moby_set_streamed_class(model);
        streamed_class_request(player_skin_class_id[0]);
        model->f74 |= 0x1003;
        moby_start_anim_blend(model, model->moby_class->sequences[skin_menu.track_index], skin_menu.track_index, 0.0f, 0);
        moby_set_skin_bits(model, 0);
        model->alpha = 0;
        gui_moby_animate_and_draw(model);
        moby_update_pose(model);
        moby_update_bounds(model);
        skin_menu.slide_step = 0.1f;
        skin_menu.slide_steps = 10;
    }
}
