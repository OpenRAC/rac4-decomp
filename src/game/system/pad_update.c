#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 is_online_game;
extern s32 D_0021EDD8;
extern void *D_0021DDCC;
extern u8 D_0021DA60;
extern u8 D_21DA60;
extern u8 D_003D8C90[];

extern s32 func_0013BA98(s32, s32);
extern void pad_process_input(void *, void *, s32);
extern s32 pad_info_mode(s32, s32, s32, s32);
extern s32 pad_set_main_mode(s32, s32, s32, s32);
extern s32 func_0013BBD0(s32, s32);
extern s32 pad_info_act(s32, s32, s32, s32);
extern s32 pad_set_actuator_align(s32, s32, u8 *);
extern s32 func_0013C190(s32, s32);
extern s32 func_0013C210(s32, s32);
extern u8 func_0013B0F8(s32);
extern s32 func_0013BA20(s32, s32, void *);
extern void pad_set_actuators(s32, s32, void *);

/* Updates one pad for a frame: reads the connection state, steps the setup of analog mode,
   actuators and pressure mode, then reads the data, processes the input and sends the actuator
   values. */
void pad_update(u8 *pad)
{
  s32 v1;
  s32 port;
  s32 slot;
  s32 v0;
  s32 i;
  s32 length;
  *((s32 *) (pad + 0x1A0)) = 0;
  v1 = *((s32 *) (pad + 0x1B0));
  port = pad[0x54C];
  slot = pad[0x558];
  *((s32 *) (pad + 0x1AC)) = *((s32 *) (pad + 0x348));
  *((s32 *) (pad + 0x1B0)) = 0;
  *((s32 *) (pad + 0x1BC)) = v1;
  *((s32 *) (pad + 0x19C)) = func_0013BA98(port, slot);
  if ((*((s32 *) (pad + 0x19C))) == 0)
  {
    *((s32 *) (pad + 0x198)) = 0;
    pad[0x551] = 1;
  }
  if (((is_online_game == 0) && (D_0021EDD8 == 0)) && (pad == D_0021DDCC))
  {
    D_0021DA60 = 0;
  }
  switch (*((s32 *) (pad + 0x198)))
  {
    case 0:
      if (((is_online_game == 0) && (D_0021EDD8 == 0)) && (pad == D_0021DDCC))
    {
      D_21DA60 = 1;
    }
      v1 = *((s32 *) (pad + 0x19C));
      if ((v1 != 6) && (v1 != 2))
    {
      if ((*((void **) (pad + 0x56C))) != ((void *) 0))
      {
        ((void (*)(void *, void *, s32, s32)) (*((void **) (pad + 0x56C))))(pad, D_003D8C90, 0x20, *((s32 *) (pad + 0x570)));
      }
      pad_process_input(pad, D_003D8C90, 0x20);
      pad[0x559] = 0;
      return;
    }
      if ((*((s32 *) (pad + 0x560)) = pad_info_mode(port, slot, 1, 0)) == 0)
    {
      return;
    }
      *((s32 *) (pad + 0x564)) = pad_info_mode(port, slot, 2, 0);
      if ((*((s32 *) (pad + 0x564))) > 0)
    {
      *((s32 *) (pad + 0x560)) = *((s32 *) (pad + 0x564));
    }
      *((s32 *) (pad + 0x55C)) = 0;
      switch (*((s32 *) (pad + 0x560)))
    {
      default:
        *((s32 *) (pad + 0x198)) = 0x63;
        return;

      case 4:
        *((s32 *) (pad + 0x198)) = 0x28;
        return;

      case 7:
        *((s32 *) (pad + 0x198)) = 0x46;
        return;

    }


    case 0x28:
      if (pad_info_mode(port, slot, 2, 0) == 0)
    {
      *((s32 *) (pad + 0x198)) = 0x63;
      return;
    }
      *((s32 *) (pad + 0x198)) += 1;

    case 0x29:
      if (pad_set_main_mode(port, slot, 1, 3) != 1)
    {
      return;
    }
      *((s32 *) (pad + 0x198)) += 1;
      return;

    case 0x2A:
      if (func_0013BBD0(port, slot) == 1)
    {
      *((s32 *) (pad + 0x198)) -= 1;
    }
      if (func_0013BBD0(port, slot) == 0)
    {
      *((s32 *) (pad + 0x198)) = 0;
    }
      return;

    case 0x46:
    {
      u8 *p;
      if (pad_info_act(port, slot, -1, 0) == 0)
      {
        *((s32 *) (pad + 0x198)) = 0x63;
      }
      pad[0x553] = 1;
      pad[0x552] = 0;
      for (i = 2; i < 6; i++)
      {
        p = pad + 0x552;
        p[i] = 0xFF;
      }

      if (pad_set_actuator_align(port, slot, pad + 0x552) == 0)
      {
        return;
      }
      *((s32 *) (pad + 0x198)) += 1;
      return;
    }

    case 0x48:
      if (func_0013C190(port, slot) == 0)
    {
      *((s32 *) (pad + 0x55C)) = 0;
      *((s32 *) (pad + 0x198)) = 0x63;
    }
    else
    {
      *((s32 *) (pad + 0x198)) = 0x4C;
    }
      return;

    case 0x4C:
      if (func_0013C210(port, slot) == 0)
    {
      *((s32 *) (pad + 0x198)) = 0x48;
      return;
    }
      *((s32 *) (pad + 0x198)) += 1;
      return;

    case 0x47:

    case 0x4D:
      if (func_0013BBD0(port, slot) == 1)
    {
      *((s32 *) (pad + 0x198)) -= 1;
    }
      if (func_0013BBD0(port, slot) == 0)
    {
      *((s32 *) (pad + 0x198)) += 1;
    }
      return;

    case 0x4E:
      *((s32 *) (pad + 0x198)) = 0x63;
      return;

  }

  if (pad[0x559] == 0)
  {
    pad[0x550] = func_0013B0F8(pad[0x54C]);
  }
  pad[0x559] = 1;
  v0 = *((s32 *) (pad + 0x19C));
  if ((v0 != 6) && (v0 != 2))
  {
    return;
  }
  if (func_0013BA20(port, slot, pad + 0x574) == 0)
  {
    return;
  }
  pad[0x551] = 0;
  if (pad[0x574] == 0)
  {
    length = ((pad[0x575] & 0xF) * 2) + 2;
    if (length >= 0x15)
    {
      length = 0x14;
    }
    if ((*((void **) (pad + 0x56C))) != ((void *) 0))
    {
      ((void (*)(void *, void *, s32, s32)) (*((void **) (pad + 0x56C))))(pad, pad + 0x574, length, *((s32 *) (pad + 0x570)));
    }
    pad_process_input(pad, pad + 0x574, length);
    *((s32 *) (pad + 0x1DC)) = pad[0x575];
  }
  if ((*((s32 *) (pad + 0x1DC))) > 0)
  {
    if (((*((s32 *) (pad + 0x55C))) != 0) && ((*((s32 *) (pad + 0x1DC))) != (*((s32 *) (pad + 0x55C)))))
    {
      *((s32 *) (pad + 0x55C)) = 0;
      *((s32 *) (pad + 0x198)) = 0;
    }
    else
      if ((*((s32 *) (pad + 0x1DC))) > 0)
    {
      *((s32 *) (pad + 0x55C)) = *((s32 *) (pad + 0x1DC));
    }
  }
  pad_set_actuators(port, slot, pad + 0x188);
  pad[0x188] = 0;
  pad[0x189] = 0;
}
