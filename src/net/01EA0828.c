/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "net_configured_address.h"

typedef struct { s32 w[11]; } Sub_2c;
typedef struct { void *obj; u8 f4; char _p5[3]; s32 f8; Sub_2c sub; s32 f38; s32 f3C; } Req_40;
typedef struct { s32 f0; Sub_2c sub; } Res_30;
typedef struct {
    u8 f0;
    u8 f1;
    u8 _p2[2];
    NetAddressWords addr;
    u8 fC[0x44];
} Msg_50;

typedef struct Entry {
    NetAddressWords addr;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1C;
    s32 f20;
    s32 f24;
    s32 f28;
} Entry;

typedef struct Obj {
    u8 _p0[0x400];
    Entry *f400;
    s32 f404;
    u8 _p408[0x438 - 0x408];
    void (*f438)(void *);
    s32 f43C;
    u8 _p440[0x448 - 0x440];
    void (*f448)(void *);
    s32 f44C;
    u32 f450;
    s32 f454;
    u8 _p458[0x45C - 0x458];
    s32 f45C;
    s32 f460;
    u8 _p464[0x468 - 0x464];
    s32 f468;
    u8 f46C;
    u8 _p46D[0x4A8 - 0x46D];
    s32 f4A8;
} Obj;

extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA4810(Obj *, s32, Entry **);
extern void func_01EA0368(Obj *, s32);
extern s32 func_01EA47E8(Obj *, u32);
extern s32 func_01EA4EE0(s32);
extern s32 func_01EA8FD8(s32, u8 *);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern s32 func_01EA44C8(s32);
extern void func_01EAB288(void *);
extern u8 *D_00167F38[];

/* Takes the address a client connected from, records it in its entry and announces the client. */
void func_01EA0828(Obj *arg0, u32 arg1, NetAddressWords arg2, s32 arg3)
{
    Msg_50 msg;
    Req_40 req;
    Res_30 res;
    s32 blk0[4];
    u8 sp10[0x10];
    struct { void *obj; s32 idx; void *str; s32 fC; s32 f10; void *f14; s32 f18; s32 f1C; } blk20;
    Entry *e = 0;
    s32 id = 0x100;
    s32 ret;
    s32 k;

    if (arg1 < 0x100 && arg0 != 0) {
        ret = func_01EA4810(arg0, arg1, &e);
        if (ret == 0 && e != 0) {
            if (e->f20 != 0) {
                if (arg0->f468 != 4) {
                    func_01EA0368(arg0, arg1);
                }
            } else {
                if (arg0->f45C != 0 && --arg0->f45C == 0) {
                    u32 v1 = arg0->f450;
                    if (!(v1 & 1) && arg0->f4A8 == 0) {
                        arg0->f450 = v1 | 1;
                        arg0->f4A8 = 1;
                        if (arg0->f448 != 0) {
                            func_0011A518(blk0, 0, 0x10);
                            k = arg0->f450;
                            blk0[3] = arg0->f44C;
                            blk0[1] = k;
                            blk0[0] = (s32)arg0;
                            blk0[2] = 0;
                            arg0->f448(blk0);
                        }
                    }
                }
                e->addr = arg2;
                e->f8 = arg3;
                e->f20 = 1;
                e = arg0->f400;
                if (e != 0) {
                    if (e->f20 != 0 && arg0->f468 == 4) {
                        e = (Entry *)func_01EA47E8(arg0, arg1);
                        if (ret == 0 && e != 0) {
                            e->fC = 2;
                            e->f10 = 0;
                            e->f14 = 0;
                            e->f1C = 0;
                            func_01EA8C38(sp10, e->addr);
                            func_0011A518(&blk20, 0, 0x18);
                            blk20.str = sp10;
                            blk20.fC = e->fC;
                            blk20.obj = arg0;
                            blk20.idx = arg1;
                            blk20.f10 = 0;
                            blk20.f14 = (void *)arg0->f43C;
                            arg0->f438(&blk20);
                            e->f28 = 1;
                        } else {
                            return;
                        }
                    }
                    if (arg0->f454 == 1 && arg0->f468 != 4) {
                        msg.f1 = func_01EA4EE0(arg0->f404);
                        e = (Entry *)func_01EA47E8(arg0, msg.f1);
                        if (e != 0) {
                            msg.addr = e->addr;
                            msg.f0 = arg0->f46C;
                            func_01EA8FD8(0, msg.fC);
                            func_0011A518(&req, 0, 0x40);
                            req.f4 = 0x50;
                            req.sub.w[10] = arg0->f460;
                            req.f8 = 0x10;
                            req.f38 = 0x4C;
                            req.f3C = (s32)&msg;
                            req.obj = arg0;
                            req.sub.w[0] = arg1;
                            func_01EA1270(&req, &res, 0);
                            func_01EA0368(arg0, arg1);
                            if (D_00167F38[0] != 0) {
                                ((void (*)(void *, Obj *))*(void **)(D_00167F38[0] + 0x30))(&id, arg0);
                            }
                            if (arg0->f468 == 2 && arg0->f404 == id) {
                                s32 p = func_01EA44C8(arg1);
                                if (p != 0) {
                                    func_01EAB288((void *)(p + 0x198));
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
