#include "common.h"
#include "names/resident_data.h"

extern s32 func_L15_004D6800(s32 *arg0, s32 arg1, ...);
extern void func_L00_005C9638(s32 a, s32 b, s32 c, void *d, f32 e, f32 f, f32 g, f32 h);
extern s32 game_frame_count;
extern s16 D_24788C[];

/* Has the boss say one of ten lines, at most every 18000 frames and not within 900 of another
   line. */
void func_L15_004D6E48(u8 *moby) {
    u8 *vars;
    s32 line;

    vars = *(u8 **)(moby + 0xAC);
    if (game_frame_count - 0x4650 >= *(s32 *)(vars + 0x248) && game_frame_count - 0x384 >= *(s32 *)(vars + 0x21C) && D_24788C[0] == 0) {
        line = func_L15_004D6800((s32 *)(vars + 0x24C), 0xA, 0x2AFF, 0x2B02, 0x2B03, 0x2B08, 0x2B0A, 0x2B0B, 0x2B0E, 0x2B0F, 0x2B22, 0x2B2F);
        *(s32 *)(vars + 0x218) = line;
        if (line >= 0) {
            *(s32 *)(vars + 0x248) = game_frame_count;
            *(s32 *)(vars + 0x21C) = game_frame_count;
            func_L00_005C9638((s16)*(s32 *)(vars + 0x218), -1, 2, 0, 0.75f, 1.0f, 0.0f, 64.0f);
        }
    }
}
