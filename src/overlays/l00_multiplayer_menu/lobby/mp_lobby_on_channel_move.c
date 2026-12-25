/* cflags: -O2 -G8 */
#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
extern int text_get(int);
extern void func_L00_0070F878(int);
extern void mp_lobby_host_time_stamp(void);
extern s32 func_0011D9A8(void *, const char *, ...);
extern int func_00161128(void);
extern void func_L00_0076F280(void *);
extern int func_L00_007777A8(void *, int, char *, int);
typedef s32 (*DialogPredicate)(void);
s32 func_L00_00719EE8(void);
s32 mp_menu_show_message_box(void *, s32, s32, s32, DialogPredicate, s32, f32, s32);
struct VTable { char pad[0x144]; int (*kind)(void *); };
struct Obj { char pad[0x58]; struct VTable *vt; char pad5C[0xA8 - 0x5C]; unsigned char type; };
struct Context { char pad[0x108]; struct Obj *obj; char pad10C[0x118 - 0x10C]; int f118; };
struct Session { char pad[0x48]; void *f48; char pad4C[0x60 - 0x4C]; unsigned char *f60; };
extern struct Context *mp_menu_manager;
extern struct Session *mp_session;
extern int mp_lobby_slots[];
extern char D_00220B30[];
extern char D_00220BB0[];
extern u8 mp_chat_log_wrapped;
int mp_chat_log_next = 0;
int mp_lobby_destination_kind[1] = {0};
int mp_lobby_channel_id = 0;

/* Follows the leader into a chat channel: reads its id from the message, leaves the current game
   if any and joins the channel, with a retry dialog. Returns the menu action code. */
int mp_lobby_on_channel_move(int event, unsigned char *message) {
 int result = 1;
 struct Context *ctx = mp_menu_manager;
 mp_lobby_host_time_stamp();
 if (event == 2) {
  struct Obj *p = ctx->obj;
  struct Obj *q = 0;
  if (p) { if (p->type != 1) p = 0; q = p; }
  if (!q) {
   int ok = 0;
   if (mp_lobby_slots[0] != -1) ok = result;

   if (ok) {
    unsigned char *flags = mp_session->f60;
    void *arg = mp_session->f48;
    if (func_0011D9A8(message + 0x1B, D_00220B30, &mp_lobby_channel_id) == result) {
     int retry;
     if (ctx->obj->vt->kind(ctx->obj) != 0x1C) flags[0x168] = 0;
     mp_chat_log_wrapped = 0;
     mp_chat_log_next = 0;
     if (~func_00161128()) func_L00_0076F280(arg);
     retry = 1;
     do {
      result = func_L00_007777A8(flags, mp_lobby_channel_id, D_00220BB0, 1);
      if (result != 0) break;
      {
       int x = text_get(0x2ED6);
       int y = text_get(0x3400);
       if (mp_menu_show_message_box(ctx, x, y, 0x18, func_L00_00719EE8, 0, 0.6f, 0) == 0x10) {
        result = 1;
        retry = 0;
       }
      }
     } while (result == 0);
     if (retry) {
      mp_lobby_destination_kind[0] = 1;
      if (ctx->obj->vt->kind(ctx->obj) != 0x1C) ctx->f118 = 0x1C;
     } else {
      mp_lobby_destination_kind[0] = 0;
      func_L00_0070F878(1);
     }
    }
   }
   result = 2;
  }
 }
 return result;
}
