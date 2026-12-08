/* PAL SCES_532.85 near miss.
 * SIZE 168/180. The first lookup peels an iteration and extends the key again. Saved registers also differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004CC1A8 nonmatching/pal/l01_dreadzone_station/func_L01_004CC1A8.c --diff
 */
extern s32 D_003AB2E0[];

/* Look up a signed class id in the global pair table, then in the eight pairs at state+0x20. */
s32 func_L01_004CC1A8(u8 *object, u8 *arg1) {
    u8 *state = *(u8 **)(object + 0xAC);
    s32 result = 1;
    u16 id;
    s32 i;
    s32 *pair;
    s32 *slot;

    if (arg1 == NULL) {
        return 0;
    }
    slot = (s32 *)(state + 0x20);
    id = *(u16 *)(arg1 + 0xBC);
    if (state[0x64] != 0) {
        pair = D_003AB2E0;
        for (i = 0; i < 14; i++, pair += 2) {
            if (*pair == (s16)id) {
                result = pair[1];
                break;
            }
        }
    }
    for (i = 0; i < 8; i++, slot += 2) {
        if (*slot == (s16)id) {
            result = slot[1];
            break;
        }
    }
    return result;
}

/* December 8 PAL follow-up.
 * SIZE ours 168 / disc 180.
 * A bounded indexed form compiled to 160 bytes and a pointer-walk variant to 152, both farther
 * from 180. Retail materializes two sign extensions and distinct base addresses. Keep pointer
 * arithmetic within the table and resolve the level-local 0x003AB2E0 identity.
 */
