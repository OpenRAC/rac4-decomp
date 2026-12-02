/* PAL SCES_532.85 near miss.
 * SIZE 316/320. The reconstructed return gate saves an additional register and schedules the masked flag differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0043B708 nonmatching/pal/l41_battledome_tower/func_L41_0043B708.c --diff
 */
extern u8 *D_0021E078;
extern s32 func_L41_0043B3A8(u8 *);
extern s32 func_L41_0043B318(u8 *);
extern u8 *func_L41_0043B598(s32);
extern u8 func_0054A308(s32, u8 *);
extern s32 func_00549368(s32, u8 *);
extern s32 func_00549398(s32, u8 *);
extern void func_L41_0043B328(u8 *);

/* Accepts arg1 unless the slot, the float gate or the two scores reject it. */
s32 func_L41_0043B708(u8 *arg0, u8 *arg1) {
    s32 result;
    u8 flag;
    u8 *ptr;
    u8 *obj;
    s32 scoreA;
    s32 scoreB;

    result = 0;
    flag = 0;
    if (func_L41_0043B3A8(arg1) != 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x25D4) == 0x14) {
        goto out;
    }
    ptr = *(u8 **)(arg0 + 0x2EFC);
    if (ptr != 0 && ptr[0x27B] != 0) {
        flag = (u8)(*(s32 *)(arg0 + 0x25CC) == 0x31);
    }
    if (flag != 0) {
        goto out;
    }
    if (*(s32 *)(arg0 + 0x25CC) == 0x31) {
        goto out;
    }
    if (!(*(f32 *)(arg0 + 0x2E20) > 0.0f)) {
        goto out;
    }
    if (func_L41_0043B318(arg1) == 0) {
        func_L41_0043B328(arg1);
        goto out;
    }
    obj = func_L41_0043B598(**(s32 **)(arg1 + 0xAC));
    if (obj == 0) {
        goto out;
    }
    if (func_0054A308(*(s32 *)(arg0 + 0x26E4), obj) == 0) {
        result = 1;
        goto out;
    }
    if (D_0021E078[0x20] != 0) {
        goto out;
    }
    scoreA = func_00549368(*(s32 *)(arg0 + 0x26E4), obj);
    scoreB = func_00549398(*(s32 *)(arg0 + 0x26E4), obj);
    if (scoreA < scoreB) {
        result = 1;
    }
out:
    return result;
}
