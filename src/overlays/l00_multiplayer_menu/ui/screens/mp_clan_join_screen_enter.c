#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef void (*Fn3)(u8 *, s32, s32);
typedef void (*Fn2)(u8 *, s32);
typedef void (*Fn3p)(u8 *, s32, s32 *);

#define OBJ(off) (*(u8 **)(arg0 + (off)))
#define VM(o, off, T) (*(T *)(*(u8 **)((o) + 0x58) + (off)))

extern void mp_screen_setup_frame(u8 *, s32, u32);
extern void mp_screen_set_image(u8 *, s32, s32, s32, u32);
extern void mp_screen_start_widgets(u8 *);
extern s32 text_get(s32);
extern void mp_clan_refresh(s32, s32);
extern void mp_unread_message_label_set(u8 *);
extern void mp_unread_message_icon_set(u8 *);
extern u8 *mp_session;
extern u8 mp_message_deferred_dispatch_enabled;
extern u8 mp_message_prompt_dispatch_enabled;

/* Sets up the join screen's widgets, registers its header widgets, reloads the clan and asks for
   an immediate list refresh. */
void mp_clan_join_screen_enter(u8 *screen)
{
  int new_var;
  u8 *new_var2;
  s32 t;
  mp_screen_setup_frame(screen, 0x1C, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB8))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB8)), 2, 0);
  t = text_get(0x100F);
  (*((Fn3p *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x80)))(*((u8 **) (screen + 0xBC)), 1, &t);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xBC)), 3, 0);
  (*((Fn2 *) ((*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))) + 0x54)))(*((u8 **) (screen + 0xBC)), 0);
  (*((Fn2 *) (0xA0 + (*((u8 **) ((*((u8 **) (screen + 0xBC))) + 0x58))))))(*((u8 **) (screen + 0xBC)), 1);
  mp_screen_set_image(screen, 6, 1, 0x19, 0x18);
  mp_screen_set_image(screen, 7, 2, 3, 0xFFFFFFFF);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB4))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB4)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xB0))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xB0)), 1, 0);
  (*((Fn3 *) ((*((u8 **) ((*((u8 **) (screen + 0xC4))) + 0x58))) + 0x20)))(*((u8 **) (screen + 0xC4)), 1, 0);
  mp_screen_start_widgets(screen);
  mp_clan_refresh(*((s32 *) (mp_session + 0x3C)), 0);
  new_var = (screen[0x264] = 1);
  mp_message_prompt_dispatch_enabled = 1;
  mp_message_deferred_dispatch_enabled = new_var;
  new_var2 = *((u8 **) (screen + 0xB4));
  mp_message_prompt_dispatch_enabled = 1;
  mp_unread_message_label_set(new_var2);
  mp_unread_message_icon_set(*((u8 **) (screen + 0xB0)));
}
