/* Not matching yet: BYTES 14/724 (tools/try_func.py func_L00_00720F08 --diff). Not part of the build. */
#include "common.h"

typedef struct Pair {
    char *a;
    s32 b;
} Pair;

typedef struct VObj VObj;
typedef struct {
    u8 pad0[0x20];
    void (*x20)(VObj *, s32, s32);
    u8 pad24[0x28 - 0x24];
    void (*x28)(VObj *, char *);
    u8 pad2C[0x48 - 0x2C];
    void (*x48)(VObj *, f32, f32);
    u8 pad4C[0x54 - 0x4C];
    void (*x54)(VObj *, s32);
    u8 pad58[0x80 - 0x58];
    s32 (*x80)(VObj *, s32, Pair *);
    u8 pad84[0xA0 - 0x84];
    void (*xA0)(VObj *, s32);
    u8 padA4[0xE8 - 0xA4];
    void (*xE8)(VObj *, const u8 *);
} VTable;
struct VObj {
    u8 pad0[0x58];
    VTable *x58;
};

typedef struct {
    u8 pad0[0xB0];
    VObj *xB0;
    VObj *xB4;
    u8 padB8[0xBC - 0xB8];
    VObj *xBC;
    VObj *xC0;
    u8 padC4[0xC8 - 0xC4];
    VObj *xC8[4];
    VObj *xD8;
    VObj *xDC;
    VObj *xE0;
    VObj *xE4;
    VObj *xE8;
    VObj *xEC;
    VObj *xF0;
    VObj *xF4;
    u8 padF8[0x240 - 0xF8];
    s32 x240;
    u8 pad244[0x260 - 0x244];
    s32 x260;
    u8 x264;
    u8 pad265[3];
    s32 x268;
    u8 pad26C[0x274 - 0x26C];
    u8 x274;
    u8 pad275[0x380 - 0x275];
    s32 x380;
    s32 x384;
    s32 x388;
    s32 x38C;
    u8 x390;
} Obj;

typedef struct {
    u8 pad0[0x3C];
    u8 *x3C;
} Glob;

extern u8 D_00171DF5[];
extern u8 D_00220A20;
extern u8 D_00220A21;
extern char D_00220E40[];
extern char D_00220E48[];
extern Glob *D_002233A4;

extern void func_L00_0071BE28(Obj *, s32, u32);
extern void func_L00_0071BEB8(void *, s32, s32, s32, u32);
extern void func_L00_0071B3C8(Obj *);
extern void func_L00_0071B8E8(Obj *, s32, s32);
extern s32 func_L00_005C9F50(s32);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_L00_0070A0C8(VObj *);
extern void func_L00_0070A138(VObj *);

void func_L00_00720F08(Obj *p)
{
  Pair arg;
  Pair text;
  char buf[80];
  s32 i;
  func_L00_0071BE28(p, 0x2D, 0xFFFFFFFF);
  p->xC0->x58->xE8(p->xC0, D_002233A4->x3C + 4);
  text.a = D_00220E40;
  text.b = func_L00_005C9F50(0x1A5A);
  arg = text;
  p->xBC->x58->x80(p->xBC, 2, &arg);
  p->xBC->x58->x20(p->xBC, 3, 0);
  p->xBC->x58->xA0(p->xBC, 1);
  p->xBC->x58->x54(p->xBC, 0);
  p->xD8->x58->x20(p->xD8, 4, 0);
  p->xDC->x58->x20(p->xDC, 4, 0);
  p->xE0->x58->x20(p->xE0, 4, 0);
  if (D_00171DF5[0] == 5)
  {
    f32 s = 0.8f;
    p->xF4->x58->x48(p->xF4, s, s);
  }
  for (i = 0; i < 4; i++)
  {
    p->xC8[i]->x58->x20(p->xC8[i], 2, 0);
    p->xC8[i]->x58->x54(p->xC8[i], 0);
  }

  func_0011D920(buf, D_00220E48, func_L00_005C9F50(0x1334), func_L00_005C9F50(0x1335));
  p->xC8[1]->x58->x28(p->xC8[1], buf);
  func_0011D920(buf, D_00220E48, func_L00_005C9F50(0x1336), func_L00_005C9F50(0x1337));
  p->xC8[2]->x58->x28(p->xC8[2], buf);
  func_L00_0071BEB8(p, 4, 1, 0x28, 0x2A);
  func_L00_0071BEB8(p, 5, 2, 3, 0xFFFFFFFF);
  func_L00_0071B3C8(p);
  func_L00_0071B8E8(p, 0xA, 0);
  {
    s32 on = 1;
    p->x388 = -1;
    p->x380 = 0xA;
    p->x268 = 0;
    p->x260 = 0;
    p->x384 = 0;
    p->x274 = on;
    p->x264 = on;
    p->x38C = -1;
  }
  D_00220A20 = 1;
  D_00220A21 = 1;
  func_L00_0070A138(p->xB4);
  func_L00_0070A0C8(p->xB0);
  p->x390 = 0;
}
