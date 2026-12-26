/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct { s32 bank0_id; s32 bank0_buffer; s32 pad8[6]; s32 bank1_id; s32 bank1_buffer; s32 pad28[6]; s32 bank2_id; s32 pad44[5]; s32 bank3_id; s32 pad5C[5]; s32 bank4_id; } StreamedBankState;
typedef struct { u8 pad0[0x12]; s16 f12; u8 pad14[0x20]; s16 f34; } PlayerProgress;
typedef struct { u32 pad0 : 2; u32 f2 : 1; } Options;
typedef struct { u8 pad0[0xAC]; s32 top_ptr; s32 streamed_bank0_buffer; s32 streamed_bank1_buffer; s32 fB8; } MemoryLayout;
typedef struct { u8 pad0[0x10]; u32 flags; } CollHit;
typedef struct { u8 pad0[0x90]; s32 bank_handles[0x84]; } SoundSystem;
typedef struct { s16 f0; s16 f2; u8 pad4[8]; s16 fC; s16 transition_type; u8 pad10[4]; s32 f14; } LevelChangeState;
typedef struct { s16 from; s16 to; s32 type; s32 a; s32 b; } Rule;
typedef struct { s32 id; void (*begin_callback)(s32, s32); s32 f8; s32 fC; void (*f10)(void); s32 f14; } LevelChangeType;
typedef struct { u8 pad0[0x228]; f32 fog_near; f32 fog_far; u8 pad230[8]; f32 fog_near_amount; f32 fog_far_amount; u8 pad240[0x10]; s32 fog_red; s32 fog_green; s32 fog_blue; } ViewRenderParams;

extern StreamedBankState streamed_bank_state_full;
extern PlayerProgress player_progress;
extern s32 tip_seen_bits[];
static __inline__ long bit_of(unsigned long x, int n) { return (x >> n) & 1; }

extern u8 wanted_streamed_texture_bank[];
extern MemoryLayout memory_layout;
extern CollHit coll_hit;
extern SoundSystem sound_system;
extern LevelChangeState level_change_state;
extern Rule level_change_transition_rules[];
extern s32 level_change_transition_types[][6];
extern ViewRenderParams view_render_params;
extern vu0_q view_billboard_axes;
extern s32 occlusion_mask[];
extern u8 shared_scratch_buffer[];
extern char level_change_message_text[];
extern u8 D_0020694F[];
extern s32 is_online_game;
extern s32 pending_game_state;
extern s32 game_state;
extern s32 current_level;
extern s32 next_level;
extern s8 D_002209B4;
extern s32 requested_second_texture_bank;
extern s32 requested_third_texture_bank;
extern s32 level_file_load_state;
extern s32 D_0022130C;
extern u8 fog_color_red;
extern u8 fog_color_green;
extern u8 fog_color_blue;
extern f32 fog_near_distance;
extern f32 fog_far_distance;
extern f32 fog_near_intensity;
extern f32 fog_far_intensity;

extern void fill_words(void *, s32, s32);
extern void game_state_request(s32, s32, s32, s32, s32);
extern void game_state_apply_pending(void);
extern s32 level_change_get_to(void);
extern s32 level_get_challenge_set(s32);
extern s32 *challenge_set_get(s32);
extern char *text_get(s32);
extern char *libc_strncpy(char *, char *, s32);
extern void pending_tip_play_movie(void);
extern void memory_layout_init_level(void);
extern void streamed_texture_bank_load(s32, s32);
extern void func_00462080(u8);
extern s32 level_get_texture_set_b(s32);
extern void func_00462160(s32);
extern s32 level_get_texture_set_c(s32);
extern void func_00462240(s32);
extern void anim_layer_pool_clear(void);
extern void flush_cache(s32);
extern void snd_queue_command_50(s32, s32, s32, s32, s32);
extern void func_00159128(void);
extern void snd_dispatch_callbacks(void);
extern void sound_voices_reset(void);
extern void voice_headset_update(void);
extern void net_update(void);
extern void music_stop_and_wait(void);
extern void snd_queue_command_06_no_callback(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32, s32, s32);
extern void disc_level_tables_load(s32, void *);
extern void progress_tips_check(void);
extern void transition_scene_draw(void);

s32 pending_tip_id = 0;
s32 level_change_from = 1;
s32 level_change_to = 1;
s32 level_change_init_first_arg = 0;
s32 level_change_init_second_arg = 0;
void (*level_change_init_callback)(s32, s32) = 0;
s32 level_change_update_callback = 0;
s32 D_0022093C = 0;
void (*D_00220940)(void) = 0;
s32 level_change_finish_callback = 0;

// Starts a level change: picks the transition type for the level pair and installs its callbacks.
/* Changes from the level in `current_level` to the one in `next_level`: loads the new one's settings, frees the open handles and picks
 * the routines of the change by the first rule in `level_change_transition_rules` that fits both. */
s32 level_change_begin(void) {
    s32 i;
    s32 old;
    s32 from;
    s32 to;
    s32 index;
    s32 size;
    s32 t;
    s32 id;
    Rule *rule;
    s32 *type;

    fill_words(occlusion_mask, -1, 0x80);
    if (is_online_game == 1) {
        game_state_request(6, 2, 0, 0, 0);
        game_state_apply_pending();
    } else {
        game_state = 6;
        D_002209B4 = 0;
        if (next_level == 1 || next_level == 0x15) {
            if (!bit_of(tip_seen_bits[0], 2)) {
                { s32 *e = challenge_set_get(level_get_challenge_set(level_change_get_to())); libc_strncpy(level_change_message_text, text_get(e[1]), 0x40); }
                pending_game_state = 6;
                pending_tip_id = 2;
                pending_tip_play_movie();
                D_002209B4 = 1;
                pending_game_state = -2;
                pending_tip_id = 0;
            }
        }
        if ((u32)(next_level - 1) < 0x27) {
            old = current_level;
            current_level = next_level;
            memory_layout_init_level();
            current_level = old;
            streamed_bank_state_full.bank0_buffer = memory_layout.streamed_bank0_buffer;
            if (streamed_bank_state_full.bank0_id != player_progress.f12) {
                streamed_texture_bank_load(player_progress.f12, 0);
            }
            if (next_level >= 0x14) {
                streamed_bank_state_full.bank1_buffer = memory_layout.streamed_bank1_buffer;
                if (streamed_bank_state_full.bank1_id != 5) {
                    streamed_texture_bank_load(player_progress.f34, 1);
                }
            } else {
                streamed_bank_state_full.bank1_id = -1;
                memory_layout.top_ptr = memory_layout.streamed_bank0_buffer;
                streamed_bank_state_full.bank1_buffer = 0;
            }
            if (streamed_bank_state_full.bank2_id != wanted_streamed_texture_bank[0]) {
                func_00462080(wanted_streamed_texture_bank[0]);
            }
            t = level_get_texture_set_b(next_level);
            requested_second_texture_bank = t;
            if (streamed_bank_state_full.bank3_id != t) {
                func_00462160(t);
            }
            t = level_get_texture_set_c(next_level);
            requested_third_texture_bank = t;
            if (streamed_bank_state_full.bank4_id != t) {
                func_00462240(t);
            }
        } else {
            streamed_bank_state_full.bank0_id = -1;
            streamed_bank_state_full.bank1_id = -1;
            streamed_bank_state_full.bank0_buffer = 0;
            streamed_bank_state_full.bank1_buffer = 0;
        }
    }
    coll_hit.flags |= 0x80000000;
    if (is_online_game == 0) {
        anim_layer_pool_clear();
    }
    flush_cache(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_00159128();
    snd_dispatch_callbacks();
    sound_voices_reset();
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    music_stop_and_wait();
    D_0020694F[0] = 1;
    {
        SoundSystem *h = &sound_system;
        s32 *p = h->bank_handles;
        for (i = 0; i < 0x84; i++, p++) {
            if (*p != 0) {
                snd_queue_command_06_no_callback(*p);
                snd_queue_command_08();
                D_0022130C = 0;
                *p = 0;
            }
        }
    }
    from = current_level;
    to = next_level;
    level_change_state.transition_type = -1;
    level_change_state.f2 = -1;
    level_change_state.f14 = -1;
    level_change_state.fC = 0;
    level_change_state.f0 = 0;
    rule = level_change_transition_rules;
    pending_tip_id = 0;
    level_change_from = from;
    level_change_to = to;
    rule = level_change_transition_rules;
    i = 0;
    do {
        if (rule->from == -1 && rule->to == to) break;
        if (rule->from == from) {
            if (rule->to == -1) break;
            if (rule->to == to) break;
        }
        i++;
        rule++;
    } while (i < 0x66);
    index = 0;
    level_change_init_second_arg = 0;
    level_change_init_first_arg = 0;
    if (i < 0x66) {
        level_change_init_second_arg = rule->b;
        level_change_init_first_arg = rule->a;
        index = rule->type;
    }
    type = level_change_transition_types[index];
    level_change_init_callback = 0;
    level_change_update_callback = 0;
    D_0022093C = 0;
    D_00220940 = transition_scene_draw;
    level_change_finish_callback = 0;
    if (type[1]) level_change_init_callback = (void (*)(s32, s32))type[1];
    if (type[2]) level_change_update_callback = type[2];
    if (type[3]) D_0022093C = type[3];
    if (type[4]) D_00220940 = (void (*)(void))type[4];
    if (type[5]) level_change_finish_callback = type[5];
    view_render_params.fog_blue = 0x10;
    view_render_params.fog_red = 0;
    view_render_params.fog_green = 0;
    view_render_params.fog_near = 0.0f;
    view_render_params.fog_far = 524288.0f;
    view_render_params.fog_near_amount = 255.0f;
    view_render_params.fog_far_amount = 128.0f;
    id = type[0];
    level_change_state.transition_type = id;
    fog_color_red = view_render_params.fog_red;
    fog_color_green = view_render_params.fog_green;
    fog_color_blue = view_render_params.fog_blue;
    fog_near_distance = view_render_params.fog_near;
    fog_far_distance = 524288.0f;
    fog_near_intensity = 255.0f;
    fog_far_intensity = 128.0f;
    gfx_set_fill_color(0, 0, 0);
    view_billboard_axes = 0;
    view_billboard_axes = vu0_set_z(view_billboard_axes, vu0_const_x(0xBF800000));
    size = 0;
    if (next_level == 0 || (is_online_game == 1 && next_level != -1)) {
        size = 0x200000;
    }
    memory_layout.top_ptr = memory_layout.fB8 = (memory_layout.top_ptr - size) & ~0x3F;
    coll_hit.flags |= 0x80000000;
    current_level = next_level;
    level_file_load_state = 0;
    disc_level_tables_load(next_level, shared_scratch_buffer);
    if (is_online_game == 1) {
        voice_headset_update();
        net_update();
    }
    progress_tips_check();
    if (level_change_init_callback != 0) {
        level_change_init_callback(level_change_init_first_arg, level_change_init_second_arg);
    }
    return 1;
}
