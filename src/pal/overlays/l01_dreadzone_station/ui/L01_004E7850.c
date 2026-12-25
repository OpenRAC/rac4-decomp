/* cflags: -fno-sched-interblock */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

extern u8 *hero_pointers[10];
extern s32 game_frame_count;
extern s32 D_00223E58;
extern char D_002224C8[];
extern char D_0039FCC8[];
extern char D_003B33F0[];
extern void gui_context_select(s32);
extern const char *func_0045E850(s32 id);
extern s32 func_L00_006A0AF8(s32, const char *);
extern void func_L01_005DBFA0(s32 a0, const char *a1, s32 a2);
extern s32 libc_sprintf(char *destination, const char *format, ...);

void func_L01_004E7850(u8 *moby) {
    f32 *vars = *(f32 **)(moby + 0xAC);
    s32 i;
    s32 total_seconds;
    s32 r;
    f32 k200 = 200.0f;
    f32 half = 0.5f;
    f32 percent_scale = 100.0f;

    u8 **hero_slot = hero_pointers;
    u8 *hero = *hero_slot;

    for (i = 0; i < 10; hero_slot++, i++, hero = *hero_slot) {
        if (hero != 0) {
        gui_context_select(i);
        total_seconds = game_frame_count;
        r = total_seconds % 200;
        if ((f32)r / k200 < half) {
            func_L00_006A0AF8(0xE0007, func_0045E850(0x3510));
            libc_sprintf((char *)&D_00223E58, D_002224C8, (s32)(vars[0] * percent_scale));
            func_L00_006A0AF8(0xE0008, (char *)&D_00223E58);
        } else {
            s32 frames = *(s32 *)(*(u8 **)(*(u8 **)((u8 *)vars + 0xC) + 0xAC) + 0xAC);
            func_L01_005DBFA0(0, func_0045E850(0x255D), frames);
            total_seconds = frames / 50;
            libc_sprintf(D_0039FCC8, D_003B33F0, total_seconds / 60, total_seconds - total_seconds / 60 * 60, (frames - total_seconds * 50) * 2);
            func_L00_006A0AF8(0xE0008, D_0039FCC8);
        }
        }
    }
}
