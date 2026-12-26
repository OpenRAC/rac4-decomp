/* cflags:  -Wuninitialized */
#include "pal/decomp.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
typedef long long s128; typedef unsigned long long u128;

s32 rand_int_pal(M2C_UNK, M2C_UNK);                /* extern */
f32 rand_angle_pal();                                /* extern */
M2C_UNK turret_shot_draw(void *, f32, s32, s32, f32, f32, s32, M2C_UNK, void *); /* extern */
s32 D_002222B8 = 47;
s32 D_002222BC = 41;
s32 D_002222C0 = -2146422656;
s32 D_002222C4 = -1;




void projectile_draw_glow_l05(void *arg0) {
  f32 temp_f20;
  s32 temp_16;
  s32 temp_16_2;
  void *temp_18;
  temp_18 = ((u8 *) arg0) + 0x10;
  temp_16 = rand_int_pal(0x5F, 0x6F);
  turret_shot_draw(temp_18, *((f32 *) (((u8 *) arg0) + 0x70)), D_002222C0, temp_16, rand_angle_pal(), 1.0f, D_002222B8, 2, arg0);
  temp_f20 = (*((f32 *) (((u8 *) arg0) + 0x70))) * 0.5f;
  temp_16_2 = rand_int_pal(0x6F, 0x7F);
  turret_shot_draw(temp_18, temp_f20, D_002222C4, temp_16_2, rand_angle_pal(), 1.0f, D_002222BC, 2, arg0);
}
