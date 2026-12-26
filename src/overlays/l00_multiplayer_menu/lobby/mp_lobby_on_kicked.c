/* cflags: -G8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0xA8];
    u8 state;
} Modal;

typedef struct {
    u8 pad0[0x108];
    Modal *modal;
} Context;

typedef struct {
    u8 pad0[0x1B];
    s8 code[9];
    s8 name[1];
} Message;

typedef struct {
    s32 id;
} Owner;

typedef struct {
    u8 pad0[0x34];
    Owner *owner;
} Session;

extern Context *mp_menu_manager;
s32 mp_lobby_id = 0xffffffff;
extern Session *mp_session[1];
extern s32 mp_lobby_slots[];
extern char mp_lobby_id_prefix_format[];
extern void mp_lobby_host_time_stamp(void);
extern s32 libc_sscanf(s8 *, char *, s32 *);
extern s32 text_get(s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 mp_menu_show_message_box(s32, s32, s32, s32, void *, s32, s32, f32);
extern void mp_lobby_must_abort(void);

static inline Modal *active_modal(Context *ctx)
{
    Modal *m = ctx->modal;
    if (m == 0) {
        return 0;
    }
    return m->state == 1 ? m : 0;
}

/* Is the given id the session's owner; minus one means there is no owner. */
typedef struct {
    u8 v;
} Flag;

static inline u8 is_owner(s32 none)
{
    Flag flag;
    s32 owner = mp_session[0]->owner->id;

    flag.v = 0;
    if (owner != none) {
        flag.v = owner == mp_lobby_slots[0];
    }
    return flag.v;
}

static inline u8 is_valid(s32 id)
{
    return ~id != 0;
}

/* Handles being removed from a lobby: when the code in the message matches the lobby id and no
   confirmation panel is open, shows a notice naming the sender and returns 2. */
s32 mp_lobby_on_kicked(s32 enabled, Message *msg)
{
    s8 buf[0x100];
    s32 code;
    Context *ctx = mp_menu_manager;
    s32 result;

    mp_lobby_host_time_stamp();
    result = 1;
    if (enabled != 0) {
        if (active_modal(ctx) == 0) {
            if (libc_sscanf(msg->code, mp_lobby_id_prefix_format, &code) == 1 && code == mp_lobby_id) {
                libc_sprintf(buf, (s8 *)text_get(0x33F5), msg->name);
                mp_menu_show_message_box((s32)ctx, text_get(0x33F6), (s32)buf, 4, mp_lobby_must_abort, 0, 0, 0.6f);
            }
            result = 2;
        } else {
            s32 none = -1;

            if (is_valid(mp_lobby_slots[0]) && is_owner(none)) {
                result = 1;
            } else {
                result = 2;
            }
        }
    }
    return result;
}
