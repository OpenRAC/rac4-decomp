#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    u32 background_color;
    u64 background_blend;
    s32 first_band_height;
    u32 first_band_color;
    u64 first_band_blend;
    s32 second_band_height;
    u32 second_band_color;
    u64 second_band_blend;
} OverlayBandStyle;

extern void func_L00_005B1178(s32, s32, s32, s32, u64);
extern void func_L00_00679210(s32, u64, s32);
typedef struct {
    u8 pad[0x150];
    s16 frame_width;
    s16 frame_height;
} DisplaySettings;

extern DisplaySettings display_settings_short[];

OverlayBandStyle *D_0021E3F8 = 0;

// Draws a header row then two bands per step across the row count.
void screen_overlay_bands_draw(void) {
    s32 i;
    s32 n;
    s32 last;

    i = 0;
    n = display_settings_short->frame_height;
    if (D_0021E3F8->background_blend != 0) {
        func_L00_00679210(0x42, D_0021E3F8->background_blend & 0xFF000000FFULL, 0);
    }
    if (D_0021E3F8->background_color & 0xFF000000) {
        func_L00_005B1178(0, n, 0, display_settings_short->frame_width, D_0021E3F8->background_color);
    }
    if (n > 0) {
        last = n - 1;
        do {
            if (D_0021E3F8->first_band_blend != 0) {
                func_L00_00679210(0x42, D_0021E3F8->first_band_blend & 0xFF000000FFULL, 0);
            }
            if (D_0021E3F8->first_band_color & 0xFF000000) {
                func_L00_005B1178(i, (i + D_0021E3F8->first_band_height > last) ? last : i + D_0021E3F8->first_band_height, 0, display_settings_short->frame_width, D_0021E3F8->first_band_color);
            }
            i += D_0021E3F8->first_band_height;
            if (D_0021E3F8->second_band_blend != 0) {
                func_L00_00679210(0x42, D_0021E3F8->second_band_blend & 0xFF000000FFULL, 0);
            }
            if (D_0021E3F8->second_band_color & 0xFF000000) {
                func_L00_005B1178(i, (i + D_0021E3F8->second_band_height > last) ? last : i + D_0021E3F8->second_band_height, 0, display_settings_short->frame_width, D_0021E3F8->second_band_color);
            }
            i += D_0021E3F8->second_band_height;
        } while (i < n);
    }
}
