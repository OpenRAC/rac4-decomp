/* cflags: -Wuninitialized -Wa,-G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"
typedef s32 M2C_UNK; typedef s8 M2C_UNK8; typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32; typedef s64 M2C_UNK64;
typedef long long s128; typedef unsigned long long u128;
#define M2C_FIELD(base, kind, offset) (*(kind)((u8 *)(base) + (offset)))
#define M2C_R5900_PAND(a,b) __builtin_pand((u128)(a),(u128)(b))
#define M2C_R5900_POR(a,b) __builtin_por((u128)(a),(u128)(b))
#define M2C_R5900_PCPYLD(a,b) __builtin_pcpyld((u128)(a),(u128)(b))
#define M2C_R5900_PEXTLW(a,b) __builtin_pextlw((u128)(a),(u128)(b))
#define M2C_R5900_PEXTUW(a,b) __builtin_pextuw((u128)(a),(u128)(b))
#define M2C_R5900_PROT3W(a) __builtin_prot3w((u128)(a))

int rand_int_pal(int, int);
void platform_set_mode(void *, int, float);
extern int moby_array;
int moby_group_max = 0;
extern s16 *moby_group_lists[];
/* Switches the boss's group of objects on or off: stores the new state (0 or 3) and a variant
   number in pvars and, when asked, sends the state to every member of the group. */
void control_boss_switch_group(void *moby, s32 activate, s32 apply_to_group) {
  s32 current_state;
  s32 group_index;
  s16 *member;
  u32 object;
  s32 variant;
  void *vars;
  vars = *((void **) (((u8 *) moby) + 0xAC));
  current_state = *((s32 *) (((u8 *) vars) + 0x1E4));
  if (activate != 0)
  {
    goto block_3;
  }
  if (current_state != 0)
  {
    goto block_4;
  }
  return;
  block_3:
  if (current_state == 3)
  {
    goto block_21;
  }

  block_4:
  *((s32 *) (((u8 *) vars) + 0x1EC)) = 0;

  if (apply_to_group == 0)
  {
    goto block_6;
  }
  variant = 4;
  goto block_7;
  block_6:
  variant = rand_int_pal(1, 3);

  block_7:
  *((s32 *) (((u8 *) vars) + 0x1E8)) = variant;

  *((s32 *) (((u8 *) vars) + 0x1E4)) = (s32) ((activate == 0) ? (0) : (3));
  if (apply_to_group == 0)
  {
    goto block_21;
  }
  member = moby_group_lists[*((s32 *) (((u8 *) vars) + 0x1D4))];
  for (;;)
  {
    group_index = *((s32 *) (((u8 *) vars) + 0x1D4));
    if ((group_index & 0xFF) == 0xFF)
    {
      break;
    }
    if (moby_group_max < group_index)
    {
      break;
    }
    if (member == 0)
    {
      break;
    }
    if ((member[-1] < 0) && (member != moby_group_lists[group_index]))
    {
      break;
    }
    object = ((u32) moby_array) + ((((u32) (*((u16 *) member))) & 0x7FFF) << 8);
    if (object == 0)
    {
      break;
    }
    member++;
    platform_set_mode((void *) object, *((s32 *) (((u8 *) vars) + 0x1E4)), 500.5f);
  }

  *((s32 *) (((u8 *) vars) + 0x1E8)) = 0;
  block_21:
  return;

}
