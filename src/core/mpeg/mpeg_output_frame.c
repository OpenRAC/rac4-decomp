/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

typedef struct MpegDecoder {
    u8 prefix[0x108];
    s32 status;
    u8 unknown10C[0x54];
    s32 kind;
    u8 unknown164[0x20];
    s32 format;
    u8 unknown188[0x40];
    void *block1C8;
    void *block1CC;
    void *block1D0;
    void *block1D4;
    void *block1D8;
    void *block1DC;
    void *block1E0;
    void *block1E4;
    void *block1E8;
    void *block1EC;
    void *block1F0;
    void *block1F4;
} MpegDecoder;

extern void mpeg_output_frame_picture(MpegDecoder *state, void *block, s32 index);
extern void mpeg_output_field_pair(MpegDecoder *state, void *first, void *second, s32 index);

/* When `enabled`, outputs the frame or field pair for the given picture number, choosing buffers
   by picture type, then advances the status from 1 to 2. */
void mpeg_output_frame(MpegDecoder *state, s32 picture_number, s32 enabled)
{
    if (enabled) {
        if (state->format == 3) {
            void *block = state->kind == 3 ? state->block1D4 : state->block1C8;
            mpeg_output_frame_picture(state, block, (s32)((u32)picture_number - 1u));
        } else {
            void *first;
            void *second;

            if (state->kind == 3) {
                first = state->block1E4;
                second = state->block1F4;
            } else {
                first = state->block1D8;
                second = state->block1E8;
            }
            mpeg_output_field_pair(state, first, second, (s32)((u32)picture_number - 1u));
        }
    }
    if (state->status == 1) {
        state->status = 2;
    }
}
