#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_005B0ED8(s32, s32, s32, s32);
extern void gs_upload_image_blocks_level(s32, s32, s32);
extern s32 screen_captured_image_address[];
extern s32 game_state;
extern s32 vram_frame_buffer_address[];
extern s32 D_001D3F44[];

/* While the game state is 3 and `screen_captured_image_address` is set, uploads that image buffer back to GS memory
   and calls func_L00_005B0ED8. */
void screen_captured_image_restore(void) {
    if (screen_captured_image_address[0] != 0 && game_state == 3) {
        gs_upload_image_blocks_level(screen_captured_image_address[0], vram_frame_buffer_address[0], D_001D3F44[0] << 11);
        func_L00_005B0ED8(0, 0, 0, 0x60);
    }
}
