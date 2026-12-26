#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* Clears the 0x80-byte buffer at `occlusion_mask_short` when `occlusion_mode` is 0, or calls `occlusion_update_from_camera` when it is 2. */
extern void occlusion_update_from_camera();
extern void fill_words(void *p, s32 v, s32 n);
extern s32 occlusion_mode;
extern u8 occlusion_mask_short[];

/* Updates the occlusion mask by mode: 0 marks everything visible, 2 computes it from the camera
   position. */
void occlusion_update(void) {
    if (occlusion_mode == 0) {
        fill_words(occlusion_mask_short, -1, 0x80);
    } else if (occlusion_mode == 2) {
        occlusion_update_from_camera();
    }
}
