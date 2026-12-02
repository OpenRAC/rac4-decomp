/* PAL SCES_532.85 near miss.
 * SIZE 156/160. The compiler keeps the record pointer in a different register and omits the extra copy before the float store.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0055EE78 nonmatching/pal/l41_battledome_tower/func_L41_0055EE78.c --diff
 */
extern void func_004B1080(s32 **, s32 **);
extern u8 D_00310278[];
extern u8 D_00310290[];

/* Select the entry for index and reset its value, flag and scale. */
u8 *func_L41_0055EE78(s32 index, s32 value) {
    s32 *first;
    s32 *second;
    u8 *entry;

    func_004B1080(&first, &second);
    if (*first == index) {
        index = 0;
    } else if (*second == index) {
        index = 1;
    }
    entry = D_00310290 + index * 0x34;
    *(s32 *)(entry + 0x1C) = -1;
    *(s32 *)(entry + 0x20) = value;
    D_00310278[0] = 1;
    *(f32 *)(entry + 4) = 1.0f;
    return entry;
}
