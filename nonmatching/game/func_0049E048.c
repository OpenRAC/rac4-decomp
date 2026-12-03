/* Not matching yet: SIZE ours 236 / retail 248 (tools/try_func.py func_0049E048 --diff). Not part of the build. */
extern void *func_004964F0(void);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_00504F68(s32 id, s32 enabled);
extern s32 func_00505DD0(s32 id, s32 amount);
extern void func_00506B70(s32 id, s32 amount);

void func_0049E048(s32 arg0, s32 arg1)
{
    s32 base = arg1 << 6;
    s32 s0;
    s32 s1;
    s32 i;

    func_00506B70(base + 0x120001, base);

    i = 0;
    s1 = base + 0x120004;
    s0 = base + 0x120002;
    do {
        i -= 1;
        func_00502940((s32)func_004964F0(), 0, 2, 1, 0, s0);
        func_00505DD0(base + 0x120001, s0);
        func_00504F68(s0, 0);
        s0 += 0x20;
        func_00504F68(s1, 0);
        s1 += 0x20;
    } while (i >= 0);

    func_00505DD0(arg0, base + 0x120001);
}
