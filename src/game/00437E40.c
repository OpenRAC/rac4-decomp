#include "common.h"
#include "names/game_data.h"

extern s32 level_pack_buffer[];
s32 title_buffer_base_address __attribute__((section(".sbss"))) = 0;
s32 title_buffer_base_ready __attribute__((section(".sbss"))) = 0;

/* On the first call, sets `title_buffer_base_address` to `level_pack_buffer` + 0x900000; returns `title_buffer_base_address`. */
s32 func_00437E40(void) {
    if (title_buffer_base_ready == 0) {
        title_buffer_base_ready = 1;
        title_buffer_base_address = level_pack_buffer[0] + 0x900000;
    }
    return title_buffer_base_address;
}
