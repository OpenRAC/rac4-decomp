/* cflags: @ee29 -O2 -G0 */
#include "common.h"

typedef struct {
    s32 f0;
    s32 *f4;
    s32 f8;
    char fC[0x400];
    u8 f40C[0x400];
    s32 f80C;
    u32 f810;
    s32 f814;
    u32 f818;
} Type1;

extern s32 D_00164724[];
extern u8 D_00193288[];
extern Type1 D_1A7B40[];
extern u8 D_1A8780[];
extern u8 D_1A9240[];

extern int func_00126BA0();
extern int func_00126BB0();
extern void func_00126BE0(s32);
extern void func_00129CE0(void *, s32);
extern s32 func_0012AA70(void *client, s32 command, u32 mode, const void *send, s32 sendSize, void *receive, s32 receiveSize, void (*complete)(void *), void *argument, s32 failFast);
extern s32 func_0012AFE0();
extern void func_0012B010(void);
extern void func_0012B068(void);

/* Copies a name and an optional block into the request at D_1A7B40, submits it and returns the reply word or a negative error. */
s32 func_0012BF10(u8 *arg0, s32 arg1, u8 *arg2, u32 arg3, s32 arg4, u32 arg5) {
    s32 sp10[8];
    s32 res;
    s32 i;
    u32 j;
    s32 r;
    s32 cmd;
    s32 temp;
    Type1 *p;

    func_0012AFE0(0x17);
    p = D_1A7B40;
    if (D_00164724[0] == 0) {
        func_0012B068();
    }
    for (i = 0; i < 0x400; i++) {
        if ((p->fC[i] = arg0[i]) == 0) {
            break;
        }
    }
    if (i == 0x400) {
        p->fC[0x3FF] = 0;
    }
    if (arg3 >= 0x401 || arg5 >= 0x401) {
        goto fail;
    }
    if (arg1 == 0x4601) {
        if (*(s32 *)(arg2 + 4) == 0) {
            func_0012B010();
            return 0;
        }
        if (*(s32 *)(arg2 + 0xC) == 0) {
fail:
            func_0012B010();
            return -0x16;
        }
    }
    for (j = 0; j < arg3; j++) {
        p->f40C[j] = arg2[j];
    }
    p->f810 = arg3;
    sp10[1] = 1;
    sp10[5] = (s32)D_00193288;
    p->f80C = arg1;
    sp10[2] = 0;
    r = func_00126BA0(sp10);
    p->f818 = arg5;
    p->f4 = &res;
    p->f8 = 4;
    p->f814 = arg4;
    p->f0 = r;
    if (arg1 == 0x4601) {
        cmd = 0x1C;
        func_00129CE0(*(void **)(arg2 + 8), *(s32 *)(arg2 + 4) * *(s32 *)(arg2 + 0xC));
    } else {
        cmd = 0x17;
    }
    func_00129CE0(D_1A7B40, 0x81C);
    if (func_0012AA70(D_1A9240, cmd, 0, D_1A7B40, 0x81C, D_1A8780, 4, 0, 0, 0) < 0) {
        func_00126BB0(r);
        func_0012B010();
        return -0xB;
    }
    temp = *(s32 *)((u32)D_1A8780 | 0x20000000);
    func_0012B010();
    if (temp == 0) {
        func_00126BB0(r);
        return -0xB;
    }
    func_00126BE0(r);
    func_00126BB0(r);
    return res;
}
