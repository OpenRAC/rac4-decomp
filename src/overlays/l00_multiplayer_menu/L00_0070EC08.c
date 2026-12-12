/* cflags: @ee29 -O2 -G0 -fno-cse-skip-blocks */
#include "common.h"
/* Seeded by Claude (Opus 5.5) in the P40 agent's seat (claude_slot.py, run 20261210-231301_claude-slot-1210f): EXACT . */

extern void func_L00_0070D1F0();
extern s32 D_002233A4;
extern u8 D_003B1738[];

s32 func_L00_0070EC08(s32 arg0, void *arg1)
{
  u8 *rec;
  u8 *end;
  s32 temp_v0;
  s64 var_a2;
  s32 var_v1;
  int new_var;
  var_v1 = 1;
  if (arg0 == 2)
  {
    rec = (u8 *) (*((s32 *) D_003B1738));
    if ((~((s32) rec)) == 0)
    {
      var_v1 = 0;
    }
    new_var = -1;
    if (var_v1 != 0)
    {
      var_v1 = D_002233A4;
      temp_v0 = *(*((s32 **) (((u8 *) var_v1) + 0x34)));
      var_a2 = 0;
      if (temp_v0 != new_var)
      {
        s32 eq = temp_v0 == ((s32) rec);
        var_a2 = eq;
      }
      if ((var_a2 & 0xFF) != 0)
      {
        rec = (u8 *) D_003B1738; end = rec + 0xDC; while (((s32) rec) < ((s32) end)) { if ((*((s32 *) rec)) == *((s32 *) (((u8 *) arg1) + 8))) { *((s32 *) rec) = -1; func_L00_0070D1F0(rec); break; } rec += 0x2C; }
      }
    }
    var_v1 = 2;
  }
  return var_v1;
}
