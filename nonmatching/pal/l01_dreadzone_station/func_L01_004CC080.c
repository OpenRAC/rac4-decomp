/* cflags: -ffast-math */
/* PAL SCES_532.85 near miss.
 * SIZE 220/228. The saved object registers differ and the compiler omits two nops before the divide.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004CC080 nonmatching/pal/l01_dreadzone_station/func_L01_004CC080.c --diff
 */
extern u8 *D_00222E14;
extern s32 func_L01_004CC260(u8 *object, u8 *state);

/* Average func_L01_004CC260 over up to four class-0x2037 mobys named by the private state. */
f32 func_L01_004CC080(u8 *object) {
    s32 i = 3;
    u8 *state = *(u8 **)(object + 0xAC);
    s32 sum = 0;
    s32 *slot = (s32 *)state;
    f32 value;

    for (; i >= 0; i--, slot++) {
        s32 id = *slot;
        u8 *moby;
        u8 *child;

        if (id == -1) {
            continue;
        }
        moby = D_00222E14 + (id << 8);
        if (moby == NULL || *(s16 *)(moby + 0xBC) != 0x2037) {
            continue;
        }
        child = *(u8 **)(moby + 0xAC);
        if (child == NULL) {
            continue;
        }
        sum += func_L01_004CC260(object, child);
    }
    value = (f32)sum / *(f32 *)(state + 0x60);
    value = value > 1.0f ? 1.0f : value;
    value = value < 0.0f ? 0.0f : value;
    return value;
}
