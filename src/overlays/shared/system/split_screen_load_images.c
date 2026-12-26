#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void disc_read_wait(s32 repeat);
extern u32 disc_read_blocking(s32 a0, u32 a1, u32 a2, u32 a3, u32 a4, s32 a5, s32 a6);
extern s32 *hero_count_ptr;
extern u8 split_screen_image_buffer[];
extern u8 disc_file_table[];

/* With three local players it reads one picture from disc into a buffer; with two it reads two
   pictures into two parts of the buffer. Each read blocks until done. */
void split_screen_load_images(void) {
    s32 player_count = *hero_count_ptr;

    if (player_count == 3) {
        u8 *toc;
        disc_read_wait(1);
        toc = disc_file_table;
        disc_read_blocking(0, (u32)split_screen_image_buffer, *(s32 *)(toc + 0xBB08) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBB0C), 0, 0, 0);
    } else if (player_count == 2) {
        u8 *toc;
        disc_read_wait(1);
        toc = disc_file_table;
        disc_read_blocking(0, (u32)split_screen_image_buffer, *(s32 *)(toc + 0xBA68) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBA6C), 0, 0, 0);
        disc_read_wait(1);
        disc_read_blocking(0, (u32)(split_screen_image_buffer + 0x4800), *(s32 *)(toc + 0xBA70) + *(s32 *)(toc + 0xB444),
                      *(s32 *)(toc + 0xBA74), 0, 0, 0);
    }
}
