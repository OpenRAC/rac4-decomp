#include "common.h"
#include "pal/global_00222894.h"

typedef struct State {
    s32 f0;
    u8 pad4[0x18];
    s32 f1C;
    u8 pad20[0x4C];
    s16 f6C;
    u8 pad6E[2];
    f32 f70[5];
    s16 f84;
    u8 pad86[2];
    u8 f88;
    u8 f89;
    u8 f8A;
} State;

typedef struct Obj {
    u8 pad0[0x31];
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x76];
    State *fAC;
    u8 padB0[0xC];
    s16 fBC;
} Obj;

extern s32 D_0021DFEC;
extern u8 *D_002228AC;
void *D_00222290 = 0;

s32 func_L02_004CF0E8(Obj *o);
void func_L00_006EE580(Obj *o);
void func_00474368(Obj *, s32, s32);

void func_L02_004CDD50(Obj *arg0) {
    State *s = arg0->fAC;
    Obj *p;
    s32 idx;
    s32 n;
    u8 *base;
    State *q;

    D_00222290 = arg0;
    *((u8 *)arg0 + 0x31) = 0;
    *(u16 *)((u8 *)arg0 + 0x34) |= 1;
    *(s16 *)((u8 *)s + 0x84) = s->f6C * 50.0f;
    *(s16 *)((u8 *)s + 0x84) = *(s16 *)((u8 *)s + 0x84) * s->f70[D_0021DFEC];
    s->f88 = 0;
    s->f8A = 0;
    for (p = (Obj *)D_00222894; (u8 *)p < D_002228AC; p = (Obj *)((u8 *)p + 0x100)) {
        if (p->fBC == 0x2117) {
            s->f8A++;
            if (func_L02_004CF0E8(p) != 0) {
                s->f88++;
            }
            base = D_00222894;
            idx = p->fAC->f0;
            n = ((u8 *)p - base) >> 8;
            if (idx != -1) {
                q = ((Obj *)(base + (idx << 8)))->fAC;
                if (q != 0) {
                    q->f1C = n;
                }
            }
        }
    }
    s->f89 = 0;
    func_L00_006EE580(arg0);
    func_00474368(arg0, 1, -1);
}
