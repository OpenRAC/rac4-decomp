/* cflags: @ee29 -O2 -G0 */
/* Not matched: PAL SCES_532.85.
 * BYTES 26/620 (16 words differ).
 * Same instructions and size; retail keeps the semaphore id in $s3 and the no-wait flag in $s2, ours swaps them.
 * Scheduling also differs: `nowait = mode` is moved before the func_00126BE0 call (retail: after it, at 0x100),
 * and `nowait = 0` in the else branch lands one slot earlier.
 * Reproduce: python3 tools/check_func.py --version pal func_0012B980 nonmatching/pal/core/func_0012B980.c --diff
 */
#include "common.h"

typedef struct {
    s32 sema;
    s32 *res;
    s32 x8;
    s32 fd;
    void *buf;
    s32 size;
    s32 x18;
    s32 idx;
} ReadArg_12B980;
typedef struct {
    s32 res;
    s32 flags;
} Fd_12B980;
typedef struct {
    s32 attr;
    s32 option;
    s32 init_count;
    s32 max_count;
    s32 numWaitThreads;
    void *name;
} Sema_12B980;

extern ReadArg_12B980 D_001A7B40;
extern u8 D_001A9040[];
extern u8 D_001A9240[];
extern u8 D_001A8780[];
extern char D_00193108[];
extern s32 D_00164724[];
extern s32 D_00164734;
extern s32 D_001646A0[];
extern void *func_0012AB60(u32 arg0);
extern s32 func_0012AFE0(void);
extern void func_0012B010(void);
extern s32 func_00126BA0(Sema_12B980 *);
extern s32 func_00126BB0(s32);
extern void func_00126BC0(s32);
extern void func_00126BE0(s32);
extern void func_00129CE0(void *, s32);
extern s32 func_0012AA70(void *, s32, s32, void *, s32, void *, s32, void *, void *, s32);

s32 func_0012B980(u32 fd, void *buf, s32 size) {
    ReadArg_12B980 *arg;
    Fd_12B980 *f;
    s32 flags;
    s32 mode;
    s32 nowait;
    s32 s;
    s32 i;
    s32 ok;
    Sema_12B980 sp;
    s32 res[4];

    arg = &D_001A7B40;
    f = func_0012AB60(fd);
    ((s32 (*)(s32))func_0012AFE0)(2);
    if (D_00164724[0] == 0 || f == 0 || (flags = f->flags) == 0) {
        func_0012B010();
        return -9;
    }
    arg->fd = f->res;
    arg->idx = ((u8 *)f - D_001A9040) >> 4;
    sp.option = 1;
    sp.name = D_00193108;
    mode = flags & 0x8000;
    arg->buf = buf;
    arg->size = size;
    sp.init_count = 0;
    s = func_00126BA0(&sp);
    arg->res = res;
    arg->sema = s;
    arg->x8 = 4;
    if (mode) {
        func_00126BE0(D_00164734);
        nowait = mode;
        for (i = 0; i < 0x20; i++) {
            if (D_001646A0[i] == -1) {
                D_001646A0[i] = arg->sema;
                arg->sema = -arg->sema;
                break;
            }
        }
        func_00126BC0(D_00164734);
    } else {
        nowait = 0;
    }
    if (!(flags & 0x20000000)) {
        func_00129CE0(buf, size);
    }
    func_00129CE0(arg, 0x20);
    if (func_0012AA70(D_001A9240, 2, 0, &D_001A7B40, 0x20, D_001A8780, 4, 0, 0, nowait) < 0) {
        func_00126BB0(s);
        func_0012B010();
        return -0xB;
    }
    ok = *(s32 *)((u32)D_001A8780 | 0x20000000);
    func_0012B010();
    if (ok == 0) {
        func_00126BB0(s);
        return -0xB;
    }
    if (nowait) {
        func_00126BB0(s);
        return 0;
    }
    func_00126BE0(s);
    func_00126BB0(s);
    return res[0];
}
