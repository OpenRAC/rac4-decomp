/* Ported from func_L01_00445C48 in OpenRAC rac3-decomp (src/levels/shared/L01_004453B8.c at 88d1ecc5f9, GPL-3): the rac3-decomp contributors' C, renamed to rac4's symbols. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern u8 *group_iterator_moby;
extern s32 moby_group_last_index;
extern s16 *group_iterator;
extern s16 *moby_group_lists[];
extern u8 *moby_array;
extern u16 group_iterator_index;
extern s32 moby_group_get_next(u8 **out, u8 *start, s32 a2, s32 a3);

/* Starts a walk over a moby group and returns its first member that passes the filter: by
   default only living ones, with include_dead any, with both flags only dead ones. Returns 0
   with the moby in `out`, or -1. */
s32 moby_group_get_first(u8 **out, s32 group, s32 include_dead, s32 dead_only)
{
  s16 *entry;
  u16 *new_var;
  s32 index;
  s16 **new_var2;
  s32 dead;
  if ((group < 0) || (moby_group_last_index < group))
  {
    *out = 0;
    return -1;
  }
  *out = 0;
  if (1)
  {
    group_iterator_moby = 0;
  }
  new_var2 = &moby_group_lists[group];
  entry = *new_var2;
  group_iterator = entry;
  if (entry == 0)
  {
    return -1;
  }
  new_var = (u16 *) entry;
  index = (*new_var) & 0x7FFF;
  group_iterator_index = index;
  group_iterator_moby = moby_array + (index << 8);
  *out = group_iterator_moby;
  dead = ((s8) group_iterator_moby[32]) < 0;
  if (!include_dead)
  {
    if ((!dead_only) && (!dead))
    {
      goto found;
    }
  }
  else
    if ((!dead_only) || dead)
  {
    goto found;
  }
  return moby_group_get_next(out, group_iterator_moby, include_dead, dead_only);
  found:
  return 0;

}
