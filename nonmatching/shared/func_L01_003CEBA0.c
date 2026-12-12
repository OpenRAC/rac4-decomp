/* Not matching yet: BYTES 6/200 (tools/try_func.py func_L01_003CEBA0 --diff). Not part of the build. */
typedef void (*ActionCallback)(s32, f32, f32, f32, s32);
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);
extern s32 D_00220B70;
extern s32 D_0021DE10;
u8 D_00220BB4 = 0;

// Fire action 0x2620 with the player's ids and two floats; on level 0xB toggle a flag and fire 0x26EE when it turns on.
void func_L01_003CEBA0(s32 a0, f32 x, f32 y) {
    ActionCallback *cb;
    u8 *p;

    cb = func_L00_005DEBD0(0x2620, 0, 8);
    if (cb != 0 && D_00220B70 != 0) {
        p = *(u8 **)(D_00220B70 + 0xAC);
        (*cb)(p[9], *(s16 *)(p + 0xA), x, y, a0);
        if (D_0021DE10 == 0xB) {
            D_00220BB4 ^= 1;
            if (D_00220BB4 != 0) {
                cb = func_L00_005DEBD0(0x26EE, 0, 4);
                if (cb != 0) {
                    ((void (*)(void))*cb)();
                }
            }
        }
    }
}
