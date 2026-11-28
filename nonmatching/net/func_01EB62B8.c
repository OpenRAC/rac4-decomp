/* Not matching yet: SIZE ours 332 / retail 336 (tools/try_func.py func_01EB62B8 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
extern void func_0011A370(u8 *, u8 *, s32);
extern u8 *func_01EB6788(s32, u32, s32);

s32 func_01EB62B8(u8 *arg0, u8 *arg1, u8 *arg2) {
    u32 size;
    u8 *var_s2;
    s32 var_s1;
    u8 *var_s0;
    u8 *temp;

    if (arg0 != NULL && *(s32 *)(arg0 + 8) != 0 && *(s32 *)arg0 != 0 &&
        arg2 != NULL && *(s32 *)(arg2 + 0x40) != 0) {
        size = *(u32 *)(arg2 + 0x40) + 8;
        if ((u32)(*(s32 *)arg0 - *(s32 *)(arg0 + 4)) >= size) {
            temp = func_01EB6788(*(s32 *)(arg0 + 8), size, *(s32 *)arg0);
            if (temp != NULL) {
                *(s32 *)temp = *(s32 *)(arg2 + 0x40);
                var_s1 = *(s32 *)(arg2 + 0x44) - 1;
                var_s2 = temp + 8;
                if (var_s1 >= 0) {
                    var_s0 = arg2 + 4 + var_s1 * 8;
                    do {
                        if (*(s32 *)(var_s0 - 4) != 0) {
                            if (*(s32 *)var_s0 != 0) {
                                func_0011A370(var_s2, *(u8 **)(var_s0 - 4), *(s32 *)var_s0);
                                var_s2 += *(s32 *)var_s0;
                            }
                        }
                        var_s1 -= 1;
                        var_s0 -= 8;
                    } while (var_s1 >= 0);
                }
                if (arg1 == NULL) {
                    *(s32 *)(temp + 4) = *(s32 *)(arg0 + 0xC);
                    *(s32 *)(arg0 + 0xC) = (s32)temp;
                } else {
                    *(s32 *)(temp + 4) = *(s32 *)(arg1 + 4);
                    *(s32 *)(arg1 + 4) = (s32)temp;
                }
                *(s32 *)(arg0 + 4) += size;
                return 0;
            }
        }
        return 0x12D;
    }
    return 2;
}
