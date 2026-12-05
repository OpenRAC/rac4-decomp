/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 18/168. Seven words differ in record-address allocation and the order of the height and index loads.
 * Unsigned shifts compute record offsets modulo 32 bits. The shifted
 * HI16/LO16 pair resolves to the same PAL address, 0x00222A20.
 * Reproduce: python3 tools/check_func.py --version pal func_L13_004DE878 nonmatching/pal/l13_maraxus_prison/func_L13_004DE878.c --diff
 */

typedef int u128 __attribute__((mode(TI)));

extern void func_00474368(u8 *, s32, s32);
extern void func_00470FD0(u8 *);
extern u8 *D_00222A20;

// State 0: set state 1, store -1 at +0x6E, and when both pvar indices are set copy the
// record vector at +0x30 and the height delta into pvars. Returns 1.
s32 func_L13_004DE878(u8 *arg0) {
    u8 *vars;
    s32 index;
    u8 *rec;
    f32 height;

    vars = *(u8 **)(arg0 + 0xAC);
    func_00474368(arg0, 1, -1);
    *(s16 *)(arg0 + 0x6E) = -1;
    index = *(s32 *)(vars + 0xC);
    if (index != 0 && *(s32 *)(vars + 0x10) != 0) {
        rec = (u8 *)(((u32)index << 7) + (u32)D_00222A20);
        *(u128 *)(arg0 + 0x10) = *(u128 *)(rec + 0x30);
        height = *(f32 *)(rec + 0x38);
        *(f32 *)(vars + 0x24) = *(f32 *)((u8 *)((u32)D_00222A20 + ((u32)*(s32 *)(vars + 0x10) << 7)) + 0x38) - height;
        func_00470FD0(arg0);
        *(u8 *)(arg0 + 0x31) = 0;
        *(u16 *)(arg0 + 0x34) |= 0x105;
    }
    return 1;
}
