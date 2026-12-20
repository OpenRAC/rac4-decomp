/* cflags: -G8 */
#include "common.h"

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

extern Context *D_00220D14;
u8 D_00220A60 __attribute__((weak)) = 0;
s32 D_00220A58 __attribute__((weak)) = -1;
s32 D_00220A54 __attribute__((weak)) = -1;
s32 D_00220A4C __attribute__((weak)) = -1;
u8 D_00220A5C __attribute__((weak)) = 0;
extern s32 D_003F3D58[];
extern s32 func_0045E038(s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_00719A28(s32, s32, s32, s32, s32, s32, s32, f32);
extern void func_L00_0070A010(s32, s32);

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

/* Display the pending message, or forward it when no dialog is needed. */
s32 func_L00_0070AA58(s32 enabled, Message *msg)
{
    s8 buf[0x100];
    Context *ctx = D_00220D14;

    if (enabled == 0 || active_modal(ctx) != 0) {
        return 1;
    }
    if (D_00220A60 == 0 && !has_pending()) {
        goto forward;
    }
    func_0011D920(buf, (s8 *)func_0045E038(0x362F), msg->text);
    func_L00_00719A28((s32)ctx, func_0045E038(0x3630), (s32)buf, 4, 0, 0, 0, 0.6f);
    D_00220A60 = 0;
    D_00220A58 = -1;
    D_00220A54 = -1;
    return 2;
forward:
    func_L00_0070A010(D_003F3D58[0], msg->id);
    if (D_00220A4C == msg->id) {
        D_00220A5C = 0;
    }
    return 2;
}


