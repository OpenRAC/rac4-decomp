/* cflags: -O2 -G8 */
#include "common.h"

#include "vu0.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 *display_list_cursor;
extern s32 vram_alloc_base;
extern u8 *D_00221CF4;
extern s32 vram_alloc_ptr;
extern s32 D_00221204;
extern u8 *sprite_state;

/* Reserves a DMA tag in the display list, records the video memory allocation pointer and clears
   the upload flag words of the sky. */
void func_004DEEF8(void) {
    u8 *cursor;
    s32 vram_base;
    int i;

    cursor = display_list_cursor;
    vram_base = vram_alloc_base;
    D_00221CF4 = cursor;
    cursor += 16;
    vram_alloc_ptr = vram_base;
    display_list_cursor = cursor;
    D_00221204 = 0;
    for (i = 0; i < *(s16 *)(sprite_state + 0xC); i++) {
        *(s64 *)(*(u8 **)(sprite_state + 0x10) + i * 16) = 0;
    }
}
