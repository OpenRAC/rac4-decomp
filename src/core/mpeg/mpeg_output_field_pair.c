/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00136620 (NTSC-U func_00136620, commit 403f30a9) */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 mpeg_error();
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
    u8 padDC[0xE0 - 0xDC];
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
    u8 pad12C[0x184 - 0x12C];
    int picture_structure;
    u8 pad188[0x834 - 0x188];
    int picture_output;
    u8 pad838[0x868 - 0x838];
    PictureOutput *mpeg;
} MpegDecoder;
extern char str_too_small_buffer_size_for_x[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture();
void mpeg_copy_picture();

static inline void var1(MpegDecoder *s, long *pa, long *pb, long *pc, Picture *in)
{
    long t;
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

static inline int var2(MpegDecoder *s, Picture *a1)
{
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

/* Publishes a pair of field pictures: stores time stamps and flags for both fields, checks the
   buffer size, then outputs them as one double-height picture. */
void mpeg_output_field_pair(MpegDecoder *decoder, Picture *first, Picture *second, int n)
{
    int var3;
    Picture *top_field;
    Picture *bottom_field;

    var3 = 0;
    if (decoder->picture_structure == 2) {
        top_field = first;
        bottom_field = second;
        var3 = 0x40;
    } else {
        top_field = second;
        bottom_field = first;
    }
    var1(decoder, &decoder->mpeg->ts[0].a, &decoder->mpeg->ts[0].b, &decoder->mpeg->ts[0].c, top_field);
    decoder->last_pts = decoder->mpeg->ts[0].a;
    decoder->last_field_count = 1;
    var1(decoder, &decoder->mpeg->ts[1].a, &decoder->mpeg->ts[1].b, &decoder->mpeg->ts[1].c, bottom_field);
    decoder->last_pts = decoder->mpeg->ts[1].a;
    decoder->last_field_count = 1;
    decoder->mpeg->ts[0].c |= var3;
    decoder->mpeg->ts[1].c |= var3;
    decoder->display_width = top_field->display_width;
    decoder->display_height = top_field->display_height;
    decoder->first_horizontal_offset = top_field->first_horizontal_offset;
    decoder->second_horizontal_offset = bottom_field->second_horizontal_offset;
    decoder->first_vertical_offset = top_field->first_vertical_offset;
    decoder->second_vertical_offset = bottom_field->second_vertical_offset;
    if (var2(decoder, first) && first->state == 1 && second->state == 1) {
        first->mb_height <<= 1;
        if (decoder->convert_output) {
            mpeg_convert_picture(decoder, first);
        } else {
            mpeg_copy_picture(decoder, first);
        }
        first->mb_height >>= 1;
        if (decoder->output_state != 2) {
            decoder->output_state = 2;
            decoder->first_output_index = decoder->picture_index;
        }
        decoder->picture_output = 1;
    }
}
