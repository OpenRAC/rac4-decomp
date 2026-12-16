#include "common.h"

typedef void (*Fn3)(u8 *, s32, s32);
typedef void (*Fn2)(u8 *, s32);
typedef void (*Fn3p)(u8 *, s32, s32 *);

#define OBJ(off) (*(u8 **)(arg0 + (off)))
#define VM(o, off, T) (*(T *)(*(u8 **)((o) + 0x58) + (off)))

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern void func_L00_0071B3C8(u8 *);
extern s32 func_0045E038(s32);
extern void func_L00_00767A50(s32, s32);
extern void func_L00_0070A138(u8 *);
extern void func_L00_0070A0C8(u8 *);
extern u8 *D_002233A4;
extern u8 D_00220A20;
extern u8 D_00220A21;

void func_L00_00722AF8(u8 *arg0)
{
  int new_var;
  u8 *new_var2;
  s32 t;
  func_L00_0071BE28(arg0, 0x1C, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xB8))) + 0x58))) + 0x20)))(*((u8 **) (arg0 + 0xB8)), 2, 0);
  t = func_0045E038(0x100F);
  (*((Fn3p *) ((*((u8 **) ((*((u8 **) (arg0 + 0xBC))) + 0x58))) + 0x80)))(*((u8 **) (arg0 + 0xBC)), 1, &t);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xBC))) + 0x58))) + 0x20)))(*((u8 **) (arg0 + 0xBC)), 3, 0);
  (*((Fn2 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xBC))) + 0x58))) + 0x54)))(*((u8 **) (arg0 + 0xBC)), 0);
  (*((Fn2 *) (0xA0 + (*((u8 **) ((*((u8 **) (arg0 + 0xBC))) + 0x58))))))(*((u8 **) (arg0 + 0xBC)), 1);
  func_L00_0071BEB8(arg0, 6, 1, 0x19, 0x18);
  func_L00_0071BEB8(arg0, 7, 2, 3, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xB4))) + 0x58))) + 0x20)))(*((u8 **) (arg0 + 0xB4)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xB0))) + 0x58))) + 0x20)))(*((u8 **) (arg0 + 0xB0)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (arg0 + 0xC4))) + 0x58))) + 0x20)))(*((u8 **) (arg0 + 0xC4)), 1, 0);
  func_L00_0071B3C8(arg0);
  func_L00_00767A50(*((s32 *) (D_002233A4 + 0x3C)), 0);
  new_var = (arg0[0x264] = 1);
  D_00220A21 = 1;
  D_00220A20 = new_var;
  new_var2 = *((u8 **) (arg0 + 0xB4));
  D_00220A21 = 1;
  func_L00_0070A138(new_var2);
  func_L00_0070A0C8(*((u8 **) (arg0 + 0xB0)));
}
