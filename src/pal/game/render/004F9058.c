#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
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
extern u64 D_0020C740[];
extern s32 D_0021DF94, D_0021DFA0, D_0021DF54;
extern s32 D_00222074;
extern void copy_buffer_256(u64 **, s32, s32);
extern void blur_buffer_256(u64 **, s32, s32);
/* Builds the display list of the screen blur: one plain copy when the blur level is 4, otherwise
   one blur pass per level. It stores the list's size and which buffer holds the result, and
   builds nothing when the effect is off. */
void func_004F9058(void)
{
    u64 *list_start = D_0020C740;
    u64 *cursor = list_start;
    s32 i;
    if (!level_render_settings[0x57] && *(s8 *)(level_render_settings + 0x62) == -1) {
        D_0021DF54 = 0;
        D_00222074 = D_0021DF94;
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
        copy_buffer_256(&cursor, D_0021DF94, D_0021DFA0);
        D_00222074 = D_0021DFA0;
    } else {
        for (i = 0; i < *(s32 *)(level_render_settings + 0x50); ++i)
            blur_buffer_256(&cursor, D_0021DF94, D_0021DFA0);
        D_00222074 = D_0021DF94;
    }
    D_0021DF54 = (s32)((u32)cursor - (u32)list_start);
}
