/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x128];
    s32 timer;
    f32 fade_step;
    f32 strength;
} Inner_3E6428;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0xAC - 0x21];
    Inner_3E6428 *vars;
    u8 padB0[0xE];
    u8 update_flags;
} Arg_3E6428;

s32 energy_field_start(Arg_3E6428 *);
s32 func_003E6708(Arg_3E6428 *);
s32 energy_field_is_anyone_near(Arg_3E6428 *);
void func_00568B98(Arg_3E6428 *, s32, s32);
void func_005FD288(s32, s32, Arg_3E6428 *);
s32 func_00534098(s32 *);
f32 func_00568D70(f32, f32, f32);
s32 func_005FCC78(s32, Arg_3E6428 *);
void func_005FCCD0(s32, Arg_3E6428 *);
void energy_field_queue_draw(Arg_3E6428 *);

static inline s32 set_be_flag(Arg_3E6428 *s0) {
    u8 v = s0->update_flags;
    if ((v ^ 1) & 1) {
        s0->update_flags = v | 1;
        return 1;
    }
    return 0;
}

/* Runs an energy field's four states (off, fading in, held, fading out), with a 30-frame fade
   and a sound, and keeps it on while `energy_field_is_anyone_near` is true. */
void energy_field_update(Arg_3E6428 *moby)
{
  s32 frames;
  Inner_3E6428 *vars = moby->vars;
  if (energy_field_start(moby) != 0)
  {
    return;
  }
  if (func_003E6708(moby) != 0)
  {
    return;
  }
  switch (moby->state)
  {
    case 1:
      if (set_be_flag(moby))
    {
      vars->strength = 0.0f;
    }
      if (energy_field_is_anyone_near(moby) != 0)
    {
      func_00568B98(moby, 2, -1);
    }
      break;

    case 2:
      if (set_be_flag(moby))
    {
      vars->timer = 0x1E;
      vars->fade_step = 1.0f / 30.0f;
      func_005FD288(0, 0, moby);
    }
      func_00534098(&vars->timer);
      frames = vars->timer;
      vars->strength = func_00568D70(1.0f, 0.0f, ((f32) frames) * vars->fade_step);
      if (vars->strength >= 1.0f)
    {
      func_00568B98(moby, 3, -1);
    }
      break;

    case 3:
      if (set_be_flag(moby))
    {
      vars->timer = 0x3C;
      vars->strength = 1.0f;
    }
      if (func_005FCC78(2, moby) == 0)
    {
      func_005FD288(2, 4, moby);
    }
      if (func_00534098(&vars->timer) != 0)
    {
      if (energy_field_is_anyone_near(moby) == 0)
      {
        func_00568B98(moby, 4, -1);
      }
    }
      break;

    case 4:
      if (set_be_flag(moby))
    {
      vars->timer = 0x1E;
      vars->fade_step = 1.0f / 30.0f;
      func_005FCCD0(2, moby);
      func_005FD288(1, 0, moby);
    }
      func_00534098(&vars->timer);
      vars->strength = func_00568D70(0.0f, 1.0f, ((f32) vars->timer) * vars->fade_step);
      if (vars->strength <= 0.0f)
    {
      func_00568B98(moby, 1, -1);
    }

    case 5:
      break;

  }

  energy_field_queue_draw(moby);
}
