#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x10];
    u8 frame_count;
} AnimSequence;

typedef struct {
    u8 pad0[0x48];
    AnimSequence *sequences[1];
} MobyClass;

typedef struct {
    u8 pad0[0x24];
    MobyClass *class_data;
    u8 pad28[0x1C];
    f32 anim_frame;
    u8 pad48[0x18];
    u32 tint_color;
    u8 pad64[0x94];
    f32 yaw;
} Moby;

typedef struct {
    u8 pad0[0x20];
    Moby *f20;
    Moby *holder_model;
    Moby *attached_model;
    u8 pad2C[0xC];
    s32 texture_bank;
    u8 bank_switch_pending;
    u8 pad3D[3];
    s32 track_sequences[4];
    s32 sequence_frames;
    s32 current_track;
    s32 track_count;
    s32 blend_frames;
    u8 track_repeated;
    u8 pad61[3];
} ItemSelectMenu;

extern ItemSelectMenu item_select_screens[];
extern u32 frame_counter;

extern s32 gui_context_current(void);
extern f32 math_sin(f32);
extern void streamed_texture_bank_switch_ntsc(int);
extern s32 rand_below(s32);
extern void moby_start_anim_blend(void *, void *, s32, f32, s32);
extern void gui_moby_animate_and_draw(void *);
extern void moby_update_pose(u8 *);
extern void moby_update_bounds(void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);

/* Pulses the color of the three models of the current record, sways the first one about the
   vertical axis and steps its animation. */
void item_select_pulse_models(void) {
    ItemSelectMenu *rec;
    Moby *main;
    Moby *first;
    Moby *second;
    s32 shade;
    f32 scale;
    u32 packed;
    s32 track;

    rec = &item_select_screens[gui_context_current()];
    first = rec->holder_model;
    second = rec->attached_model;
    main = rec->f20;
    shade = (s32)(math_sin((f32)((s32)(frame_counter & 0x3F) - 0x20) * 0.09817477315664291f) * 32.0f + 96.0f);
    scale = math_sin((f32)((s32)(frame_counter & 0x1FF) - 0x100) * 0.012271846644580364f) * 0.5f;
    if (main != NULL) {
        main->yaw = scale;
        main->tint_color = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        if (rec->bank_switch_pending != 0) {
            streamed_texture_bank_switch_ntsc(rec->texture_bank);
            rec->bank_switch_pending = 0;
        }
        if ((s32)main->anim_frame + 1 >= rec->sequence_frames - rec->blend_frames) {
            track = rand_below(rec->track_count);
            if (track == rec->current_track) {
                if (rec->track_repeated == 0) {
                    rec->track_repeated = 1;
                } else {
                    do {
                        track = rand_below(rec->track_count);
                    } while (track == rec->current_track);
                    rec->track_repeated = 0;
                }
            }
            rec->current_track = track;
            rec->sequence_frames = main->class_data->sequences[track]->frame_count;
            moby_start_anim_blend(main, main->class_data->sequences[rec->track_sequences[track]], rec->track_sequences[track], 0.0f, rec->blend_frames);
        }
        gui_moby_animate_and_draw(main);
        moby_update_pose((u8 *)main);
        moby_update_bounds(main);
    }
    if (first != NULL && second != NULL) {
        packed = (shade << 24) | (shade << 16) | (shade << 8) | 0x80;
        first->yaw = scale;
        first->tint_color = packed;
        gui_moby_animate_and_draw(first);
        moby_update_pose((u8 *)first);
        moby_update_bounds(first);
        second->tint_color = packed;
        second->yaw = scale;
        moby_attach_to_joint(first, second, 5, 0);
        gui_moby_animate_and_draw(second);
        moby_update_pose((u8 *)second);
        moby_update_bounds(second);
    }
}
