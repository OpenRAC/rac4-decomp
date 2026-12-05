/* PAL SCES_532.85 near miss.
 * SIZE 264/208. The compiler inserts additional widening instructions before packing the float components.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0071BB10 nonmatching/pal/l00_multiplayer_menu/func_L00_0071BB10.c --diff
 */
#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_L00_0071BC90(s32);
extern void func_L00_0071BAB0(void);
extern void func_L00_0071BD10(void);
extern s32 D_00223360;
extern s32 D_00223340[];
extern s32 D_00223350[];
extern u128 D_003B1820[];

/* Store one menu point and advance the shared slot counter. */
void func_L00_0071BB10(s32 index, s32 a1, s32 a2, f32 fx, f32 fy, f32 fz) {
    u32 x;
    u32 y;
    u32 z;
    u128 packed;
    u128 *row;
    s32 next;

    func_L00_0071BC90(index);
    func_L00_0071BAB0();
    x = *(u32 *)&fx;
    z = *(u32 *)&fz;
    y = *(u32 *)&fy;
    packed = __builtin_pcpyld(__builtin_pextlw((u128)0, (u128)y), __builtin_pextlw((u128)x, (u128)z));
    row = (u128 *)((u8 *)D_003B1820 + (index << 4));
    next = D_00223360 + 1;
    *row = packed;
    D_00223340[index] = a1;
    D_00223350[index] = a2;
    D_00223360 = next;
    func_L00_0071BD10();
}
