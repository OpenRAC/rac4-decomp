/* Not matching yet: BYTES 127/1444 (tools/try_func.py func_0049D430 --diff). Not part of the build. */
extern s32 func_00430E80(u32 key);
extern void *func_004964F0(void);
extern s32 func_00502940(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern s32 func_00504B90(u32 id, f32 amount);
extern s32 func_00504F68(u32 id, s32 enabled);
extern s32 func_00505040(u32 id, s32 enabled);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_005058E0(u32 id, f32 a, f32 b);
extern s32 func_00505DD0(u32 id, s32 amount);
extern s32 func_00506508(u32 id, s32 mask, s32 enabled);
extern void func_005065D8(s32 arg0, s32 arg1);
extern s32 func_00506B70(u32 key);

/* builds the widget tree of one two-row panel and attaches it to parent */
void func_0049D430(s32 parent, s32 index) {
    s32 i;

    func_00506B70((index << 12) + 0x110001);
    for (i = 0; i < 2; i++) {
        s32 base = index << 12;
        s32 root = 0x110001;


        func_00506B70(base + ((i << 8) + root) + 1);
        func_00504F68(base + ((i << 8) + root) + 1, 0);
        func_00506B70(base + ((i << 8) + root) + 2);
        func_005065D8(base + ((i << 8) + root) + 2, 1);
        func_00506508(base + ((i << 8) + root) + 2, 8, 1);
        func_00506B70(base + ((i << 8) + root) + 3);
        func_00506508(base + ((i << 8) + root) + 3, 2, 1);
        func_00430E80(base + ((i << 8) + root) + 4);
        func_005058E0(base + ((i << 8) + root) + 4, 0.02f, 0.02f * 5.0f);
        func_00504B90(base + ((i << 8) + root) + 4, -0.785398f);
        func_00505DD0(base + ((i << 8) + root) + 3, base + ((i << 8) + root) + 4);
        func_00430E80(base + ((i << 8) + root) + 5);
        func_005058E0(base + ((i << 8) + root) + 5, 0.02f, 0.02f * 5.0f);
        func_00504B90(base + ((i << 8) + root) + 5, 0.785398f);
        func_00505DD0(base + ((i << 8) + root) + 3, base + ((i << 8) + root) + 5);
        func_00430E80(base + ((i << 8) + root) + 6);
        func_005058E0(base + ((i << 8) + root) + 6, 0.02f, 0.02f * 5.0f);
        func_00504B90(base + ((i << 8) + root) + 6, 0.785398f);
        func_00505DD0(base + ((i << 8) + root) + 3, base + ((i << 8) + root) + 6);
        func_00430E80(base + ((i << 8) + root) + 7);
        func_005058E0(base + ((i << 8) + root) + 7, 0.02f, 0.02f * 5.0f);
        func_00504B90(base + ((i << 8) + root) + 7, -0.785398f);
        func_00505DD0(base + ((i << 8) + root) + 3, base + ((i << 8) + root) + 7);
        func_00505DD0(base + ((i << 8) + root) + 2, base + ((i << 8) + root) + 3);
        func_00430E80(base + ((i << 8) + root) + 8);
        func_00505DD0(base + ((i << 8) + root) + 2, base + ((i << 8) + root) + 8);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 2);
        func_00430E80(base + ((i << 8) + root) + 11);
        func_00505040(base + ((i << 8) + root) + 11, 1);
        func_00505328(base + ((i << 8) + root) + 11, 0x80808080);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 11);
        func_00430E80(base + ((i << 8) + root) + 12);
        func_00505040(base + ((i << 8) + root) + 12, 1);
        func_00505328(base + ((i << 8) + root) + 12, 0x80808080);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 12);
        func_00430E80(base + ((i << 8) + root) + 9);
        func_00505040(base + ((i << 8) + root) + 9, 1);
        func_00505328(base + ((i << 8) + root) + 9, 0x80808080);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 9);
        func_00430E80(base + ((i << 8) + root) + 10);
        func_00505040(base + ((i << 8) + root) + 10, 1);
        func_00505328(base + ((i << 8) + root) + 10, 0x80808080);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 10);
        func_00430E80(base + ((i << 8) + root) + 15);
        func_00505328(base + ((i << 8) + root) + 15, 0x8009098E);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 15);
        func_00430E80(base + ((i << 8) + root) + 16);
        func_00505328(base + ((i << 8) + root) + 16, 0x8009098E);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 16);
        func_00430E80(base + ((i << 8) + root) + 13);
        func_00505328(base + ((i << 8) + root) + 13, 0x8009098E);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 13);
        func_00430E80(base + ((i << 8) + root) + 14);
        func_00505328(base + ((i << 8) + root) + 14, 0x8009098E);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 14);
        func_00502940((s32)func_004964F0(), 0, 0, 1, 0, base + ((i << 8) + root) + 17);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 17);
        func_00502940((s32)func_004964F0(), 0, 1, 1, 0, base + ((i << 8) + root) + 50);
        func_00505DD0(base + ((i << 8) + root) + 1, base + ((i << 8) + root) + 50);
        func_00505DD0(base + root, base + ((i << 8) + root) + 1);
    }
    func_00505DD0(parent, (index << 12) + 0x110001);
}
