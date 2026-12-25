/* cflags: @divpad -ffast-math */
#include "common.h"
#include "names/level_00.h"

extern void func_00448C68(s32);
extern void func_004E7E58(s32, s32, s32, s32);
extern void func_L00_005AB068(void);
extern void func_L00_005AADD0(s32, f32);
extern void func_L00_005AA528(s32, f32);
extern void func_00449BF8(s32, s32, s32, s32);
extern void func_00448D98(void);

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    s32 f0[2];
    u8 pad8[0x14];
    u16 f1C;
    u8 pad1E[4];
    s16 f22;
    u8 pad24[2];
    s16 f26;
    u8 pad28[4];
    s32 f2C;
    s32 f30;
    s32 f34;
    u8 pad38[0x340];
    s32 f378;
    s32 f37C;
} S_23A740;

typedef struct {
    u8 pad0[0x18];
    s32 f18;
    s32 f1C;
    u8 pad20[0x28];
    s32 f48;
} S_23AAD8;

extern S_23A740 text_screen_state;
extern S_23AAD8 text_screen_pages[];
extern s32 D_001DFCF4[];
extern f32 D_00222190;

s32 D_0021E3D8 __attribute__((weak)) = 0;

/* Draws the paged text screen: the loaded background picture, the title and the current page's
   lines with their slide progress, then a black overlay for fading. With the screen inactive it
   only draws the screen fade. */
void func_L00_005AA0A0(void) {
    s32 i;
    f32 overlay_alpha;

    if (text_screen_state.f26 != 0) {
        func_00448C68(0);
        func_004E7E58(text_screen_state.f0[(s16)(text_screen_state.f1C ^ 1)] + 0x10, D_001DFCF4[0], 0x200, 0x1A0);
        func_L00_005AB068();

        switch (text_screen_pages[text_screen_state.f22].f18) {
            case 0:
                for (i = 0; i < text_screen_pages[text_screen_state.f22].f1C; i++) {
                    f32 progress;
                    s32 frame = text_screen_state.f2C;
                    s32 fade_frames = D_0021E3D8;
                    if (frame < fade_frames) {
                        progress = (f32)frame / (f32)fade_frames;
                    } else {
                        s32 page_frames = text_screen_pages[text_screen_state.f22].f48;
                        if (page_frames - fade_frames < frame) {
                            progress = (f32)(page_frames - frame) / (f32)fade_frames;
                        } else {
                            progress = 1.0f;
                        }
                    }
                    func_L00_005AADD0(i, progress);
                }
                break;

            case 1:
            case 2:
                {
                    s32 j = 0;
                    while (j < text_screen_pages[text_screen_state.f22].f1C) {
                        s32 next = j + 1;
                        f32 progress = 1.0f - ((f32)text_screen_state.f2C - (f32)(text_screen_pages[text_screen_state.f22].f1C - next) * (f32)text_screen_state.f378) / (f32)text_screen_state.f37C;
                        func_L00_005AA528(j, progress);
                        j = next;
                    }
                }
                break;
        }

        overlay_alpha = 0.0f;
        if (text_screen_state.f30 == 0) {
            overlay_alpha = 1.0f;
        } else if (text_screen_state.f34 % 3 == 2 && text_screen_state.f2C < D_0021E3D8) {
            overlay_alpha = 1.0f - (f32)(text_screen_state.f2C - 1) / (f32)D_0021E3D8;
            overlay_alpha = MIN(overlay_alpha, 1.0f);
            overlay_alpha = MAX(overlay_alpha, 0.0f);
        } else if (text_screen_state.f34 % 3 == 0 && text_screen_state.f30 - D_0021E3D8 < text_screen_state.f2C) {
            overlay_alpha = 1.0f - (f32)((text_screen_state.f30 - text_screen_state.f2C) - 1) / (f32)D_0021E3D8;
            overlay_alpha = MIN(overlay_alpha, 1.0f);
            overlay_alpha = MAX(overlay_alpha, 0.0f);
        }

        func_00449BF8(0, 0, 0, (s32)(overlay_alpha * 255.0f));
        func_00448D98();
    } else {
        func_00449BF8(0, 0, 0, (s32)(D_00222190 * 128.0f));
    }
}
