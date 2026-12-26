#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

void copy_aligned(void *destination, const void *source, u32 bytes);
f32 lerp_float_pal(f32 first, f32 last, f32 fraction);
s32 lerp_int(s32 first, s32 last, f32 fraction);
/* Blends two 0x20-byte rope parameter records by a fraction into the first argument; copies one
   of them when the fraction is 0 or less, 1 or more, or both are the same. */
void rope_params_lerp(void *out, void *from, void *to, f32 fraction)
{
  if ((from == to) || (fraction <= 0.0f))
  {
    copy_aligned(out, from, 0x20U);
  }
  else
    if (fraction >= 1.0f)
  {
    copy_aligned(out, to, 0x20U);
  }
  else
  {
    *((f32 *) (((s8 *) out) + 0)) = lerp_float_pal(*((f32 *) (((s8 *) from) + 0)), *((f32 *) (((s8 *) to) + 0)), fraction);
    *((f32 *) (((s8 *) out) + 4)) = lerp_float_pal(*((f32 *) (((s8 *) from) + 4)), *((f32 *) (((s8 *) to) + 4)), fraction);
    *((f32 *) (((s8 *) out) + 8)) = lerp_float_pal(*((f32 *) (((s8 *) from) + 8)), *((f32 *) (((s8 *) to) + 8)), fraction);
    *((f32 *) (((s8 *) out) + 0xC)) = lerp_float_pal(*((f32 *) (((s8 *) from) + 0xC)), *((f32 *) (((s8 *) to) + 0xC)), fraction);
    *((f32 *) (((s8 *) out) + 0x10)) = lerp_float_pal(*((f32 *) (((s8 *) from) + 0x10)), *((f32 *) (((s8 *) to) + 0x10)), fraction);
    *((s8 *) (((s8 *) out) + 0x14)) = lerp_int(*((u8 *) (((s8 *) from) + 0x14)), *((u8 *) (((s8 *) to) + 0x14)), fraction);
    *((s8 *) (((s8 *) out) + 0x15)) = lerp_int(*((u8 *) (((s8 *) from) + 0x15)), *((u8 *) (((s8 *) to) + 0x15)), fraction);
    *((s8 *) (((s8 *) out) + 0x16)) = lerp_int(*((u8 *) (((s8 *) from) + 0x16)), *((u8 *) (((s8 *) to) + 0x16)), fraction);
    *((s8 *) (((s8 *) out) + 0x17)) = lerp_int(*((u8 *) (((s8 *) from) + 0x17)), *((u8 *) (((s8 *) to) + 0x17)), fraction);
  }
}
