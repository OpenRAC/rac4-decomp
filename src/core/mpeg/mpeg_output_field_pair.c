/* cflags: @ee29 -O2 -G0 */
/* C adapted from rac3-decomp func_00136620 (NTSC-U func_00136620, commit 403f30a9) */
#include "common.h"
#include "names/core.h"

extern s32 mpeg_error();
typedef struct {
    u8 pad0[4];
    int f4;
    int f8;
    int fC;
    int f10;
    u8 pad14[4];
    long f18;
    long f20;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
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
    int f8;
    u8 padC[0x8C - 0xC];
    int f8C;
    long f90;
    int f98;
    int f9C;
    long fA0;
    u8 padA8[0xC0 - 0xA8];
    int fC0;
    int fC4;
    int fC8;
    int fCC;
    int fD0;
    int fD4;
    int fD8;
    u8 padDC[0xE0 - 0xDC];
    int fE0;
    int fE4;
    u8 padE8[0xF0 - 0xE8];
    int fF0;
    int fF4;
    int fF8;
    u8 padFC[0x100 - 0xFC];
    long f100;
    int f108;
    u8 pad10C[0x128 - 0x10C];
    int f128;
    u8 pad12C[0x184 - 0x12C];
    int f184;
    u8 pad188[0x834 - 0x188];
    int f834;
    u8 pad838[0x868 - 0x838];
    PictureOutput *f868;
} MpegDecoder;
extern char D_001956A8[];
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture();
void func_00142610();

static inline void var1(MpegDecoder *s, long *pa, long *pb, long *pc, Picture *in)
{
    long t;
    int n;
    int odd;
    int b;

    if (s->f8C && in->f18 < 0 && s->f98 >= 0) {
            n = s->fA0;
            b = n & 1;
            { long q = s->f90 & 1; long r = s->f9C & 1; odd = b & r & q; }
            *pa = s->f98 + ((int)((s->f90 * n) >> 1) + odd);
            if (b & s->f90) {
                s->f9C++;
            }
    } else {
        *pa = in->f18;
    }
    if (s->f108 == 2 && s->f100 >= 0) {
        *pa = s->f100;
        s->f108 = 0;
        s->f100 = -1;
    }
    *pb = in->f20;
    *pc = (long)in->f34 << 8 | (long)in->f38 << 7 | (long)in->f3C << 6 | (long)in->f40 << 5 | (long)in->f30 << 3 | in->f2C;
}

static inline int var2(MpegDecoder *s, Picture *a1)
{
    char buf[0x100];
    int ok;

    if (s->fF4) {
        ok = s->fF0 >= a1->f4 && s->fF4 >= a1->f8;
    } else {
        ok = s->fF8 >= a1->fC * a1->f10;
    }
    if (!ok) {
        ksnprintf(buf, 0x100, D_001956A8, a1->f4, a1->f8);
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
    if (decoder->f184 == 2) {
        top_field = first;
        bottom_field = second;
        var3 = 0x40;
    } else {
        top_field = second;
        bottom_field = first;
    }
    var1(decoder, &decoder->f868->ts[0].a, &decoder->f868->ts[0].b, &decoder->f868->ts[0].c, top_field);
    decoder->f98 = decoder->f868->ts[0].a;
    decoder->fA0 = 1;
    var1(decoder, &decoder->f868->ts[1].a, &decoder->f868->ts[1].b, &decoder->f868->ts[1].c, bottom_field);
    decoder->f98 = decoder->f868->ts[1].a;
    decoder->fA0 = 1;
    decoder->f868->ts[0].c |= var3;
    decoder->f868->ts[1].c |= var3;
    decoder->fE0 = top_field->f5C;
    decoder->fE4 = top_field->f60;
    decoder->fC8 = top_field->f44;
    decoder->fCC = bottom_field->f48;
    decoder->fD4 = top_field->f50;
    decoder->fD8 = bottom_field->f54;
    if (var2(decoder, first) && first->f28 == 1 && second->f28 == 1) {
        first->f10 <<= 1;
        if (decoder->fC4) {
            mpeg_convert_picture(decoder, first);
        } else {
            func_00142610(decoder, first);
        }
        first->f10 >>= 1;
        if (decoder->f8 != 2) {
            decoder->f8 = 2;
            decoder->fC0 = decoder->f128;
        }
        decoder->f834 = 1;
    }
}
