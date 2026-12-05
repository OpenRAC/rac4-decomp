/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    char _p4[0x30];
    u16 f34;
    char _p36[0x1A];
} Slot_50;

typedef struct {
    char _p0[0x184];
    Slot_50 *slots;
    char _p188[0x14];
    u16 f19C;
    char _p19E[0x4];
    u16 f1A2;
} Conn;

s32 func_01EBB550(Conn *c, u16 *arg1)
{
  u16 best = 0xFFFE;
  Slot_50 *base;
  Slot_50 *s;
  u16 i;
  u16 idx = 0xFFFF;
  if (arg1 == 0)
  {
    return 2;
  }
  s = c->slots;
  *arg1 = 0xFFFE;
  i = 0;
  base = s;
  if (c->f19C != 0)
  {
    do
    {
      s32 t = s->f0;
      if (((t == 3) || (t == 8)) && (s->f34 < best))
      {
        idx = i;
        best = s->f34;
      }
      i = (i + 1) & 0xFFFF;
      s++;
    }
    while (i < c->f19C);
  }
  s = base + idx;
  {
    s32 t = s->f0;
    if (t == 3)
    {
      *arg1 = idx;
      s->f0 = 4;
    }
    else
      if (t == 8)
    {
      *arg1 = idx;
      s->f0 = 9;
    }
  }
  c->f1A2 = *arg1;
  return 0;
}
