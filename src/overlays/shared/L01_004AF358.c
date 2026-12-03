#include "common.h"

typedef struct {
    u16 f0[2][32];
    s32 f80[2];
    s32 f88[2];
    u8 f90;
} Type1;

extern void func_005D76A8(s32, s32, s32);
extern u8 *func_006658C0(s32);
extern s32 func_L00_006CB868(void *, s32);
extern s32 func_L01_00585360(void *a, void *b, s32 c, void *d, void *e);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_004AF7E0(void);
extern s32 D_00221DC8;
extern s32 D_0021E824;
extern s32 D_0021E828;
extern s32 *D_0021DDA4;
extern s32 D_222CD0;
extern s32 D_222CE0;
extern s32 D_222CF0;
extern s32 D_222D00;

/* Per-player setup: registers two tables, then copies and clears each slot's halfwords while the linked block is idle. */
void func_L01_004AF358(u8 *o) {
    Type1 *p;
    u8 *q;
    u8 *dst;
    s32 i;
    s32 j;
    s32 k;
    s32 off;

    p = *(Type1 **)(o + 0xAC);
    D_00221DC8 = (s32)o;
    func_L01_00591BD8(o, 1, -1);
    func_L01_00585360(&D_222CD0, &D_222CE0, 4, (void *)func_L01_004AF7E0, o);
    func_L01_00585360(&D_222CF0, &D_222D00, 4, (void *)func_L01_004AF7E0, o);
    if (p->f90 != 0) {
        return;
    }
    for (i = 0; i < *D_0021DDA4; i++) {
        q = func_006658C0(i);
        dst = (u8 *)((i << 6) + (u32)p);
        off = 0;
        k = 31;
        do {
            *(u16 *)dst = *(u16 *)(*(u8 **)(q + 0x26E4) + off + 0xA32);
            dst += 2;
            *(u16 *)(*(u8 **)(q + 0x26E4) + off + 0xA32) = 0;
            k--;
            off += 0x44;
        } while (k >= 0);
        func_L00_006CB868(q, 1);
        *(s32 *)(q + 0x24B0) = 0;
        p->f80[i] = *(s32 *)(q + 0x2318);
        p->f88[i] = -1;
    }
    if (D_0021E824 == 0 && D_0021E828 == 1) {
        for (j = 0; j < *D_0021DDA4; j++) {
            func_005D76A8(j, 8, 0);
        }
    }
}
