/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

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

extern LightningSettings D_004CD450;
extern LightningSettings D_004CE56C;
LightningSettings *D_002202F8 = &D_004CD450;
f32 D_00220310[2] = {0.5f, 0.25f};
f32 D_00220318[2] = {2.0f, 1.0f};
s32 D_00220320 = 3;
s32 D_00220324 = 4;
extern s32 game_frame_count;
extern s32 D_002230DC;
extern s32 D_002230E0;
extern s32 D_002230E4;
extern s32 D_002230E8;
extern s32 lightning_phase;
extern f32 lightning_level;
extern f32 lightning_peak;
extern f32 D_002230F8;
extern s32 lightning_repeat_count;
extern u8 D_00223100;
extern u8 D_00223101;
extern u8 D_00223102;
extern u8 D_00223103;
extern s32 sky_layer_colors[2];
extern f32 D_00223114;
extern f32 D_00223118[1];
extern ThunderSound *class_vtable_get_kind0(s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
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

    if (D_002202F8->distant_frames_max != 0 && D_002230E8 < game_frame_count) {
        D_002230E8 = game_frame_count;
        if (D_002230DC < game_frame_count || D_002230E0 < game_frame_count) {
            if (D_002230E0 < game_frame_count) {
                flash_strength = rand_range(0.7f, 1.0f);
                D_00223118[0] = flash_strength;
                max_repeats = D_002202F8 == &D_004CE56C ? D_00220324 : D_00220320;
                if (rand_range(0.0f, 1.0f) < D_002202F8->repeat_chance && lightning_repeat_count < max_repeats) {
                    D_002230E0 = game_frame_count + rand_int(D_002202F8->repeat_frames_min, D_002202F8->repeat_frames_max);
                    lightning_repeat_count++;
                } else {
                    D_002230E0 = game_frame_count + rand_int(D_002202F8->strike_frames_min, D_002202F8->strike_frames_max);
                    lightning_repeat_count = 0;
                }
                is_strike = 1;
            } else {
                flash_strength = rand_range(0.3f, 0.5f);
                is_strike = 0;
                D_00223118[0] = flash_strength;
                D_002230DC = game_frame_count + rand_int(D_002202F8->distant_frames_min, D_002202F8->distant_frames_max);
            }
            if (lightning_phase == 1) {
                lightning_peak = smaller(lightning_peak + flash_strength * 0.5f, 1.0f);
                D_002230F8 = larger(D_002230F8 * 0.75f, 0.75f);
            } else if (lightning_phase == -1) {
                lightning_phase = 1;
                if (lightning_level < flash_strength) {
                    lightning_peak = smaller(flash_strength + lightning_level * 0.5f, 1.0f);
                    D_002230F8 = rand_range(0.75f, 1.25f);
                } else {
                    lightning_peak = smaller(lightning_level + flash_strength * 0.5f, 1.0f);
                    D_002230F8 = larger(D_002230F8 * 0.75f, 0.75f);
                }
            } else {
                lightning_phase = 1;
                lightning_peak = flash_strength;
                D_002230F8 = rand_range(0.75f, 1.25f);
            }
            sound = class_vtable_get_kind0(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(flash_strength, D_002230F8, is_strike);
            }
        } else if (D_002230E4 < game_frame_count) {
            f32 volume, pitch;

            volume = rand_range(0.2f, 0.5f);
            pitch = rand_range(0.75f, 1.25f);
            D_002230E4 = game_frame_count + rand_int(D_002202F8->distant_frames_min, D_002202F8->distant_frames_max);
            sound = class_vtable_get_kind0(0x2022, 0x50);
            if (sound != NULL) {
                sound->f48(volume, pitch, 0);
            }
        }
        if (lightning_phase == 1) {
            lightning_level += lightning_peak * (D_002230F8 * 0.175f);
            if (lightning_level >= lightning_peak) {
                lightning_level = lightning_peak;
                lightning_phase = -1;
            }
        } else if (lightning_phase == -1) {
            lightning_level -= larger(lightning_level * (D_002230F8 * 0.075f), -0.01f);
            if (lightning_level <= 0.0f) {
                lightning_level = 0.0f;
                lightning_phase = 0;
            }
        }
    }
    if (lightning_phase != 0 && lightning_level > 0.5f) {
        f32 *gains;
        f32 scale = 1.5f;

        if (D_002202F8 == &D_004CE56C) {
            scale = 2.0f;
        }
        flash = (lightning_level - 0.5f) * 2.0f * D_00223114;
        channel = lerp_int(D_002202F8->red, D_002202F8->red * scale, flash);
        D_00223100 = capped(channel);
        channel = lerp_int(D_002202F8->green, D_002202F8->green * scale, flash);
        D_00223101 = capped(channel);
        channel = lerp_int(D_002202F8->blue, D_002202F8->blue * scale, flash);
        D_00223102 = capped(channel);
        if (D_002202F8 == &D_004CE56C) {
            if (flash < 0.25f) {
                D_00223103 = D_002202F8->alpha;
            } else {
                f32 rest = 0.75f;

                flash = (flash - 0.25f) / rest;
                D_00223103 = lerp_int(D_002202F8->alpha, 255, flash * (flash * flash * flash));
            }
            gains = D_00220318;
        } else {
            D_00223103 = D_002202F8->alpha;
            gains = D_00220310;
        }
        for (i = 0; i < 2; i++) {
            s32 *words = (s32 *)D_002202F8->layer_colors;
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
        D_00223100 = D_002202F8->red;
        D_00223101 = D_002202F8->green;
        D_00223102 = D_002202F8->blue;
        D_00223103 = D_002202F8->alpha;
        sky_layer_colors[0] = D_002202F8->layer_colors[0].word;
        sky_layer_colors[1] = D_002202F8->layer_colors[1].word;
    }
}
