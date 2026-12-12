/* Not matching yet: BYTES 11/172 (tools/try_func.py func_0015B498 --diff). Not part of the build. */
/* cflags: -G0 */
extern void func_0015F4A0();
extern s32 func_01EC9730(s32 arg0, s32 arg1);

struct S {
    u8 pad0[0x8];
    s32 f8;
    u8 padC[0x4];
    s32 f10;
    u8 pad14[0x218 - 0x14];
    s32 f218;
    u8 pad21C[0x4];
    s32 f220;
    u8 pad224[0x250 - 0x224];
    u8 f250;
    u8 pad251[0x3];
    s32 f254;
    s32 f258;
};
extern struct S D_00172160;
extern s32 D_2120F4[];
extern void (*D_21DB94[])(void);

// Syncs the state block's counter at 0x254 with 0x10, then runs the optional callback.
void func_0015B498(void) {
    struct S *p = &D_00172160;
    struct S *q;
    s32 a;
    void (*fn)(void);

    a = p->f10;
    D_2120F4[0] = a;
    if (p->f258 == 1) {
        p->f250 = 1;
        p->f254 = a;
        func_0015F4A0();
    } else {
        p->f250 = 0;
        func_01EC9730((s32)&p->f254, p->f8);
        if (p->f10 == p->f254) {
            p->f250 = 1;
            func_0015F4A0();
        }
    }
    q = &D_00172160;
    q->f220 = q->f218;
    fn = D_21DB94[0];
    if (fn) {
        fn();
    }
}
