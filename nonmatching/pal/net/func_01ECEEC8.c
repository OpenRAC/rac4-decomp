/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
/*
 * PAL SCES_532.85 near miss. BYTES 8/180 (2 words differ).
 *
 * The message byte and active-index load appear in the opposite order. The third argument is a
 * selector rather than a message length. The dispatch contract must provide at least four
 * readable bytes and a valid active node if the handler reaches the final status check.
 *
 * Reproduce from the clone root:
 *   python3 tools/check_func.py --version pal func_01ECEEC8__pal nonmatching/pal/net/func_01ECEEC8.c --diff
 */
typedef struct {
    char pad00[0xC];
    s32 unkC;
    char pad10[0x10];
    s32 unk20;
} Node;

extern s32 func_01EA47E8(s32 *table, u32 index);
extern void func_01EA0368(s32 *arg0, s32 arg1);
extern void func_01ECF1A0(s32 *arg0, u32 arg1, s32 arg2, s32 arg3);

s32 func_01ECEEC8__pal(s32 *arg0, s32 arg1, u32 arg2, u8 *arg3) {
    Node *temp_v0;
    s32 temp_a2;
    s32 temp_s2;
    u8 state;

    if (arg0 == 0) {
        return -1;
    }
    temp_a2 = arg2 < 0x100;
    if (temp_a2 == 0) {
        return -1;
    }
    temp_v0 = (Node *)func_01EA47E8(arg0, arg3[1]);
    if (temp_v0 == 0) {
        return -1;
    }
    if (temp_v0->unk20 == 0) {
        return -1;
    }
    state = arg3[0];
    temp_s2 = arg0[0x101];
    temp_v0->unkC = state;
    if (temp_s2 == 0x100) {
        return -1;
    }
    func_01EA0368(arg0, arg3[1]);
    if ((*(Node **)((u8 *)arg0 + (temp_s2 << 2)))->unkC == 5) {
        func_01ECF1A0(arg0, arg3[1], arg3[2], arg3[3]);
    }
    return 4;
}
