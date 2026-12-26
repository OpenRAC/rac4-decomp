/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x228];
    f32 f228;
    f32 f22C;
    u8 pad230[8];
    f32 f238;
    f32 f23C;
    u8 pad240[0x10];
    s32 value250;
    s32 value254;
    s32 value258;
} Global_L01_00405040;

extern Global_L01_00405040 view_fog;
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_distance;
extern f32 level_fog_far_distance;
extern f32 level_fog_near_value;
extern f32 level_fog_far_value;
extern s32 timer_tick_pal(s32 *);
extern void view_setup_projection(void);

void blast_fog_flash_update(u8 *object) {
    if (*(s32 *)(object + 0x4C) > 0) {
        f32 t;
        f32 r;
        f32 g;
        f32 b;
        f32 a228;
        f32 a22C;
        f32 a238;
        f32 a23C;
        timer_tick_pal((s32 *)(object + 0x4C));
        t = (f32)*(s32 *)(object + 0x4C) / 25.0f;
        r = level_fog_red;
        g = level_fog_green;
        b = level_fog_blue;
        a228 = level_fog_near_distance;
        a22C = level_fog_far_distance;
        a238 = level_fog_near_value;
        a23C = level_fog_far_value;
        view_fog.value250 = r + (255.0f - r) * t;
        view_fog.value254 = g + (255.0f - g) * t;
        view_fog.value258 = b + (255.0f - b) * t;
        view_fog.f228 = a228 + (0.0f - a228) * t;
        a22C += (*(f32 *)(object + 0x48) * 1024.0f * 0.4f - a22C) * t;
        view_fog.f238 = a238 + (255.0f - a238) * t;
        view_fog.f23C = a23C + (100.0f - a23C) * t;
        view_fog.f22C = a22C;
        view_setup_projection();
    }
}
