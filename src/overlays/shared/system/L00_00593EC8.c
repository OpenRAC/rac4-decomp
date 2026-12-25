#include "common.h"
#include "names/level_00.h"
#include "names/resident_data.h"

extern void func_001634A8(s32 repeat);
extern u32 func_00163808(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 *hero_count_ptr;
extern u8 split_screen_image_buffer[];
extern u8 D_001C2040[];

/* With three local players it reads one picture from disc into a buffer; with two it reads two
   pictures into two parts of the buffer. Each read blocks until done. */
void func_L00_00593EC8(void) {
    s32 player_count = *hero_count_ptr;

    if (player_count == 3) {
        u8 *toc;
        func_001634A8(1);
        toc = D_001C2040;
        func_00163808(0, (u32)split_screen_image_buffer, *(s32 *)(toc + 0xBB08) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBB0C), 0, 0, 0);
    } else if (player_count == 2) {
        u8 *toc;
        func_001634A8(1);
        toc = D_001C2040;
        func_00163808(0, (u32)split_screen_image_buffer, *(s32 *)(toc + 0xBA68) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBA6C), 0, 0, 0);
        func_001634A8(1);
        func_00163808(0, (u32)(split_screen_image_buffer + 0x4800), *(s32 *)(toc + 0xBA70) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBA74), 0, 0, 0);
    }
}
