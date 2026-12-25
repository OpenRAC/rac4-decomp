/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/boot_elf/core/136360.c (func_00136360). */
/* libmpeg: frame picture done (time stamps, flags, buffer size check, output); 2.9-ee-991111 */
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
    int fDC;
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
    u8 pad12C[0x834 - 0x12C];
    int f834;
    u8 pad838[0x868 - 0x838];
    PictureOutput *f868;
} MpegDecoder;

static __inline__ void ts_136360(MpegDecoder *s, long *pa, long *pb, long *pc, Picture *in)
{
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

static __inline__ int chk_136360(MpegDecoder *s, Picture *a1)
{
    extern s32 ksnprintf();
    extern char D_001956A8[];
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

/* Publishes a decoded frame: stores its time stamps and flags in the output information, checks
   the output buffer size, then converts or copies the picture. */
void mpeg_output_frame_picture(MpegDecoder *decoder, Picture *picture)
{
    extern void mpeg_convert_picture();
    extern void func_00142610();
    extern u32 D_00167D80[];

    ts_136360(decoder, &decoder->f868->ts[0].a, &decoder->f868->ts[0].b, &decoder->f868->ts[0].c, picture);
    decoder->f98 = decoder->f868->ts[0].a;
    decoder->fA0 = D_00167D80[(int)(decoder->f868->ts[0].c >> 5) & 0xF];
    decoder->fE0 = picture->f5C;
    decoder->fE4 = picture->f60;
    decoder->fC8 = picture->f44;
    decoder->fCC = picture->f48;
    decoder->fD0 = picture->f4C;
    decoder->fD4 = picture->f50;
    decoder->fD8 = picture->f54;
    decoder->fDC = picture->f58;
    if (chk_136360(decoder, picture) && picture->f28 == 1) {
        if (decoder->fC4) {
            mpeg_convert_picture(decoder, picture);
        } else {
            func_00142610(decoder, picture);
        }
        if (decoder->f8 != 2) {
            decoder->f8 = 2;
            decoder->fC0 = decoder->f128;
        }
        decoder->f834 = 1;
    }
}
