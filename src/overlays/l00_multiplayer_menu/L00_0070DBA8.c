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

extern Context *D_00220D14;
s32 D_00220B0C = 0xffffffff;
extern Session *D_002233A4[1];
extern s32 D_003B1738[];
extern char D_00220B60[];
extern void func_L00_007106C0(void);
extern s32 func_0011D9A8(s8 *, char *, s32 *);
extern s32 func_0045E038(s32);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_L00_00719A28(s32, s32, s32, s32, void *, s32, s32, f32);
extern void func_L00_00719EE8(void);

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
    s32 owner = D_002233A4[0]->owner->id;

    flag.v = 0;
    if (owner != none) {
        flag.v = owner == D_003B1738[0];
    }
    return flag.v;
}

static inline u8 is_valid(s32 id)
{
    return ~id != 0;
}

/* Ask for confirmation when the typed code matches, or reject a repeated request from a non-owner. */
s32 func_L00_0070DBA8(s32 enabled, Message *msg)
{
    s8 buf[0x100];
    s32 code;
    Context *ctx = D_00220D14;
    s32 result;

    func_L00_007106C0();
    result = 1;
    if (enabled != 0) {
        if (active_modal(ctx) == 0) {
            if (func_0011D9A8(msg->code, D_00220B60, &code) == 1 && code == D_00220B0C) {
                func_0011D920(buf, (s8 *)func_0045E038(0x33F5), msg->name);
                func_L00_00719A28((s32)ctx, func_0045E038(0x33F6), (s32)buf, 4, func_L00_00719EE8, 0, 0, 0.6f);
            }
            result = 2;
        } else {
            s32 none = -1;

            if (is_valid(D_003B1738[0]) && is_owner(none)) {
                result = 1;
            } else {
                result = 2;
            }
        }
    }
    return result;
}
