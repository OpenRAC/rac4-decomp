/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"

typedef struct
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} Type2;

typedef struct
{
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    Type2 *unk10;
} Type1;

extern s32 D_0016F6AC;

/* Runs the object's slot when initialisation succeeded */
void func_01F0C22C(void)
{
  Type1 *p;
  int new_var;
  new_var = D_0016F6AC;
  if (new_var == 0)
  {
    if (func_01EEED28((u8 *) func_01EEE12C()) != 0)
    {
      p = (Type1 *) func_01EEE45C();
      ((s32 (*)(Type1 *)) p->unk10->unk18)(p);
      new_var = 1;
      D_0016F6AC = new_var;
    }
  }
}
