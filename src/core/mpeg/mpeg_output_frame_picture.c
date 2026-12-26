/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/136360.c (func_00136360). */
/* libmpeg: frame picture done (time stamps, flags, buffer size check, output); 2.9-ee-991111 */
typedef struct {
    u8 pad0[4];
    int width;
    int height;
    int mb_width;
    int mb_height;
    u8 pad14[4];
    long pts;
    long dts;
    int state;
    int coding_type;
    int structure;
    int progressive_sequence;
    int progressive_frame;
    int top_field_first;
    int repeat_first_field;
    int first_horizontal_offset;
    int second_horizontal_offset;
    int third_horizontal_offset;
    int first_vertical_offset;
    int second_vertical_offset;
    int third_vertical_offset;
    int display_width;
    int display_height;
} Picture;
typedef struct {
    long a;
    long b;
    long c;
} PictureTimes;
typedef struct {
    u8 pad0[0x10];
    PictureTimes ts[2];
} PictureOutput;
typedef struct {
    u8 pad0[8];
    int output_state;
    u8 padC[0x8C - 0xC];
    int interpolate_time_stamps;
    long frame_duration;
    int last_pts;
    int rounding_count;
    long last_field_count;
    u8 padA8[0xC0 - 0xA8];
    int first_output_index;
    int convert_output;
    int first_horizontal_offset;
    int second_horizontal_offset;
    int third_horizontal_offset;
    int first_vertical_offset;
    int second_vertical_offset;
    int third_vertical_offset;
    int display_width;
    int display_height;
    u8 padE8[0xF0 - 0xE8];
    int output_width;
    int output_height;
    int output_max_macroblocks;
    u8 padFC[0x100 - 0xFC];
    long pending_pts;
    int pending_pts_state;
    u8 pad10C[0x128 - 0x10C];
    int picture_index;
    u8 pad12C[0x834 - 0x12C];
    int picture_output;
    u8 pad838[0x868 - 0x838];
    PictureOutput *mpeg;
} MpegDecoder;

static __inline__ void ts_136360(MpegDecoder *s, long *pa, long *pb, long *pc, Picture *in)
{
    int n;
    int odd;
    int b;

    if (s->interpolate_time_stamps && in->pts < 0 && s->last_pts >= 0) {
            n = s->last_field_count;
            b = n & 1;
            { long q = s->frame_duration & 1; long r = s->rounding_count & 1; odd = b & r & q; }
            *pa = s->last_pts + ((int)((s->frame_duration * n) >> 1) + odd);
            if (b & s->frame_duration) {
                s->rounding_count++;
            }
    } else {
        *pa = in->pts;
    }
    if (s->pending_pts_state == 2 && s->pending_pts >= 0) {
        *pa = s->pending_pts;
        s->pending_pts_state = 0;
        s->pending_pts = -1;
    }
    *pb = in->dts;
    *pc = (long)in->progressive_sequence << 8 | (long)in->progressive_frame << 7 | (long)in->top_field_first << 6 | (long)in->repeat_first_field << 5 | (long)in->structure << 3 | in->coding_type;
}

static __inline__ int chk_136360(MpegDecoder *s, Picture *a1)
{
    extern s32 ksnprintf();
    extern char str_too_small_buffer_size_for_x[];
    char buf[0x100];
    int ok;

    if (s->output_height) {
        ok = s->output_width >= a1->width && s->output_height >= a1->height;
    } else {
        ok = s->output_max_macroblocks >= a1->mb_width * a1->mb_height;
    }
    if (!ok) {
        ksnprintf(buf, 0x100, str_too_small_buffer_size_for_x, a1->width, a1->height);
        mpeg_error(s, buf);
    }
    return ok;
}

/* Publishes a decoded frame: stores its time stamps and flags in the output information, checks
   the output buffer size, then converts or copies the picture. */
void mpeg_output_frame_picture(MpegDecoder *decoder, Picture *picture)
{
    extern void mpeg_convert_picture();
    extern void mpeg_copy_picture();
    extern u32 D_00167D80[];

    ts_136360(decoder, &decoder->mpeg->ts[0].a, &decoder->mpeg->ts[0].b, &decoder->mpeg->ts[0].c, picture);
    decoder->last_pts = decoder->mpeg->ts[0].a;
    decoder->last_field_count = D_00167D80[(int)(decoder->mpeg->ts[0].c >> 5) & 0xF];
    decoder->display_width = picture->display_width;
    decoder->display_height = picture->display_height;
    decoder->first_horizontal_offset = picture->first_horizontal_offset;
    decoder->second_horizontal_offset = picture->second_horizontal_offset;
    decoder->third_horizontal_offset = picture->third_horizontal_offset;
    decoder->first_vertical_offset = picture->first_vertical_offset;
    decoder->second_vertical_offset = picture->second_vertical_offset;
    decoder->third_vertical_offset = picture->third_vertical_offset;
    if (chk_136360(decoder, picture) && picture->state == 1) {
        if (decoder->convert_output) {
            mpeg_convert_picture(decoder, picture);
        } else {
            mpeg_copy_picture(decoder, picture);
        }
        if (decoder->output_state != 2) {
            decoder->output_state = 2;
            decoder->first_output_index = decoder->picture_index;
        }
        decoder->picture_output = 1;
    }
}
