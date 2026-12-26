/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    s32 sequence_ended;
    u8 pad4[0xA8 - 0x4];
    s32 i_picture_limit;
    s32 p_picture_limit;
    s32 b_picture_limit;
    s32 i_picture_count;
    s32 p_picture_count;
    s32 b_picture_count;
    u8 padC0[0xE8 - 0xC0];
    s32 first_structure;
    u32 output_buffer;
    u8 padF0[0x184 - 0xF0];
    s32 picture_structure;
    u8 pad188[0x834 - 0x188];
    s32 picture_output;
    u8 pad838[0x858 - 0x838];
    s32 is_mpeg2;
    u8 pad85C[0x878 - 0x85C];
    s32 aborted;
} MpegDecoder;
typedef struct {
    u8 pad0[0x40];
    MpegDecoder *decoder;
} Mpeg;

extern char str_image_buffer_needs_to_be_aligned[];
extern char str_need_to_re_setup_libipu_since[];
extern char str_sce_mpeg_get_picture_is_aborted[];
extern void mpeg_error_format(void *s, char *fmt, int x);
extern void kprintf(char *fmt, ...);
extern s32 mpeg_read_headers_until_picture(MpegDecoder *p);
extern s32 mpeg_output_held_picture(u8 *arg0);
/* Both dispatch targets pass a status back through v0. */
extern s32 mpeg_decode_or_skip(Mpeg *p, s32 b, s32 c);

/* Runs `mpeg_read_headers_until_picture` on o->f40 and dispatches each result until done; -1 on error, 1 when finished. */
s32 mpeg_decode_until_output(Mpeg *o)
{
    MpegDecoder *x = o->decoder;
    s32 r = 1;
    s32 res = 0;

    x->sequence_ended = 0;
    if (x->output_buffer & 0x3F) {
        mpeg_error_format(x, str_image_buffer_needs_to_be_aligned, x->output_buffer);
        return -1;
    }
    if (x->aborted != 0) {
        kprintf(str_need_to_re_setup_libipu_since);
        return -1;
    }
    x->picture_output = 0;
    do {
        if (res != -1) {
            do {
                r = mpeg_read_headers_until_picture(x);
                if (r < 0) {
                    return -1;
                }
                if (r == 0) {
                    break;
                }
                if (x->picture_structure == x->first_structure) {
                    break;
                }
            } while (x->is_mpeg2 != 0);
        }
        switch (r) {
        case 0:
            mpeg_output_held_picture((u8 *)o);
            x->sequence_ended = 1;
            break;
        case 1:
            x->b_picture_count = 0;
            x->p_picture_count = 0;
            x->i_picture_count = 0;
            res = mpeg_decode_or_skip(o, 0, x->i_picture_limit);
            x->i_picture_count++;
            break;
        case 2:
            res = mpeg_decode_or_skip(o, x->p_picture_count, x->p_picture_limit);
            x->p_picture_count++;
            break;
        case 3:
        case 4:
            res = mpeg_decode_or_skip(o, x->b_picture_count, x->b_picture_limit);
            x->b_picture_count++;
            break;
        }
        if (x->aborted != 0) {
            kprintf(str_sce_mpeg_get_picture_is_aborted);
            return -1;
        }
        if (x->picture_output != 0) {
            return 1;
        }
    } while (x->sequence_ended == 0);
    return 1;
}
