/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 str_the_second_field_is_missing[];
extern void mpeg_output_frame_picture(void *state, void *block, s32 index);
extern void mpeg_output_field_pair(void *s, void *a1, void *a2, int n);
extern s32 mpeg_error();

/* Finishes a pending block: runs the pending step and updates the byte count. */
s32 mpeg_output_held_picture(u8 *mpeg)
{
    u8 *decoder;
    s32 ret;
    s32 index;

    ret = 0;
    decoder = *(u8 **)(mpeg + 0x40);
    if (*(s32 *)(decoder + 0x4) != 0) {
        if (*(s32 *)(decoder + 0x8) != 0) {
            index = *(s32 *)(decoder + 0x128);
            if (*(s32 *)(decoder + 0x130) != 0) {
                mpeg_error(decoder, (s32)str_the_second_field_is_missing, index);
            } else if (*(s32 *)(decoder + 0x184) == 3) {
                mpeg_output_frame_picture(decoder, *(void **)(decoder + 0x1CC), index - 1);
            } else {
                mpeg_output_field_pair(decoder, *(void **)(decoder + 0x1DC), *(void **)(decoder + 0x1EC), index - 1);
            }
            ret = 1;
            *(s32 *)(decoder + 0x130) = 0;
            *(s32 *)(mpeg + 0x8) = *(s32 *)(decoder + 0x128) - *(s32 *)(decoder + 0xC0);
            *(s32 *)(decoder + 0x4) = 0;
        }
    }
    return ret;
}
