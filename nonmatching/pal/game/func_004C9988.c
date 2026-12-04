/* PAL SCES_532.85 near miss.
 * SIZE 264/272. The compiler eliminates the second blez and its delay-slot instruction.
 * Reproduce: python3 tools/check_func.py --version pal func_004C9988 nonmatching/pal/game/func_004C9988.c --diff
 */
extern u8 D_0030E494[];
extern s32 D_0030D188[];
extern void func_004A1EA8(u8 *list);
extern s32 func_004E6F70(u8 *entry, s32 cap, s32 flags, s32 mode);
extern void func_004A2178(u8 *list, u8 *entry, s32 where);
extern void func_004A1F78(u8 *list, s32 index);
extern void func_0049CFC8(s32 slot, s32 count);

/* Fill the list from the 0x24-byte entries, clamp the selection, and set flag bit 1. */
void func_004C9988(void) {
    u8 *list = D_0030E494;
    u8 *entry = list - 0xF00;
    s32 selected = *(s32 *)(list + 0x54);
    s32 count;
    s32 last;

    func_004A1EA8(list);
    count = func_004E6F70(entry, 0x40, *(u8 *)(list + 0x94), 0);
    if (count > 0) {
        last = count - 1;
        do {
            func_004A2178(list, entry, -1);
            entry += 0x24;
            count -= 1;
        } while (count != 0);
        if (last < selected) {
            selected = last;
        }
        func_004A1F78(D_0030E494, selected > -1 ? selected : 0);
        func_0049CFC8(0, 1);
    } else {
        func_0049CFC8(0, 0);
    }
    D_0030D188[1] = (D_0030D188[1] & ~1) | 2;
}
