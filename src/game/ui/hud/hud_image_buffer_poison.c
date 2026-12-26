#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

s32 libc_memset(s32, s32, s32);
extern s32 hud_image_buffer_memory_short_view[];
#define D_23ABC4 (D_23ABC4_[0])

/* Fills the 0x40000 bytes at the pointer in `hud_image_buffer_memory` with the byte 0xEF, the low byte of
   0xDEADBEEF. */
void hud_image_buffer_poison(void) {
    libc_memset(hud_image_buffer_memory_short, 0xDEADBEEF, 0x40000);
}
