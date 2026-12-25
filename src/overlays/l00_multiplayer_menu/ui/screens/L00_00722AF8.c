#include "common.h"
#include "names/game.h"
#include "names/level_00.h"

typedef void (*Fn3)(u8 *, s32, s32);
typedef void (*Fn2)(u8 *, s32);
typedef void (*Fn3p)(u8 *, s32, s32 *);

#define OBJ(off) (*(u8 **)(arg0 + (off)))
#define VM(o, off, T) (*(T *)(*(u8 **)((o) + 0x58) + (off)))

extern void func_L00_0071BE28(u8 *, s32, u32);
extern void func_L00_0071BEB8(u8 *, s32, s32, s32, u32);
extern void func_L00_0071B3C8(u8 *);
extern s32 text_get(s32);
extern void func_L00_00767A50(s32, s32);
extern void func_L00_0070A138(u8 *);
extern void func_L00_0070A0C8(u8 *);
extern u8 *mp_session;
extern u8 D_00220A20;
extern u8 D_00220A21;

/* Sets up the join screen's widgets, registers its header widgets, reloads the clan and asks for
   an immediate list refresh. */
void func_L00_00722AF8(u8 *screen)
{
  int new_var;
  u8 *new_var2;
  s32 t;
  func_L00_0071BE28(screen, 0x1C, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB8))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB8)), 2, 0);
  t = text_get(0x100F);
  (*((Fn3p *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x80)))(*((u8 **) (screen + 0xBC)), 1, &t);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xBC)), 3, 0);
  (*((Fn2 *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x54)))(*((u8 **) (screen + 0xBC)), 0);
  (*((Fn2 *) (0xA0 + (*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))))))(*((u8 **) (screen + 0xBC)), 1);
  func_L00_0071BEB8(screen, 6, 1, 0x19, 0x18);
  func_L00_0071BEB8(screen, 7, 2, 3, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB4))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB4)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB0))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB0)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xC4))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xC4)), 1, 0);
  func_L00_0071B3C8(screen);
  func_L00_00767A50(*((s32 *) (mp_session + 0x3C)), 0);
  new_var = (screen[0x264] = 1);
  D_00220A21 = 1;
  D_00220A20 = new_var;
  new_var2 = *((u8 **) (screen + 0xB4));
  D_00220A21 = 1;
  func_L00_0070A138(new_var2);
  func_L00_0070A0C8(*((u8 **) (screen + 0xB0)));
}
