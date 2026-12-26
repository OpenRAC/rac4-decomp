/* cflags: -G0 */
/* C adapted from rac3-decomp func_00135E40 (NTSC-U func_00135E40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0x184]; s32 picture_structure; } MpegDecoder;
typedef struct { u8 pad[0x40]; MpegDecoder *decoder; } Mpeg;
extern void mpeg_decode_frame(Mpeg *, s32, s32);
extern void mpeg_decode_fields(Mpeg *, s32, s32);
/* Decodes the current picture: as a frame picture when the picture structure is 3, otherwise as
   a pair of field pictures. */
void mpeg_decode_or_skip(Mpeg *mpeg, s32 b, s32 c) {
    if (mpeg->decoder->picture_structure != 3) {
        mpeg_decode_fields(mpeg, b, c);
    } else {
        mpeg_decode_frame(mpeg, b, c);
    }
}
