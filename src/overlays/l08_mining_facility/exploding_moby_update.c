/* cflags: -Wuninitialized */
#include "common.h"
#include "names/level_08.h"
#include "names/levels.h"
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

M2C_UNK func_0053A800(void *);                      /* extern */
M2C_UNK func_00545408(void *, M2C_UNK, M2C_UNK);    /* extern */
M2C_UNK func_005D9CE8(M2C_UNK, M2C_UNK, void *);    /* extern */
M2C_UNK exploding_moby_burst_spawn(void *);                  /* extern */
extern s32 is_multiplayer;

/* On first update sets the state up; in state 2 it explodes once. Does nothing while `is_multiplayer`
   is nonzero. */
void exploding_moby_update(void *moby) {
  s32 first;
  u8 state;
  u8 temp_3_2;
  if (is_multiplayer != 0)
  {
    goto block_12;
  }
  state = *((u8 *) (((u8 *) moby) + 0x20));
  if (state == 0)
  {
    goto block_6;
  }
  if (state != 2)
  {
    goto block_4;
  }
  ;
  goto block_7;
  block_4:
  return;

  ;
  block_6:
  *((s32 *) (((u8 *) moby) + 0x98)) = (s32) (*((s32 *) (((u8 *) (*((void **) (((u8 *) moby) + 0x24)))) + 0x10)));

  func_00545408(moby, 1, -1);
  return;
  block_7:
  if (!(((*((u8 *) (((u8 *) moby) + 0xBE))) ^ 1) & 1))
  {
    goto block_9;
  }

  first = 1;
  *((u8 *) (((u8 *) moby) + 0xBE)) = (u8) ((*((u8 *) (((u8 *) moby) + 0xBE))) | 1);
  goto block_10;
  block_9:
  first = 0;

  block_10:
  if (first == 0)
  {
    goto block_12;
  }

  exploding_moby_burst_spawn(moby);
  func_005D9CE8(1, 0, moby);
  func_0053A800(moby);
  block_12:
  return;

}
