#include "common.h"
#include "names/resident_data.h"

extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern s32 game_frame_count;
extern s16 D_24788C[];

/* Has the boss say one of six lines when at least 3600 frames passed since this set and 900
   since any line, and no message is queued. */
void func_L15_004D6A00(u8 *moby) {
    u8 *vars;
    s32 line;

    vars = *(u8 **)(moby + 0xAC);
    if ((game_frame_count - 0xE10) >= *(s32 *)(vars + 0x228) && (game_frame_count - 0x384) >= *(s32 *)(vars + 0x21C) && D_24788C[0] == 0) {
        line = func_L15_004D6800((s32 *)(vars + 0x22C), 6, 0x2B00, 0x2B05, 0x2B2B, 0x2B2D, 0x2B3E, 0x2B42);
        *(s32 *)(vars + 0x218) = line;
        if (line >= 0) {
            *(s32 *)(vars + 0x228) = game_frame_count;
            *(s32 *)(vars + 0x21C) = game_frame_count;
            func_L00_005C9638(*(s16 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
