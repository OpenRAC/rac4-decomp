#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    char pad[4];
    u32 background_color;
    s64 background_blend;
} OverlayBandStyle;
typedef struct {
    char pad[0x150];
    s16 frame_width;
    s16 frame_height;
} DisplaySettings;
extern s32 vram_layout_short[];
extern DisplaySettings display_settings_short[];
extern void func_L00_005B1178(s32, s32, s32, s32, u64);
extern void func_L00_00679210(s32, u64, s32);

/* Draws one banded region from a descriptor, bracketed by two command writes. */
void screen_overlay_region_draw(OverlayBandStyle *arg0) {
    if (arg0->background_blend != 0) {
        func_L00_00679210(0x42, arg0->background_blend & 0xFF000000FFULL, 0);
    }
    if (arg0->background_color & 0xFF000000) {
        func_L00_00679210(0x4E, (vram_layout_short[2] >> 13) | 0x1000000 | 0x100000000ULL, 0);
        func_L00_005B1178(0, display_settings_short->frame_height, 0, display_settings_short->frame_width, arg0->background_color);
        func_L00_00679210(0x4E, 0x1000000 | (vram_layout_short[2] >> 13), 0);
    }
    if (arg0->background_blend != 0) {
        func_L00_00679210(0x42, 0x8000000044ULL, 0);
    }
}
