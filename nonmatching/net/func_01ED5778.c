/* Not matching yet: SIZE ours 216 / retail 232 (tools/try_func.py func_01ED5778 --diff). Not part of the build. */
extern void func_01ED5590(s32 a0);
extern s32 func_01ED55A0(void);
extern void *func_01ED5638(void *p);
extern void func_01ED5710(s32 *a0);
extern void func_01ED5720(void *a0);
extern s32 func_01ED5DD0(s32 a0, s32 a1, s32 a2, void *a3);

s32 func_01ED5778(void) {
    u8 a[0xC4];
    u8 b[0xEC];
    s32 v1c0;
    s32 s0 = 0;
    u8 *pb;

    if (func_01ED55A0() == 2) {
        func_01ED5590(0);
        return -0xA;
    }
    if (func_01ED55A0() == 1) {
        func_01ED5590(0);
        func_01ED5710(&v1c0);
        if (v1c0 != 0x12) {
            if (v1c0 == 0x2D) {
                func_01ED5720(a);
                func_01ED5638(&a[0x94]);
                s0 = func_01ED5DD0(1, 0xF3, 0xC4, a);
            }
        } else {
            pb = b;
            func_01ED5720(pb);
            func_01ED5638(&b[0xBC]);
            s0 = func_01ED5DD0(1, 0x1F, 0xEC, pb);
        }
    }
    return (s0 == 0) ? 0 : -0xA;
}
