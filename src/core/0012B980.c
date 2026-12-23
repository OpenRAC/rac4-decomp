/* cflags: @ee29 -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp PAL's func_00123840. */
#include "common.h"

extern void func_00129CE0(void *, s32);
extern void func_00126BE0(s32);
extern s32 D_00164724[];
extern s32 func_00126BC0(s32);
typedef struct { s32 x0; s32 x4; s32 x8; s32 xC; } F;
extern F *func_0012AB60(s32);
extern void func_0012B010(void);
extern s32 func_00126BB0(s32);
extern s32 func_0012AA70();
extern F D_001A9040[];
extern u8 D_001A9240[];

typedef struct {
    s32 x0;
    void *x4;
    s32 x8;
    s32 xC;
    void *x10;
    s32 x14;
    s32 x18;
    s32 x1C;
} P;

typedef struct {
    s32 count;
    s32 max;
    s32 init;
    s32 wait;
    u32 attr;
    void *option;
} Q;

extern s32 func_00126BA0(Q *);
extern s32 func_0012AFE0(s32);
extern P D_001A7B40;
extern s32 D_001646A0[];
extern s32 D_00164734[];
extern s32 D_001A8780[];
extern char D_00193108[];

s32 func_0012B980(s32 fd, void *buf, s32 size) {
    F *f;
    Q q;
    s32 res;
    s32 s;
    s32 r;
    s32 flags;
    s32 async;
    s32 i;
    s32 t;
    s32 *slot;
    P *p = &D_001A7B40;

    f = func_0012AB60(fd);
    func_0012AFE0(2);
    if (D_00164724[0] == 0 || f == 0 || (flags = f->x4) == 0) {
        func_0012B010();
        return -9;
    }
    p->xC = f->x0;
    p->x1C = f - D_001A9040;
    q.max = 1;
    q.option = D_00193108;
    p->x10 = buf;
    p->x14 = size;
    q.init = 0;
    s = func_00126BA0(&q);
    p->x4 = &res;
    p->x8 = 4;
    p->x0 = s;
    if (flags & 0x8000) {
        func_00126BE0(D_00164734[0]);

        slot = D_001646A0;

        do {

            i = 0;
            do {
                async = flags & 0x8000;
            } while (0);
        } while (0);
        for (; i < 0x20; i++) {
            if (D_001646A0[i] == -1) {
                slot = &D_001646A0[i];
                t = p->x0;
                *slot = t;
                p->x0 = -t;
                break;
            }
        }
        func_00126BC0(D_00164734[0]);
    } else {

        slot = D_001A8780;
        async = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00129CE0(buf, size);
    }
    func_00129CE0(p, 0x20);
    if (func_0012AA70(D_001A9240, 2, 0, &D_001A7B40, 0x20, D_001A8780, 4, 0, 0, async) < 0) {
        func_00126BB0(s);
        func_0012B010();
        return -11;
    }
    r = *(s32 *)((u32)D_001A8780 | 0x20000000);
    func_0012B010();
    if (r == 0) {
        func_00126BB0(s);
        return -11;
    }
    if (async) {
        func_00126BB0(s);
        return 0;
    }
    func_00126BE0(s);
    func_00126BB0(s);
    return res;
}
