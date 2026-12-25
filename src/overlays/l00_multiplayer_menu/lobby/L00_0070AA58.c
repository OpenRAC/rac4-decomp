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
    u8 pad0[8];
    s32 id;
    u8 padC[0x1B - 0xC];
    s8 text[1];
} Message;

extern Context *mp_menu_manager;
u8 D_00220A60 __attribute__((weak)) = 0;
s32 D_00220A58 __attribute__((weak)) = -1;
s32 D_00220A54 __attribute__((weak)) = -1;
s32 D_00220A4C __attribute__((weak)) = -1;
u8 D_00220A5C __attribute__((weak)) = 0;
extern s32 D_003F3D58[];
extern s32 text_get(s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 mp_menu_show_message_box(s32, s32, s32, s32, s32, s32, s32, f32);
extern void mp_message_queue_remove(s32, s32);

static inline Modal *active_modal(Context *ctx)
{
    Modal *m = ctx->modal;
    if (m == 0) {
        return 0;
    }
    return m->state == 1 ? m : 0;
}

/* Keep the pending value in a byte, as the original check does. */
static inline u8 has_pending(void)
{
    struct { u8 result; } pending;
    pending.result = 0;
    if (D_00220A58 != -1)
        pending.result = D_00220A54 != -1;
    return pending.result;
}

/* Handles a challenge cancellation: shows a message if the challenge was already under way,
   otherwise removes the queued challenge from that sender. */
s32 func_L00_0070AA58(s32 enabled, Message *msg)
{
    s8 buf[0x100];
    Context *ctx = mp_menu_manager;

    if (enabled == 0 || active_modal(ctx) != 0) {
        return 1;
    }
    if (D_00220A60 == 0 && !has_pending()) {
        goto forward;
    }
    libc_sprintf(buf, (s8 *)text_get(0x362F), msg->text);
    mp_menu_show_message_box((s32)ctx, text_get(0x3630), (s32)buf, 4, 0, 0, 0, 0.6f);
    D_00220A60 = 0;
    D_00220A58 = -1;
    D_00220A54 = -1;
    return 2;
forward:
    mp_message_queue_remove(D_003F3D58[0], msg->id);
    if (D_00220A4C == msg->id) {
        D_00220A5C = 0;
    }
    return 2;
}


