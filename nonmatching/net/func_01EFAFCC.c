/* Not matching yet: BYTES 51/204 (tools/try_func.py func_01EFAFCC --diff). Not part of the build. */
/* cflags: -fno-schedule-insns2 -mno-split-addresses */
extern char D_0019D240[];
extern void func_01F0C090(char *arg0, s32 arg1);
extern void func_01EFAA2C(void *arg0, s32 arg1);
extern void func_01EFA118(void *arg0, s32 arg1, s32 arg2);

void func_01EFAFCC(u8 *a0)
{
    s32 v;
    s32 a1;
    s32 v1;

    v = *(s32 *)(a0 + 0xE0);
    *(s32 *)(a0 + 0xD4) = v;
    if (v < 0) {
        func_01F0C090(D_0019D240, 0x60F);
    }
    a1 = *(s32 *)(a0 + 0xF4);
    if (*(s16 *)(*(s32 *)(a0 + 0x118) + (((a1 << 1) + a1) << 2) + 2) >= *(s32 *)(a0 + 0xE0)) {
        return;
    }
    if (a1 == *(s32 *)(a0 + 0xF0) + *(s32 *)(a0 + 0x100) - 1) {
        func_01EFA118(a0, 0x7F, 1);
        return;
    }
    v1 = a1 + 1;
    *(s32 *)(a0 + 0xF4) = v1;
    if (v1 >= *(s32 *)(a0 + 0xBC)) {
        func_01F0C090(D_0019D240, 0x61A);
    }
    func_01EFAA2C(a0, *(s32 *)(*(s32 *)(a0 + 0x80)));
}
