/* cflags: -ffast-math -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 116/112. The indirect callback address is built before the call, leaving a nop instead of the low-half load in its delay slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L06_00401BE0 nonmatching/pal/l06_temple_of_shaar/func_L06_00401BE0.c --diff
 */
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern s32 D_00222694;
extern u8 D_00222418[];
extern void func_L06_00401C50();
extern void func_00449A28(void *, void (*)(), void *);

// When vars+0x10 names another record, register func_L06_00401C50 if the higher of the two
// levels at +4 is still below 0.995.
void func_L06_00401BE0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 index = *(s32 *)(vars + 0x10);
    u8 *other;
    f32 level;

    if (index != -1) {
        other = *(u8 **)((u8 *)(D_00222694 + (index << 8)) + 0xAC);
        level = MAX(*(f32 *)(other + 4), *(f32 *)(vars + 4));
        if (level < 0.995f) {
            func_00449A28(D_00222418, func_L06_00401C50, moby);
        }
    }
}
