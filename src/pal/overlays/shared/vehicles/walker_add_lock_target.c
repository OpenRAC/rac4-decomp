#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
s32 sound_play_moby_pal(s32 sound, u32 flags, void *moby);
/* Adds a moby to a free lock-on slot, unless it is already there or the number of targets is at
   the limit set by the flags, and plays sound 10. */
void walker_add_lock_target(void *moby, void *vars, s32 target) {
 s32 *targets;
 s32 *p;
 s32 value;
 s32 bit;
 s32 i;
 s32 allowed;
 s32 used;
 s32 free_slot;
 if (target != 0 && *(u8 *)((s8 *)vars + 0x2F1) != 0) {
  targets = (s32 *)((s8 *)vars + 0x378);
  free_slot = -1; used = 0; allowed = 0; i = 0; p = targets;
  do {
   value = *p;
   if (value == target) return;
   if (value == 0) free_slot = i;
   else used++;
   bit = ((s32)*(u8 *)((s8 *)vars + 0x2F1) >> i) & 1;
   p++; i++; allowed += bit;
  } while (i < 6);
  if (free_slot >= 0 && used < allowed) {
   sound_play_moby_pal(10, 0, moby);
   *(s32 *)((u32)targets + ((u32)free_slot << 2)) = target;
  }
 }
}
