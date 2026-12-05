/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 344/340. Folding the profile field offset into its address leads to an extra argument move.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00734F80 nonmatching/pal/l00_multiplayer_menu/func_L00_00734F80.c --diff
 */
extern void func_L00_0070B858(u8 *);
extern u8 D_001721E0[];
extern u8 *D_0021E070;
extern void func_0015F0E0(s32);
extern s32 D_001DFC60;
extern u8 D_001EE680[];
extern u8 *D_0021DE60;
extern void func_00161AF8(void);
extern s32 D_0021DDB8;
extern void func_00161AA8(s32);
extern void func_00162768(s32);
extern void func_0045D258(s32, s32, s32);
extern s32 D_0021DBCC;

/* Arm the menu, publish the profile word, then fold 16 state bytes into the CRC. */
void func_L00_00734F80(u8 *obj) {
    u8 *state;
    s32 saved;
    s32 word;
    s32 i;
    s32 bit;
    s32 poly;

    obj[0x274] = 1;
    func_L00_0070B858(obj);
    if (D_001721E0[0x250] != 0) {
        D_0021E070[0x10E] = 7;
        word = *(s32 *)(D_001721E0 + 0x218);
        *(s32 *)(D_0021E070 + 0x1A0) = word;
        func_0015F0E0(word);
    }
    D_001DFC60 = 0;
    (*(void (**)(u8 *))(*(u8 **)(obj + 0x58) + 0x140))(obj);
    D_0021DE60 = D_001EE680;
    state = D_0021E070;
    state[0x1A8] = state[0x1A6];
    func_00161AF8();
    saved = D_0021DDB8;
    func_00161AA8(0);
    if ((u32)(D_0021E070[0x1A9] - 2) >= 3) {
        func_00162768(0);
    }
    func_0045D258(saved, 0, -1);
    state = D_0021E070;
    if (state != NULL) {
        poly = 0xEDB88320;
        i = 0;
        do {
            D_0021DBCC ^= state[i];
            for (bit = 7; bit >= 0; bit--) {
                if (D_0021DBCC & 1) {
                    D_0021DBCC = (D_0021DBCC >> 1) ^ poly;
                } else {
                    D_0021DBCC >>= 1;
                }
            }
            i += 1;
        } while (state != NULL && i < 16);
    }
}
