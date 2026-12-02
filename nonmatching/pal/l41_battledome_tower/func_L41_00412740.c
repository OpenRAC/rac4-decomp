/* PAL SCES_532.85 near miss.
 * SIZE 328/336. The masked flag and the shared return are shorter than retail.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_00412740 nonmatching/pal/l41_battledome_tower/func_L41_00412740.c --diff
 */
extern s32 D_0021E714;
extern u8 *D_0021E078;
extern s32 func_L41_00412458(u8 *);
extern s32 func_L41_00411F68(u8 *);
extern s32 func_L41_00411FC8(u8 *);
extern s32 func_L41_00411FD8(u8 *);
extern s32 func_L41_00411FE8(u8 *);

/* Same gate as func_L41_0043B708, then a float test and an optional late call. */
s32 func_L41_00412740(u8 *arg0, u8 *arg1) {
    s32 result;
    u8 flag;
    u8 *ptr;

    result = 0;
    flag = 0;
    if (func_L41_00412458(arg1) != 0) {
        return result;
    }
    if (*(s32 *)(arg0 + 0x25D4) == 0x14) {
        return result;
    }
    ptr = *(u8 **)(arg0 + 0x2EFC);
    if (ptr != 0 && ptr[0x27B] != 0) {
        flag = *(s32 *)(arg0 + 0x25CC) == 0x31;
    }
    if (flag != 0) {
        return result;
    }
    if (*(s32 *)(arg0 + 0x25CC) == 0x31) {
        return result;
    }
    if (!(*(f32 *)(arg0 + 0x2E20) > 0.0f)) {
        return result;
    }
    if (func_L41_00411F68(arg1) != 0) {
        result = 1;
        return result;
    }
    if (func_L41_00411FC8(arg1) != 0) {
        result = 1;
        return result;
    }
    if (func_L41_00411FD8(arg1) == 0) {
        return func_L41_00411FE8(arg1) != 0;
    }
    result = *(f32 *)(arg0 + 0x2E20) < *(f32 *)(arg0 + 0x2F24);
    if (D_0021E714 != 1) {
        return result;
    }
    if (D_0021E078[0x32] == 0) {
        return result;
    }
    if (*(s32 *)(arg0 + 0x2F14) == 1) {
        result = 0;
    }
    return result;
}
