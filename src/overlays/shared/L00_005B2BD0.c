/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"


extern s32 D_00222230;

extern char D_0023C030[];

typedef struct {
    u8 pad0[0x1C];
    s32 flags;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 pad28[8];
} S_407950;

extern u8 *D_00222ED8[];
extern s32 D_00222EEC;
extern void func_L00_005C5428(s32, s32, s32, s32, u8 *);
extern void func_00131A08(s32, s32);

void func_L00_005B2BD0(void)
{
  u8 *buffers[2];
  int new_var;
  s32 current;
  s32 next;
  s32 i;
  s32 index;
  if (D_00222230 == 0)
  {
    return;
  }
  buffers[0] = D_00222ED8[1 - D_00222EEC];
  buffers[1] = buffers[0] + 0x40000;
  current = 0;
  next = -1;
  for (i = 31; i >= 0; i--)
  {
    if (((S_407950 *) D_0023C030)[i].flags & 4)
    {
      next = i;
      func_L00_005C5428(((S_407950 *) D_0023C030)[i].x, ((S_407950 *) D_0023C030)[i].y, ((S_407950 *) D_0023C030)[i].w, ((S_407950 *) D_0023C030)[i].h, buffers[current]);
      func_00131A08(0, 0);
    }
  }

  if (next == (-1))
  {
    return;
  }
  index = next;
  while (index >= 0)
  {
    current = 1 - current;
    next = -1;
    new_var = ~5;
    for (i = index - 1; i >= 0; i--)
    {
      if (((S_407950 *) D_0023C030)[i].flags & 4)
      {
        next = i;
        func_L00_005C5428(((S_407950 *) D_0023C030)[i].x, ((S_407950 *) D_0023C030)[i].y, ((S_407950 *) D_0023C030)[i].w, ((S_407950 *) D_0023C030)[i].h, buffers[current]);
      }
    }

    func_L00_005B2B30(buffers[1 - current], index);
    if ((((S_407950 *) D_0023C030) + index)->flags & 1)
    {
      (((S_407950 *) D_0023C030) + index)->flags &= new_var;
      D_00222230--;
    }
    if (next >= 0)
    {
      func_00131A08(0, 0);
    }
    index = next;
  }

}
