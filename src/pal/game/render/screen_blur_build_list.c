#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
typedef struct State {
    u8 pad0[0x50];
    s32 count;
    u8 pad54[3];
    u8 enabled;
    u8 pad58[10];
    s8 mode;
} State;
extern u8 D_003DC090[];
u8 *level_render_settings = D_003DC090;
extern u64 screen_blur_packet_list[];
extern s32 screen_blur_capture_buffer, screen_blur_history_buffer, screen_blur_list_size;
extern s32 screen_blur_source_buffer;
extern void copy_buffer_256(u64 **, s32, s32);
extern void blur_buffer_256(u64 **, s32, s32);
/* Builds the display list of the screen blur: one plain copy when the blur level is 4, otherwise
   one blur pass per level. It stores the list's size and which buffer holds the result, and
   builds nothing when the effect is off. */
void screen_blur_build_list(void)
{
    u64 *list_start = screen_blur_packet_list;
    u64 *cursor = list_start;
    s32 i;
    if (!level_render_settings[0x57] && *(s8 *)(level_render_settings + 0x62) == -1) {
        screen_blur_list_size = 0;
        screen_blur_source_buffer = screen_blur_capture_buffer;
        return;
    }
    *cursor++ = 0x1000000000000005ULL;
    *cursor++ = 0xE;
    *cursor++ = 0;
    *cursor++ = 0x3F;
    *cursor++ = 0xA0000000A0ULL;
    *cursor++ = 0x19;
    *cursor++ = 0x100000000ULL;
    *cursor++ = 0x4F;
    *cursor++ = 0x60;
    *cursor++ = 0x15;
    *cursor++ = 5;
    *cursor++ = 9;
    *(s32 *)(level_render_settings + 0x50) = *(s32 *)(level_render_settings + 0x50) < 5 ? *(s32 *)(level_render_settings + 0x50) : 4;
    if (*(s32 *)(level_render_settings + 0x50) == 4) {
        copy_buffer_256(&cursor, screen_blur_capture_buffer, screen_blur_history_buffer);
        screen_blur_source_buffer = screen_blur_history_buffer;
    } else {
        for (i = 0; i < *(s32 *)(level_render_settings + 0x50); ++i)
            blur_buffer_256(&cursor, screen_blur_capture_buffer, screen_blur_history_buffer);
        screen_blur_source_buffer = screen_blur_capture_buffer;
    }
    screen_blur_list_size = (s32)((u32)cursor - (u32)list_start);
}
