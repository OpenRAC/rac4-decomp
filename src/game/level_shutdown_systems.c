/* cflags: -O2 -G8 -Wuninitialized */
/* PAL donor: src/pal/game/level_shutdown_systems.c at 361872b7d6544fdf22c29ffb2dbf0175e834c990. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"
/* Unknown record spans preserve the observed field offsets. */
typedef struct {
    unsigned char f00[0x18];
    short f18;
    unsigned char f1a[0x1aa];
    int f1c4;
    int f1c8;
    int f1cc;
    int f1d0[5];
    int f1e4;
} Type1;
typedef struct {
    unsigned char f00[7];
    unsigned char f07;
} Type2;
typedef struct {
    int f00[0x24];
    int sound_handles[132];
} SoundSystem;
typedef struct {
    int f00[4];
    unsigned int f10;
} Type4;
extern Type1 memcard_state[];
extern Type2 music_state[];
extern SoundSystem sound_system[];
extern Type4 coll_hit[];
extern unsigned char occlusion_mask[];
extern int is_online_game, game_state, D_0022130C, next_level, current_level;
void fill_words(void *, int, int);
void game_state_request(int, int, int, int, int);
void game_state_apply_pending(void);
void anim_layer_pool_clear(void);
void flush_cache(int);
void snd_queue_command_50(int, int, int, int, int);
void func_00159128(void);
int snd_dispatch_callbacks(void);
void sound_voices_reset(void);
void music_stop_and_wait(void);
void snd_queue_command_06_no_callback(int);
void snd_queue_command_08(void);
void memcard_update(void);
void memcard_screen_update(void);
void memcard_request_clear(int);
int disc_read_wait_update_streams(int);
void voice_headset_update(void);
void net_update(void);
void screen_fade_to_black(int, int);
void level_file_read_start(void);
void disc_read_wait(int);
void gfx_remove_dma_handlers(void);
/* Drains pending resources and waits for active operations before teardown. */
void level_shutdown_systems(void) {
    int i;
    fill_words(occlusion_mask, -1, 128);
    if (is_online_game == 1) {
        game_state_request(6, 2, 0, 0, 0);
        game_state_apply_pending();
    } else
        game_state = 6;
    coll_hit[0].f10 |= 0x80000000;
    if (is_online_game == 0)
        anim_layer_pool_clear();
    flush_cache(0);
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_00159128();
    snd_dispatch_callbacks();
    sound_voices_reset();
    music_stop_and_wait();
    music_state[0].f07 = 1;
    for (i = 0; i < 132; i++) {
        if (sound_system[0].sound_handles[i]) {
            snd_queue_command_06_no_callback(sound_system[0].sound_handles[i]);
            snd_queue_command_08();
            D_0022130C = 0;
            sound_system[0].sound_handles[i] = 0;
        }
    }
    while (memcard_state[0].f1c4 >= 3 || memcard_state[0].f1cc >= 0) {
        memcard_update();
        memcard_screen_update();
    }
    if (memcard_state[0].f1e4)
        memcard_state[0].f1e4 = 0;
    if (memcard_state[0].f18 >= 0)
        memcard_state[0].f18 = -1;
    memcard_request_clear(0);
    music_state[0].f07 = 0;
    disc_read_wait_update_streams(1);
    while (snd_dispatch_callbacks()) {
        if (is_online_game == 1) {
            voice_headset_update();
            net_update();
        }
    }
    music_state[0].f07 = 1;
    screen_fade_to_black(6, 0);
    current_level = next_level;
    level_file_read_start();
    disc_read_wait(1);
    music_state[0].f07 = 0;
    gfx_remove_dma_handlers();
}
