/* PAL SCES_532.85 near miss.
 * SIZE 340/388. The clear-bit scan and bounded retry loop are shorter than the branch-likely retail loops.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_004449E0 nonmatching/pal/l41_battledome_tower/func_L41_004449E0.c --diff
 */
extern u8 *D_00222798;
extern s32 func_00472E40(s32);

/* Picks a clear bit in block->f84, or clears the mask and re-rolls on a hit. */
s32 func_L41_004449E0(u8 *arg0) {
    u8 *block;
    s32 id;
    u8 *rec;
    s16 count;
    s32 bit;
    s32 i;
    s32 found;
    s32 mask;
    s32 tries;
    s32 *table;

    block = *(u8 **)(arg0 + 0xAC);
    id = *(s32 *)(block + 0x58);
    if (id == -1) {
        return 0;
    }
    rec = D_00222798 + id * 0x30 + 0x20;
    count = *(s16 *)(rec + 0x12);
    if (count < 2) {
        return 0;
    }
    bit = func_00472E40(count);
    mask = *(s32 *)(block + 0x84);
    if ((mask & (1 << bit)) == 0) {
        return bit;
    }
    found = 0;
    i = bit + 1;
    while (i < count) {
        if ((mask & (1 << i)) == 0) {
            found = 1;
            bit = i;
            break;
        }
        i += 1;
    }
    if (found == 0 && bit > 0) {
        i = 0;
        while (i < bit) {
            if ((mask & (1 << i)) == 0) {
                found = 1;
                bit = i;
                break;
            }
            i += 1;
        }
    }
    if (found != 0) {
        return bit;
    }
    *(s32 *)(block + 0x84) = 0;
    table = *(s32 **)(rec + 0x20);
    tries = 4;
    do {
        tries -= 1;
        bit = func_00472E40(*(s16 *)(rec + 0x12));
        if (*(s32 *)(block + 0x80) != table[bit]) {
            return bit;
        }
    } while (tries > 0);
    return bit;
}
