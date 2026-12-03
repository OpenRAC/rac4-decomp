/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { char _p0[0x404]; s32 f404; char _p408[0x58]; s32 f460; } Obj_464;
typedef struct { s32 f0; u8 f4; s32 f8; s32 fC; s32 _p10[9]; s32 f34; s32 f38; void *f3C; } Req_40;
typedef struct { s32 _p[12]; } Res_30;
typedef struct { s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; u32 f1C; } Ent;
extern void *func_0011A518(void *, s32, s32);
extern s32 func_01EA1270(Req_40 *, Res_30 *, s32);
extern Ent *func_01EA47E8(Obj_464 *table, u32 index);
extern s32 func_01EC8EA8(Obj_464 *, u32);
extern Ent *func_01EC8F68(Obj_464 *, u32);
extern s32 func_01EC9B08(s32 *out, Obj_464 *ctx);
extern s32 func_01ECE588(s32);
extern s32 func_01ECF028(s32);

/* Sets the two optional keys of entry arg1 in arg0, sends them, then gives the entry the next sequence number and sends that. */
void func_01ECF1A0(Obj_464 *arg0, u32 arg1, s32 arg2, s32 arg3) {
    Req_40 q;
    Res_30 res;
    u16 keys[2];
    s32 v;
    u32 seq;
    Ent *ent;
    Ent *p;
    s32 t;
    u32 i;
    u32 max;

    if (arg0 == 0) {
        return;
    }
    if (arg1 >= 0x100) {
        return;
    }
    func_01EC9B08(&v, arg0);
    if (v == 0x100) {
        return;
    }
    if ((u32)v >= 0x100) {
        return;
    }
    if (func_01EA47E8(arg0, arg1) == 0) {
        return;
    }
    if (arg0->f404 != v) {
        return;
    }
    if (func_01EC8EA8(arg0, arg1) != 0) {
        return;
    }
    ent = func_01EC8F68(arg0, arg1);
    if (ent == 0) {
        return;
    }
    if (arg2 != 0) {
        t = func_01ECF028(arg2) & 0xFFFF;
        ent->f8 = t;
        if (t != -1) {
            ent->fC = arg2;
        }
    }
    if (arg3 != 0) {
        t = func_01ECE588(arg3) & 0xFFFF;
        ent->f10 = t;
        if (t != -1) {
            ent->f14 = arg3;
        }
    }
    keys[0] = ent->f8;
    keys[1] = ent->f10;
    func_0011A518(&q, 0, sizeof(q));
    q.f4 = 0x50;
    q.f34 = arg0->f460;
    q.f8 = 9;
    q.f38 = 4;
    q.f3C = keys;
    q.f0 = (s32)arg0;
    q.fC = arg1;
    func_01EA1270(&q, &res, 0);
    max = 0;
    i = 0;
    do {
        p = func_01EA47E8(arg0, i++);
        if (p != 0) {
            if (max < p->f1C) {
                max = p->f1C;
            }
        }
    } while (i < 0x100);
    max += 1;
    if (max > 0x0FFFFFFE) {
        max = 1;
    }
    seq = max;
    p = func_01EA47E8(arg0, arg1);
    if (p != 0) {
        p->f1C = seq;
    }
    func_0011A518(&q, 0, sizeof(q));
    q.f4 = 0x50;
    q.fC = arg1;
    q.f34 = arg0->f460;
    q.f8 = 0x17;
    q.f38 = 4;
    q.f3C = &seq;
    q.f0 = (s32)arg0;
    func_01EA1270(&q, &res, 0);
}
