/* PAL SCES_532.85 near miss.
 * SIZE 220/228. Register allocation exchanges the table and flag and keeps the original index live.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00715528 nonmatching/pal/l00_multiplayer_menu/func_L00_00715528.c --diff
 */
extern s32 func_L00_007697C0(s32);

/* Step the slot index backward (mode 3) or forward (mode 4 or 7), skipping 1s. */
s32 func_L00_00715528(u8 *obj, s32 mode) {
    s32 index = *(s32 *)(obj + 0x14A8);
    s32 original = index;
    u8 *slots;

    *(s32 *)(obj + 0x14AC) = original;
    if (mode == 3) {
        slots = obj + 0x1464;
        for (;;) {
            s32 prev = index;

            index -= 1;
            if (prev <= 0) {
                if (obj[0x14A4] != 1) {
                    index = *(s32 *)(obj + 0x14A8);
                    break;
                }
                index = *(s32 *)(obj + 0x60) - 1;
            }
            if (*(u8 *)((u32)slots + index) != 1) {
                break;
            }
        }
    } else if (mode == 4 || mode == 7) {
        s32 last = *(s32 *)(obj + 0x60) - 1;

        slots = obj + 0x1464;
        for (;;) {
            if (index < last) {
                index += 1;
            } else if (obj[0x14A4] == 1) {
                index = 0;
            } else {
                index = original;
                break;
            }
            if (*(u8 *)((u32)slots + index) != 1) {
                break;
            }
        }
    }
    if (index != original) {
        *(s32 *)(obj + 0x14A8) = index;
        func_L00_007697C0(5);
        return 1;
    }
    return 0;
}
