#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 p0[0x20];
    f32 f20;
    s32 p24;
    s32 w28;
    s32 w2C;
    f32 f30;
    s32 p34;
    s32 w38;
    s32 p3C;
    f32 f40;
    s32 p44;
    s32 w48;
    u8 rest[0x470 - 0x4C];
} Camera;

extern void sound_play_moby(s32, s32, u8 *);
extern void rumble_start_id(s32, s32);
extern Camera cameras[];

#define IDX() (*(s32 (**)(u8 *))(*(u8 **)(s0 + 0x14) + 0x4C))(s0)

/* Plays sound 3 on the walker, then starts rumble and camera shake for each local player in the
   driver and gunner seats. */
void walker_shake_crew(u8 *moby)
{
  float new_var2;
  int new_var;
  u8 *player;
  u8 *vars;
  Camera *e;
  s32 camera_index;
  Camera *new_var3;
  vars = *((u8 **) (moby + 0xAC));
  player = *((u8 **) ((*((u8 **) (vars + 0x2E0))) + 0x2B8));
  sound_play_moby(3, 0, moby);
  if (1)
  {
    if (player != 0)
    {
      if (player[0x266D] != 0)
      {
        rumble_start_id(0x12, *((s32 *) (player + 0x2F00)));
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->f20 = 0.3f;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w28 = 0x18;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w2C = 0;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->f30 = 0.1f;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w38 = 0x18;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w2C = 0;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->f40 = 0.01f;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w48 = 0x18;
        e = &cameras[(*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player)];
        e->w2C = 0;
      }
    }
    camera_index = -1;
    player = *((u8 **) ((*((u8 **) (vars + 0x2E0))) + 0x2BC));
    if (player != 0)
    {
      if (player[0x266D] != 0)
      {
        rumble_start_id(0x12, *((s32 *) (player + 0x2F00)));
        camera_index = (*((s32 (**)(u8 *)) ((*((u8 **) (player + 0x14))) + 0x4C)))(player);
      }
    }
    if (camera_index >= 0)
    {
      e = (new_var3 = &cameras[camera_index]);
      e->f20 = 0.3f;
      e->f30 = 0.1f;
      new_var2 = 0.01f;
      new_var3->f40 = new_var2;
      new_var = (new_var3->w28 = 0x18);
      new_var3->w48 = (new_var3->w38 = new_var);
      new_var3->w2C = 0;
    }
  }
}
