/* PAL SCES_532.85 near miss.
 * SIZE 252/244. The stack frame size differs, along with the out-slot address and table addressing.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_004100E0 nonmatching/pal/l41_battledome_tower/func_L41_004100E0.c --diff
 */
extern u8 D_0036D600[];
extern void *func_L01_006BA588(s32, s32, s32, s32);
extern void func_0053DE58(void *, void *, s32);

/* Publishes arg1/arg2/arg3 and records a byte on the level-41 slot block. */
void func_L41_004100E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *handle;
    s32 word;
    s8 byte;

    handle = func_L01_006BA588(arg0, 3, 0, 0xFA);
    if (handle != 0) {
        word = arg1;
        func_0053DE58(handle, &word, 4);
        byte = (s8)arg2;
        func_0053DE58(handle, &byte, 1);
        byte = (s8)arg3;
        func_0053DE58(handle, &byte, 1);
    }
    if (arg2 == 1) {
        D_0036D600[arg1 + 0x594] = (u8)arg3;
    } else if (arg2 == 2) {
        D_0036D600[arg1 + 0x59E] = (u8)arg3;
    } else if (arg2 == 3) {
        D_0036D600[arg1 + 0x5A8] = (u8)arg3;
    }
    *(s32 *)&D_0036D600[(arg1 << 2) + 0x5B4] = 0;
}
