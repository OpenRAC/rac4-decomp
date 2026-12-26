/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
/* Remap of src/pal/core/mpeg/mpeg_assign_work_buffers.c: US descriptor string is `str_unknown_buff_type` ("Unknown buff
   type."), PAL name `str_too_small` is 0x80 off; register literal kept via a #define alias
   (register literal via #define, per landing rules). */
#define M2CH 0x10002010

typedef struct { u8 pad0[0x5a0]; u32 f5a0, f5a4; u8 pad5a8[0x6e0-0x5a8]; u32 f6e0, f6e4; u8 pad6e8[0x820-0x6e8]; u32 f820; u8 pad824[0xc]; u32 picture_buffer; u8 pad834[0x48]; s32 f87c; } MpegDecoder;

extern char str_unknown_buff_type[];
extern void mpeg_error(MpegDecoder *, char *);

/* Points the two work buffer sets and the picture buffer at the scratchpad or at uncached
   addresses inside the decoder, depending on the mode, and reports an error for an unknown mode. */
void mpeg_assign_work_buffers(MpegDecoder *decoder) {
    *(u32 *)M2CH = (*(u32 *)M2CH & 0xff7fffff) | 0x800000;
    if (decoder->f87c == 0) {
        u32 first_set = 0x70000000;
        u32 picture_buffer = 0x70003600;
        decoder->picture_buffer = picture_buffer;
        decoder->f5a0 = first_set;
        decoder->f5a4 = 0x70001800;
        decoder->f6e0 = 0x70001b00;
        decoder->f6e4 = 0x70003300;
        decoder->f820 = 0;
    } else if (decoder->f87c == 1) {
        decoder->picture_buffer = (u32)decoder + 0xe80;
        decoder->f5a4 = (((u32)decoder + 0x880) & 0x0fffffff) | 0x30000000;
        decoder->f6e4 = (((u32)decoder + 0xb80) & 0x0fffffff) | 0x30000000;
        decoder->f5a0 = 0;
        decoder->f6e0 = 0;
        decoder->f820 = 0;
    } else {
        mpeg_error(decoder, str_unknown_buff_type);
    }
}
