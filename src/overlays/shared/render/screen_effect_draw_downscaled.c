#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct DownscaleRect { u8 pad0[0x18]; s32 f18; s32 f1C; u8 pad20[0x14]; s32 f34; s32 f38; s32 f3C; s32 f40; } DownscaleRect;
extern DownscaleRect screen_downscale_rect;
extern u8 D_00336100[];
extern s32 D_0021DF10;
extern s32 screen_effect_source_address;
extern void func_L00_0068FE60(void);
extern void func_L00_006900F8(s32, void *);
extern void func_L00_00690980(s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Calls func_L00_0068FE60, then func_L00_006900F8 on the buffer at D_0021DF10, then passes the
   texture `screen_effect_source_address` and the rectangle of `screen_downscale_rect` in sixteenths of a pixel to
   func_L00_00690980. */
void screen_effect_draw_downscaled(void) {
    func_L00_0068FE60();
    func_L00_006900F8(D_0021DF10, D_00336100);
    func_L00_00690980(screen_effect_source_address, screen_downscale_rect.f18, screen_downscale_rect.f1C,
        screen_downscale_rect.f34 << 4, screen_downscale_rect.f38 << 4, screen_downscale_rect.f3C << 4, screen_downscale_rect.f40 << 4, 0xFFFF, D_0021DF10);
}
