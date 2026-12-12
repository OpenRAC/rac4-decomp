/* cflags: -falign-jumps=1 @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
/* Seeded by Claude (Opus 5.5), 2026-12-10: struct types, the f80 call with (obj, v), -falign-jumps=1; 29/172 bytes off (register choices left). */
#include "common.h"
typedef struct { u8 _p0[0x80]; s32 (*f80)(void *, s32); } V_01F0B4EC;
typedef struct { u8 _p0[0xB0]; V_01F0B4EC *fB0; u8 _pB4[0xC]; s32 *fC0; s32 fC4; u8 _pC8[4]; s32 fCC; } T_01F0B4EC;
extern char D_0019E698[];
extern void func_01F0C090(char *, s32);
s32 func_01F0B4EC(T_01F0B4EC *obj, s32 v)
{
  if (obj->fCC < obj->fC4)
  {
    if (v == 0)
    {
      func_01F0C090(D_0019E698, 0x1A4);
      return 0;
    }
    if (obj->fB0->f80(obj, v) != (-1))
    {
      func_01F0C090(D_0019E698, 0x1AB);
    }
    obj->fC0[obj->fCC] = v;
 do { obj->fCC = obj->fCC + 1; } while (0);
    return 1;
  }
  return 0;
}
