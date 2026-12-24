/* Not matching yet: BYTES 13/528 (tools/try_func.py func_01E9FCF8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s8 D_00195CF8[];

typedef struct { s32 v[2]; } Blk8;
typedef struct { s32 v[4]; } Blk16;
typedef struct { s32 v[18]; } Blk48;
typedef struct { s32 v[8]; } Blk32;

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u32 f10;
    s32 f14;
    Blk48 f18;
    s32 f60;
    Blk16 f64_end;
} SrcDummy;

typedef struct {
    s32 f0;
    s32 f4;
    u16 f8;
    u16 fA;
    u16 fC;
    u16 fE;
    u32 f10;
    s32 f14;
    Blk48 f18;
    s32 f60;
    s32 f64[2];
    s32 f6C[1];
    s32 f70;
    s32 f74;
    s32 f78;
    Blk32 f7C;
    s32 f9C;
} Src;

typedef struct {
    u16 f0;
    u16 f2;
    s32 f4;
    u32 f8;
    s8 fC[16];
    s32 f1C;
    s32 f20;
    s32 f24;
    Blk16 f28;
    s32 f38;
    s32 f3C;
    s32 f40;
    Blk48 f44;
    Blk32 f8C;
} Dst;

s32 func_01E9FCF8(Dst *dst, Src *src)
{
  s32 a;
  s32 b;
  s32 c;
  s32 d;
  s32 e;
  s32 f;
  u16 g;
  u16 h;
  s32 i;
  dst->f8 = src->f10;
  func_0011D920(dst->fC, D_00195CF8, src->f10 >> 24, *((u8 *) (((u8 *) src) + 0x12)), src->f10 & 0xFFFF);
  e = src->f0;
  dst->f0 = src->f8;
  f = src->f4;
  dst->f20 = f;
  g = src->f14;
  dst->f2 = src->fC;
  dst->f40 = g;
  dst->f1C = e;
  dst->f44 = src->f18;
  a = src->f60;
  b = src->f6C[0];
  dst->f24 = a;
  dst->f38 = b;
  dst->f28 = *((Blk16 *) src->f64);
  dst->f24 = src->f60;
  if (src->f60 == 2)
  {
    dst->f24 = 5;
  }
  *((Blk8 *) (&dst->f28)) = *((Blk8 *) src->f64);
  dst->f38 = src->f6C[0];
  if (src->f70 != 0)
  {
    c = src->f74;
    d = src->f78;
    dst->f3C = c;
    dst->f40 = d;
    dst->f8C = src->f7C;
    dst->f4 = src->f9C;
  }
  return 0;
}
