#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x70];
    s32 chunk_index;
    s32 f74;
    u8 pad78[4];
    s32 f7C;
    u8 pad80[8];
    s16 f88;
    u8 pad8A[4];
    s16 f8E;
    u8 pad90[0x10];
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    s32 fB4;
    s32 fB8;
    s32 fBC;
    s32 saved_fog_red;
    s32 saved_fog_green;
    s32 saved_fog_blue;
    s16 fCC;
    s16 fCE;
    f32 saved_fog_near_distance;
    f32 saved_fog_far_distance;
    f32 saved_fog_near_intensity;
    f32 saved_fog_far_intensity;
    u8 padE0[0x150];
} State;

typedef struct {
    u8 pad0[0xC];
    s32 fC;
    s32 f10;
} Pool;

typedef struct {
    u8 pad0[0x34];
    u16 f34;
} Obj;

typedef struct {
    u8 pad0[8];
    Obj *f8;
} Holder;

typedef struct {
    s32 f0;
    s16 f4;
    u8 pad6[10];
} Playback;

typedef struct Player Player;
typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Player *, s32, s32, s32, s32);
} PlayerTable;

struct Player {
    u8 pad0[0x14];
    PlayerTable *methods;
    u8 pad18[0x2662 - 0x18];
    u8 f2662;
    u8 pad2663[0x2EF0 - 0x2663];
    s32 moby;
};

extern s32 sce_gs_sync_v(s32);
extern void disc_read_wait(s32 repeat);
extern void screen_fade_to_black(s32, s32);
extern void fill_words(void *, s32, s32);
extern void memory_copy_quads_backward(void *, const void *, u32);
extern void popup_queue_mark_pending(void *q);
extern void message_stop_playback(void);
extern s32 level_chunk_read_second(s32, s32);
extern void level_chunk_register_classes(void);
extern void level_chunk_read_first(s32, s32);
extern s32 level_chunk_read_file(s32);
extern void level_header_load(void);
extern void func_00489458(s32);
extern s32 disc_read_wait_update_streams(s32 a0);
extern s32 voice_streams_stop_all(void *manager, s32 wait, s32 timeout, void *callback, void *user);
extern u32 voice_stream_request(s32 a0, s32 a1, s32 a2, u32 a3, s32 a4);
extern s32 voice_stream_get_state(s32 unused0, s32 id, s32 *out);
extern s32 voice_stream_start(s32 unused0, s32 id);
extern s32 voice_stream_set_gain(void *unused, s64 handle, f32 value);
extern void sound_stream_update_all(s32 arg0, f32 dt);
extern s32 sound_update(void);
extern s32 func_004E2AF8(s32 arg0);
extern void view_instance_lists_reset(void);
extern void func_004E55C0(s32 enabled);
extern void dma_buffer_reset(void);
extern void hero_hide_weapons(Player *hero);

extern unsigned int tip_seen_bits[];
extern u8 game_settings[];
extern s32 audio_group_fade_levels[];
extern s32 *hero_count_ptr;
extern s32 game_state, current_level;
extern f32 frame_delta_seconds;
extern s32 is_online_game;
extern s32 D_0021EDD8;
extern f32 D_0021EE04;
extern s32 D_0021EE08;
extern f32 level_fade_in_progress;
extern Playback music_state_short[];
extern f32 D_2211D0[2];
extern s32 D_2211E0[2];
extern s32 D_2211F0;
extern s32 D_002211F4;
extern u8 fog_color_red_short;
extern u8 fog_color_green_short;
extern u8 fog_color_blue_short;
extern f32 fog_near_distance_short;
extern f32 fog_far_distance_short;
extern f32 fog_near_intensity_short;
extern f32 fog_far_intensity_short;
extern s32 D_2214D0;
extern s32 D_221D84;
extern s32 packet_buffer_size_short;
extern State level_load_state_short;
extern u8 D_23A7C0[];
extern u8 popup_queue_short[];
extern Pool memory_layout_short;
extern Holder dialog_state_short[];
extern u8 D_326880[][0x40];
extern Player *hero_list_short[];

s32 level_load_voice_handle = 0;

/* Sets all six entries of `audio_group_fade_levels` to one value. */
static inline void fill_alpha(s32 value) {
    s32 i;
    for (i = 5; i >= 0; i--)
        audio_group_fade_levels[i] = value;
}

/* `current_level`, lowered by 0x14 when `is_online_game` is clear and D_0021EDD8 is 1. */
static inline s32 current_id(void) {
    s32 id = current_level;
    if (!is_online_game && D_0021EDD8 == 1)
        id -= 0x14;
    return id;
}

/* Loads a chunk of the current level: resets the streaming state, reads the chunk's two parts,
   registers its classes, restarts the music stream and waits until it is ready. */
void level_chunk_load(s32 chunk_id) {
    s32 status;
    s32 chunk_index;
    s32 has_classes;
    s32 read_address;
    u32 size;

    if (*hero_count_ptr >= 2) {
        view_instance_lists_reset();
        D_221D84 = 0x10000;
    }
    if (chunk_id >= 0)
        tip_seen_bits[(u32)chunk_id >> 5] |= 1 << (chunk_id & 0x1F);
    popup_queue_mark_pending(popup_queue_short);
    chunk_index = func_004E2AF8(chunk_id);
    if (chunk_index < 0) {
        fill_alpha(0x400);
        return;
    }
    if (level_load_state_short.f8E == 0) {
        func_00489458(0);
        disc_read_wait_update_streams(0);
    }
    fill_words(&level_load_state_short, 0, 0x230);
    fill_words(D_23A7C0, 0, 0x40);
    {
        u8 *channel = D_326880[0];
        s32 i;
        for (i = 0; i < 7; i++) {
            fill_words(channel, 0, 0x40);
            channel += 0x40;
        }
    }
    D_0021EE08 = 0;
    D_0021EE04 = 1.0f;
    level_load_state_short.chunk_index = chunk_index;
    level_load_state_short.f74 = 0;
    level_load_state_short.f7C = 0;
    screen_fade_to_black(2, 0);
    level_load_state_short.fA0 = (level_load_state_short.fB0 = memory_layout_short.fC) + 0x20000;
    level_load_state_short.fA4 = (level_load_state_short.fB4 = memory_layout_short.f10) + packet_buffer_size_short;
    level_load_state_short.fA8 = 0;
    level_load_state_short.fAC = 0;
    level_load_state_short.fBC = 0;
    level_load_state_short.fB8 = 0;
    packet_buffer_size_short = 0x10000;
    memory_layout_short.f10 = memory_layout_short.fC + 0x10000;
    dma_buffer_reset();
    message_stop_playback();
    {
        s32 i;
        for (i = 0; i < 4; i++) {
            D_2211D0[i] = 1.0f;
            D_2211E0[i] = 0;
        }
    }
    game_state = 2;
    level_load_state_short.saved_fog_red = fog_color_red_short;
    level_load_state_short.saved_fog_green = fog_color_green_short;
    level_load_state_short.saved_fog_blue = fog_color_blue_short;
    level_load_state_short.saved_fog_near_distance = fog_near_distance_short;
    level_load_state_short.saved_fog_far_distance = fog_far_distance_short;
    level_load_state_short.saved_fog_near_intensity = fog_near_intensity_short;
    level_load_state_short.saved_fog_far_intensity = fog_far_intensity_short;
    level_fade_in_progress = 0.0f;
    if (!is_online_game) {
        s32 i = 0;
        Player *player = hero_list_short[0];
        do {
            if (player && player->moby) {
                player->methods->f3C(player, 0x63, 2, 0, 1);
                player->f2662 = 1;
                hero_hide_weapons(player);
            }
            i++;
            player = hero_list_short[i];
        } while (i < 10);
    }
    if (dialog_state_short[0].f8)
        dialog_state_short[0].f8->f34 |= 1;
    D_2211F0 = 1;
    D_002211F4 = 0x34;
    if (music_state_short[0].f4)
        disc_read_wait_update_streams(1);
    if (game_settings[6])
        level_chunk_read_first(current_id(), chunk_index);
    has_classes = level_chunk_read_second(current_id(), chunk_index);
    {
        s32 q = level_load_state_short.fA0;
        level_load_state_short.fA8 = q;
        level_load_state_short.fAC = q + 0x28000;
        level_load_state_short.fA0 = q + 0x28000;
    }
    disc_read_wait(1);
    level_chunk_read_file(0);
    disc_read_wait(1);
    if (has_classes)
        level_chunk_register_classes();
    func_004E55C0(1);
    if (music_state_short[0].f4)
        disc_read_wait_update_streams(1);
    level_load_state_short.fAC = level_load_state_short.fA0;
    level_header_load();
    level_load_state_short.fAC = level_load_state_short.fA4 - (level_load_state_short.fCC << 11);
    size = level_load_state_short.fCE << 11;
    read_address = level_load_state_short.fA8;
    level_load_state_short.fA8 = level_load_state_short.fAC - size;
    level_load_state_short.fA4 = level_load_state_short.fA8;
    memory_copy_quads_backward((void *)level_load_state_short.fA8, (const void *)read_address, size);
    level_header_load();
    packet_buffer_size_short = ((level_load_state_short.fA4 - memory_layout_short.fC) >> 1) & 0xFFFFFFF0;
    memory_layout_short.f10 = memory_layout_short.fC + packet_buffer_size_short;
    dma_buffer_reset();
    voice_streams_stop_all(&D_2214D0, 1, 0x12C, 0, 0);
    level_load_voice_handle = voice_stream_request((s32)&D_2214D0, level_load_state_short.chunk_index, 3, 0, 0);
    {
        s32 i;
        for (i = 5; i >= 0; i--)
            audio_group_fade_levels[i] = 0x400;
    }
    {
        s32 i = 0;
        do {
            sound_update();
            sce_gs_sync_v(0);
            if (i++ > 300)
                break;
            voice_stream_get_state((s32)&D_2214D0, level_load_voice_handle, &status);
        } while (status != 4);
    }
    voice_stream_set_gain(&D_2214D0, level_load_voice_handle, 0.75f);
    level_load_state_short.f88 = 0;
    voice_stream_start((s32)&D_2214D0, level_load_voice_handle);
    sound_stream_update_all((s32)&D_2214D0, frame_delta_seconds);
    level_chunk_read_file(1);
    {
        s32 i;
        for (i = 0; level_load_state_short.f88 < i; i--)
            sce_gs_sync_v(0);
    }
}
