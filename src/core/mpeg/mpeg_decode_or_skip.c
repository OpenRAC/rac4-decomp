/* cflags: -G0 */
/* C adapted from rac3-decomp func_00135E40 (NTSC-U func_00135E40, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

typedef struct { u8 pad[0x184]; s32 x184; } MpegDecoder;
typedef struct { u8 pad[0x40]; MpegDecoder *x40; } Mpeg;
extern void func_00141D58(Mpeg *, s32, s32);
extern void func_00141EC8(Mpeg *, s32, s32);
/* Decodes the current picture: as a frame picture when the picture structure is 3, otherwise as
   a pair of field pictures. */
void mpeg_decode_or_skip(Mpeg *mpeg, s32 b, s32 c) {
    if (mpeg->x40->x184 != 3) {
        func_00141EC8(mpeg, b, c);
    } else {
        func_00141D58(mpeg, b, c);
    }
}
