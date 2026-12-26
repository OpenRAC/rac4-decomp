/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x63];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 pad67[0x29];
    union {
        s32 word;
        u8 byte[4];
    } layer_colors[2];
    u8 pad98[0x58];
    s16 distant_frames_min;
    s16 distant_frames_max;
    s16 strike_frames_min;
    s16 strike_frames_max;
    f32 repeat_chance;
    s16 repeat_frames_min;
    s16 repeat_frames_max;
} LightningSettings;

typedef struct {
    u8 pad0[0x48];
    void (*f48)(f32, f32, s32);
} ThunderSound;

extern LightningSettings D_004CD750__pal;
extern LightningSettings D_004CE86C;
LightningSettings *active_screen_layer_settings = &D_004CD750__pal;
f32 sky_lightning_layer_gains[2] = {0.5f, 0.25f};
f32 sky_lightning_strong_layer_gains[2] = {2.0f, 1.0f};
s32 sky_lightning_max_repeats = 3;
s32 sky_lightning_alternate_max_repeats = 4;
extern s32 game_frame_count;
extern s32 sky_lightning_next_distant_frame;
extern s32 sky_lightning_next_strike_frame;
extern s32 D_002231E4;
extern s32 sky_lightning_update_frame;
extern s32 lightning_phase;
extern f32 lightning_level;
extern f32 lightning_peak;
extern f32 sky_lightning_flash_rate;
extern s32 lightning_repeat_count;
extern u8 screen_tint_red;
extern u8 screen_tint_green;
extern u8 screen_tint_blue;
extern u8 screen_tint_alpha;
extern s32 sky_layer_colors[2];
extern f32 D_00223214__pal;
extern f32 sky_lightning_flash_strength[1];
extern ThunderSound *class_vtable_get_kind0(s32, s32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern s32 lerp_int(s32, s32, f32);

static __inline__ f32 smaller(f32 a, f32 b) {
    return b < a ? b : a;
}
static __inline__ f32 larger(f32 a, f32 b) {
    return b > a ? b : a;
}

/* A color channel at most 255. */
static __inline__ s32 capped(s32 value) {
    return value < 256 ? value : 255;
}

/* Runs the lightning of a sky: picks the time and the strength of the next flash, plays its thunder, lets the flash rise and fade, and brightens the colors of the sky with it. */
void sky_lightning_update(void) {
    s32 color[4];
    f32 flash_strength, flash;
    s32 is_strike, max_repeats, channel;
    s32 i, j;
    ThunderSound *sound;

    if (active_screen_layer_settings->distant_frames_max != 0 && sky_lightning_update_frame < game_frame_count) {
        sky_lightning_update_frame = game_frame_count;
        if (sky_lightning_next_distant_frame < game_frame_count || sky_lightning_next_strike_frame < game_frame_count) {
            if (sky_lightning_next_strike_frame < game_frame_count) {
                flash_strength = rand_range_pal(0.7f, 1.0f);
                sky_lightning_flash_strength[0] = flash_strength;
                max_repeats = active_screen_layer_settings == &D_004CE86C ? sky_lightning_alternate_max_repeats : sky_lightning_max_repeats;
                if (rand_range_pal(0.0f, 1.0f) < active_screen_layer_settings->repeat_chance && lightning_repeat_count < max_repeats) {
                    sky_lightning_next_strike_frame = game_frame_count + rand_int_pal(active_screen_layer_settings->repeat_frames_min, active_screen_layer_settings->repeat_frames_max);
                    lightning_repeat_count++;
                } else {
                    sky_lightning_next_strike_frame = game_frame_count + rand_int_pal(active_screen_layer_settings->strike_frames_min, active_screen_layer_settings->strike_frames_max);
                    lightning_repeat_count = 0;
                }
                is_strike = 1;
            } else {
                flash_strength = rand_range_pal(0.3f, 0.5f);
                is_strike = 0;
                sky_lightning_flash_strength[0] = flash_strength;
                sky_lightning_next_distant_frame = game_frame_count + rand_int_pal(active_screen_layer_settings->distant_frames_min, active_screen_layer_settings->distant_frames_max);
            }
            if (lightning_phase == 1) {
                lightning_peak = smaller(lightning_peak + flash_strength * 0.5f, 1.0f);
                sky_lightning_flash_rate = larger(sky_lightning_flash_rate * 0.75f, 0.75f);
            } else if (lightning_phase == -1) {
                lightning_phase = 1;
                if (lightning_level < flash_strength) {
                    lightning_peak = smaller(flash_strength + lightning_level * 0.5f, 1.0f);
                    sky_lightning_flash_rate = rand_range_pal(0.75f, 1.25f);
                } else {
                    lightning_peak = smaller(lightning_level + flash_strength * 0.5f, 1.0f);
                    sky_lightning_flash_rate = larger(sky_lightning_flash_rate * 0.75f, 0.75f);
                }
            } else {
                lightning_phase = 1;
                lightning_peak = flash_strength;
                sky_lightning_flash_rate = rand_range_pal(0.75f, 1.25f);
            }
            sound = class_vtable_get_kind0(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(flash_strength, sky_lightning_flash_rate, is_strike);
            }
        } else if (D_002231E4 < game_frame_count) {
            f32 volume, pitch;

            volume = rand_range_pal(0.2f, 0.5f);
            pitch = rand_range_pal(0.75f, 1.25f);
            D_002231E4 = game_frame_count + rand_int_pal(active_screen_layer_settings->distant_frames_min, active_screen_layer_settings->distant_frames_max);
            sound = class_vtable_get_kind0(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(volume, pitch, 0);
            }
        }
        if (lightning_phase == 1) {
            lightning_level += lightning_peak * (sky_lightning_flash_rate * 0.13078438f);
            if (lightning_level >= lightning_peak) {
                lightning_level = lightning_peak;
                lightning_phase = -1;
            }
        } else if (lightning_phase == -1) {
            lightning_level -= larger(lightning_level * (sky_lightning_flash_rate * 0.052982014f), -0.012f);
            if (lightning_level <= 0.0f) {
                lightning_level = 0.0f;
                lightning_phase = 0;
            }
        }
    }
    if (lightning_phase != 0 && lightning_level > 0.5f) {
        f32 *gains;
        f32 scale = 1.5f;

        if (active_screen_layer_settings == &D_004CE86C) {
            scale = 2.0f;
        }
        flash = (lightning_level - 0.5f) * 2.0f * D_00223214__pal;
        channel = lerp_int(active_screen_layer_settings->red, active_screen_layer_settings->red * scale, flash);
        screen_tint_red = capped(channel);
        channel = lerp_int(active_screen_layer_settings->green, active_screen_layer_settings->green * scale, flash);
        screen_tint_green = capped(channel);
        channel = lerp_int(active_screen_layer_settings->blue, active_screen_layer_settings->blue * scale, flash);
        screen_tint_blue = capped(channel);
        if (active_screen_layer_settings == &D_004CE86C) {
            if (flash < 0.25f) {
                screen_tint_alpha = active_screen_layer_settings->alpha;
            } else {
                f32 rest = 0.75f;

                flash = (flash - 0.25f) / rest;
                screen_tint_alpha = lerp_int(active_screen_layer_settings->alpha, 255, flash * (flash * flash * flash));
            }
            gains = sky_lightning_strong_layer_gains;
        } else {
            screen_tint_alpha = active_screen_layer_settings->alpha;
            gains = sky_lightning_layer_gains;
        }
        for (i = 0; i < 2; i++) {
            s32 *words = (s32 *)active_screen_layer_settings->layer_colors;
            u8 *bytes = (u8 *)((u32)words + (i << 2));

            flash = (lightning_level - 0.5f) * 2.0f * gains[i] + 1.0f;
            color[3] = bytes[3];
            color[2] = bytes[2];
            color[1] = bytes[1];
            color[0] = bytes[0];
            for (j = 0; j < 4; j++) {
                color[j] = capped(color[j] * flash);
            }
            sky_layer_colors[i] = (color[3] << 24) | (color[2] << 16) | (color[1] << 8) | color[0];
        }
    } else {
        screen_tint_red = active_screen_layer_settings->red;
        screen_tint_green = active_screen_layer_settings->green;
        screen_tint_blue = active_screen_layer_settings->blue;
        screen_tint_alpha = active_screen_layer_settings->alpha;
        sky_layer_colors[0] = active_screen_layer_settings->layer_colors[0].word;
        sky_layer_colors[1] = active_screen_layer_settings->layer_colors[1].word;
    }
}
