/* cflags: -O2 -G8 */
#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    char f10[0x10];
    s32 f20;
    s32 f24;
    s32 f28;
} Slot;

typedef struct {
    u8 pad0[0xA8];
    u8 visible;
} ConfirmationPanel;

typedef struct {
    u8 pad0[0x108];
    ConfirmationPanel *panel;
} ConfirmationContext;

typedef struct {
    u8 pad0[8];
    s32 f8;
    u8 padC[0xF];
    u8 f1B;
    u8 f1C;
    u8 f1D;
    char f1E[1];
} Reply;

typedef s32 (*DialogPredicate)(void);

extern ConfirmationContext *D_00220D14;
extern Slot D_003B1738[];
extern s32 D_002233A4;
extern char D_00220B80[];
s32 D_00220B0C __attribute__((weak)) = 0;

extern void func_L00_007106C0(void);
extern s32 func_0011D9A8(void *, const char *, ...);
extern s32 func_0011D920(char *, const char *, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern const char *func_0045E038(s32);
extern s32 func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *, const char *, const char *, s32, DialogPredicate, s32, f32, s32);
extern s32 func_L00_0070E490(s32, u8 *);

static __inline__ u8 same_id(s32 a, s32 b)
{
    u8 result;

    return result = a != -1 && a == b;
}

/* Handle a player's reply: store his answer in his slot, or say that he refused and clear the slot. */
s32 func_L00_0070DFC8(s32 event, Reply *reply)
{
    s32 result = 1;
    ConfirmationContext *ctx = D_00220D14;

    func_L00_007106C0();
    if (event == 2) {
        s32 ok = 0;
        s32 id = D_003B1738[0].f0;

        if (id != -1)
            ok = result;
        if (ok && same_id(**(s32 **)((u8 *)D_002233A4 + 0x34), id)) {
            u8 kind = reply->f1B;
            s32 slot;
            s32 none;
            s32 i;
            s32 sender = reply->f8;

            for (i = 0; i < 5; i++) {
                if (sender == D_003B1738[i].f0)
                    break;
            }
            none = i == 5 ? -1 : i;
            slot = none;
            none = -1;

            if (kind == 'Y') {
                if (slot != none && D_003B1738[slot].f20 == 1) {
                    s32 key;
                    s32 value;

                    if (reply->f1C == '+')
                        D_003B1738[slot].f4 = 1;
                    else if (reply->f1C == '-')
                        D_003B1738[slot].f4 = 0;
                    if (reply->f1D == '1')
                        D_003B1738[slot].f8 = 1;
                    else if (reply->f1D == '2')
                        D_003B1738[slot].f8 = 2;
                    if (func_0011D9A8(reply->f1E, D_00220B80, &key, &value) == 2 && key == D_00220B0C)
                        D_003B1738[slot].fC = value;
                    {
                        s32 now = func_0012FEB0(func_0012E370(), 0x24000);
                        D_003B1738[slot].f20 = 0;
                        D_003B1738[slot].f24 = now;
                        D_003B1738[slot].f28 = 4;
                    }
                }
                result = 2;
            } else {
                ConfirmationPanel *p = ctx->panel;
                ConfirmationPanel *q = NULL;
                if (p) {
                    if (p->visible != 1)
                        p = NULL;
                    q = p;
                }
                if (!q) {
                    if (slot != none) {
                        char text[0x100];

                        func_0011D920(text, func_0045E038(0x33F7), D_003B1738[slot].f10);
                        func_L00_00719A28(ctx, func_0045E038(0x2ED6), text, 4, func_L00_00719EE8, 0, 0.6f, 0);
                        func_L00_0070E490(reply->f8, &reply->f1B);
                    }
                    result = 2;
                }
            }
        } else {
            result = 2;
        }
    }
    return result;
}
