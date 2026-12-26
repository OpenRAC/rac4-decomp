/* cflags: -O2 -G8 */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
extern int text_get(int);
extern void mp_lobby_leave(int);
extern void mp_lobby_host_time_stamp_pal(void);
extern int libc_sscanf(void *, void *, void *, void *);
extern char *libc_strcpy(char *, char *);
extern int net_game_get_world_id(void);
extern int mp_game_join_with_dialogs(int, int, char *, int);
#include "pal/dialog_71d890.h"
struct Obj { char pad[168]; unsigned char type; };
struct Context { char pad[264]; struct Obj *obj; };
extern struct Context *mp_menu_manager;
extern int mp_lobby_slots[];
extern char mp_lobby_game_destination_format[];
extern char mp_lobby_destination_password;
int mp_lobby_destination_kind = 0;
int mp_lobby_destination_channel = 0;
int mp_lobby_destination_game = 0;
/* Stored as a byte here (sb through $gp); src/pal/game/ui/gui/gui_group_insert_before.c defines and reads it as a u32. */
u8 D_L00_00220BE8 = 1;

int mp_lobby_on_game_destination(int a0, unsigned char *a1) {
 int result = 1;
 struct Context *ctx = mp_menu_manager;
 mp_lobby_host_time_stamp_pal();
 if (a0 == 2) {
  struct Obj *p = ctx->obj;
  struct Obj *q = 0;
  if (p) { if (p->type != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (mp_lobby_slots[0] != -1) ok = result;

   if (ok) {
    if (libc_sscanf(a1 + 0x1B, mp_lobby_game_destination_format, &mp_lobby_destination_channel, &mp_lobby_destination_game) == a0) {
     int busy;
     char *buf;
     D_L00_00220BE8 = 0;
     buf = &mp_lobby_destination_password;
     mp_lobby_destination_password = 0;
     if (a1[0x2C] == 0x3A) {
      D_L00_00220BE8 = result;
      libc_strcpy(buf, (char *)a1 + 0x2D);
     }
     if (!~net_game_get_world_id()) busy = mp_game_join_with_dialogs(mp_lobby_destination_channel, mp_lobby_destination_game, buf, 0);
     else busy = 1;
     if (busy) {
      mp_lobby_destination_kind = 2;
     } else {
      int x = text_get(0x33F0);
      int y = text_get(0x3401);
      mp_menu_show_message_box_pal(ctx,x,y,4,mp_lobby_must_abort,0,0.6f,0);
      mp_lobby_leave(1);
     }
    }
   }
   result = 2;
  }
 }
 return result;
}
