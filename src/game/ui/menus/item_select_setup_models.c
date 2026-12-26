#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 frame_count;
} AnimSequence;

typedef struct {
    u8 pad0[0x48];
    AnimSequence *sequences[1];
} MobyClass;

typedef struct {
    u8 pad0[0x23];
    u8 alpha;
    MobyClass *class_data;
    u8 pad28[0x4C];
    u16 f74;
} Moby;

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
    Moby *holder_model;
    Moby *attached_model;
    u8 pad2C[0x14];
    s32 track_sequences[4];
    s32 sequence_frames;
    s32 current_track;
    s32 track_count;
    s32 blend_frames;
    u8 track_repeated;
    u8 pad61[3];
} ItemSelectMenu;

extern ItemSelectMenu item_select_screens[];
extern u8 moby_class_slot[];
extern u8 widescreen_enabled[];
extern s32 is_online_game;
extern s32 D_0021EDD8;

extern s32 gui_context_current(void);
extern void hud_moby_delete_all(void);
extern void hud_moby_set_window(s32, s32, s32, s32);
extern Moby *hud_moby_create(s32, s32, const vu0_q *);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void moby_set_skin_bits(Moby *, s32);
extern void gui_moby_animate_and_draw(Moby *);
extern void moby_update_pose(Moby *);
extern void moby_update_bounds(Moby *);
extern s32 bot_skin_get_selected(s32);
extern s32 bot_model_part_get_selected(s32);
extern void item_select_load_texture_set(Moby *, s32);
extern void item_select_show_bot_part(Moby *, Moby *, s32);
extern void moby_attach_to_joint(Moby *, Moby *, s32, s32);

/* Sets up the three models of the current record, in the places for a normal or a wide screen, and draws them. */
void item_select_setup_models(void) {
    ItemSelectMenu *rec = &item_select_screens[gui_context_current()];

    rec->track_sequences[0] = 0;
    rec->track_sequences[1] = 1;
    rec->track_sequences[2] = 2;
    rec->current_track = 0;
    rec->track_count = 3;
    rec->blend_frames = 10;
    rec->track_repeated = 0;
    hud_moby_delete_all();
    hud_moby_set_window(0x1B, 0xB2, 0x32, 0x16B);
    rec->f20 = NULL;
    rec->holder_model = NULL;
    rec->attached_model = NULL;
    if (moby_class_slot[0x23F7] != 0xFF) {
        vu0_q place, xy, zw;
        s32 track;

        xy = vu0_pair_const_q(0xC0000000, 0);
        zw = vu0_pair_const_q(0xBF19999A, 0);
        place = vu0_join(xy, zw);
        if (widescreen_enabled[0] != 0) {
            xy = vu0_pair_const_q(0xC0400000, 0);
            place = vu0_join(xy, zw);
        }
        rec->f20 = hud_moby_create(0, 0x23F7, &place);
        track = rec->track_sequences[rec->current_track];
        moby_start_anim_blend(rec->f20, rec->f20->class_data->sequences[track], track, 0.0f, 0);
        rec->sequence_frames = rec->f20->class_data->sequences[track]->frame_count;
        rec->f20->f74 |= 0x1003;
        moby_set_skin_bits(rec->f20, 1);
        gui_moby_animate_and_draw(rec->f20);
        moby_update_pose(rec->f20);
        moby_update_bounds(rec->f20);
    }
    if (moby_class_slot[0x268B] != 0xFF) {
        vu0_q place, xy, zw;
        vu0_q *at;

        xy = vu0_pair_const_q(0xC0400000, 0);
        zw = vu0_pair_const_q(0xBF4CCCCD, 0);
        place = vu0_join(xy, zw);
        at = &place;
        if (widescreen_enabled[0] != 0) {
            xy = vu0_pair_const_q(0xC0500000, 0);
            place = vu0_join(xy, zw);
        }
        rec->holder_model = hud_moby_create(1, 0x268B, at);
        moby_start_anim_blend(rec->holder_model, rec->holder_model->class_data->sequences[8], 8, 0.0f, 0);
        item_select_load_texture_set(rec->holder_model, bot_skin_get_selected(0));
        if (is_online_game == 0 && D_0021EDD8 == 1) {
            rec->holder_model->alpha = 0;
        } else {
            rec->holder_model->alpha = 0x80;
        }
        if (moby_class_slot[0x271D] != 0xFF) {
            vu0_q origin;

            origin = pcpyld_asm(vu0_pair_const_q(0, 0), vu0_pair_const_q(0, 0));
            rec->attached_model = hud_moby_create(2, 0x271D, &origin);
            moby_attach_to_joint(rec->holder_model, rec->attached_model, 5, 0);
            if (is_online_game == 0 && D_0021EDD8 == 1) {
                rec->attached_model->alpha = 0;
            } else {
                rec->attached_model->alpha = 0x80;
            }
        } else {
            if (rec->f20 != NULL) {
                rec->f20->alpha = 0x80;
            }
            rec->holder_model->alpha = 0;
        }
        item_select_show_bot_part(rec->holder_model, rec->attached_model, bot_model_part_get_selected(0));
        gui_moby_animate_and_draw(rec->holder_model);
        moby_update_pose(rec->holder_model);
        moby_update_bounds(rec->holder_model);
    }
}
