#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern void *challenge_def_get(s32 arg0);
extern s32 challenge_id_get(s32 arg0, s32 arg1);
extern u8 level_progress_short[];

/* Returns word +0x1C of a challenge's definition shifted right by the number of times it was
   completed, or 0 from the third time on. */
s32 challenge_experience_reward(s32 level, s32 index)
{
  s32 completions;
  void *p;
  completions = level_progress_short[(index * 0xC) + (((level - 1) % 20) * 0x304) + 9];
  if (completions >= 3)
  {
    return 0;
  }
  p = challenge_def_get(challenge_id_get(level, index));
  return (*((s32 *) (((char *) p) + 0x1C))) >> completions;
}
