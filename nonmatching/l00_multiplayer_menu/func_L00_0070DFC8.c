/* Not matching yet: BYTES 32/692 (tools/try_func.py func_L00_0070DFC8 --diff). Not part of the build. */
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
} Type1;

typedef struct {
    u8 pad[0x8];
    s32 f8;
    u8 padC[0x1B - 0xC];
    u8 f1B;
    u8 f1C;
    u8 f1D;
    char f1E[1];
} Msg;

typedef struct {
    u8 pad[0xA8];
    u8 visible;
} Panel;

typedef struct {
    u8 pad[0x108];
    Panel *panel;
} Context;

typedef struct {
    u8 pad[0x34];
    s32 *selection;
} Session;

extern Type1 D_003B1738[];
extern Session *D_002233A4;
extern Context *D_00220D14;
extern char D_00220B80[];
s32 D_00220B0C = 0;

extern void func_L00_007106C0(void);
extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern s32 func_0011D9A8(void *p, const char *fmt,...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_0070E490(s32 arg0, void *arg1);
extern void func_L00_00719EE8(void);
extern s32 func_L00_00719A28(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);

static __inline__ u8 same_id(s32 arg0, s32 arg1)
{
    u8 result;

    return result = arg0 != -1 && arg0 == arg1;
}


// Handles a chat reply ("Y" commands) for the pending entry named in the message.
s32 func_L00_0070DFC8(s32 arg0, Msg *arg1) {
    s32 result = 1;
    Context *ctx = D_00220D14;
    char buf[0x100];
    s32 a;
    s32 b;
    s32 ok;
    s32 id;
    s32 found;
    s32 i;
    s32 key;
    u8 same;
    s32 t;

    func_L00_007106C0();
    if (arg0 == 2) {
        id = D_003B1738[0].f0;
        ok = 0;
        if (id != -1) {
            ok = result;
        }
        if (ok != 0) {
            same = same_id(*D_002233A4->selection, id);
            if (same != 0) {
            key = arg1->f8;
            for (i = 0; i < 5; i++) {
                if (key == D_003B1738[i].f0) {
                    break;
                }
            }
            key = -1;
            found = i != 5 ? i : key;
            if (arg1->f1B == 0x59) {
                if (found != key && D_003B1738[found].f20 == 1) {
                    if (arg1->f1C == '+') {
                        D_003B1738[found].f4 = 1;
                    } else if (arg1->f1C == '-') {
                        D_003B1738[found].f4 = 0;
                    }
                    if (arg1->f1D == '1') {
                        D_003B1738[found].f8 = 1;
                    } else if (arg1->f1D == '2') {
                        D_003B1738[found].f8 = 2;
                    }
                    if (func_0011D9A8(arg1->f1E, D_00220B80, &a, &b) == 2 && a == D_00220B0C) {
                        D_003B1738[found].fC = b;
                    }
                    t = func_0012FEB0(func_0012E370(), 0x24000);
                    D_003B1738[found].f20 = 0;
                    D_003B1738[found].f24 = t;
                    D_003B1738[found].f28 = 4;
                }
            } else {
                Panel *p = ctx->panel;
                Panel *q = 0;
                if (p) {
                    if (p->visible != 1) {
                        p = 0;
                    }
                    q = p;
                }
                if (q) {
                    goto done;
                }
                if (found != key) {
                    func_0011D920((s8 *)buf, (s8 *)func_L00_005C9F50(0x33F7), D_003B1738[found].f10);
                    func_L00_00719A28(ctx, func_L00_005C9F50(0x2ED6), (s32)buf, 4, (s32)func_L00_00719EE8, 0, 0, 0.6f);
                    func_L00_0070E490(arg1->f8, &arg1->f1B);
                }
            }
        }
        }
        result = 2;
    }
done:
    return result;
}
