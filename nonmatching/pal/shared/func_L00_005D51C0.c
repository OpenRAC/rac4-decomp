/* Not matching yet: SIZE ours 196 / disc 204. Sizes the output, clears the three regions and records the count. Call and prologue scheduling differ. */
/* cflags: @ee296 -O2 -G8 */
/* Reproduce with python tools/check_func.py --version pal func_L00_005D51C0 nonmatching/pal/shared/func_L00_005D51C0.c --diff */
#include "common.h"

typedef struct {
    s32 count;
    s32 extra;
    u8 data[1];
} AssetCountBlock;

extern s32 D_0021E734[];
extern s32 D_L00_0021E9E0, D_L00_0021E9C4, D_L00_0021E9D4, D_L00_0021E9DC, D_L00_0021E9D8, D_L00_0021E9E4;
extern u8 *D_L00_00222554, D_L00_00244318[], D_L00_002443D8[];
extern void func_00453E20(void *, s32, u32);
extern s32 func_L00_005D2B10(s32, s32);

void func_L00_005D51C0(const AssetCountBlock *input, void *unused, u8 **destination) {
    s32 count = input->count;
    const u8 *data = input->data;
    s32 total;

    D_L00_0021E9E0 = input->extra;
    if (D_0021E734[0] == 1) {
        D_L00_0021E9E0 = 500;
    }
    total = count + D_L00_0021E9C4 + D_L00_0021E9E0;
    D_L00_0021E9DC = count;
    D_L00_0021E9D8 = 0;
    total += D_L00_0021E9D4;
    D_L00_0021E9E4 = (u32)(D_L00_0021E9E0 + D_L00_0021E9D4) << 8;
    D_L00_00222554 = *destination;
    func_00453E20(*destination, 0, (u32)total << 8);
    D_L00_0021E9D8 = func_L00_005D2B10((s32)data, count);
    func_00453E20(D_L00_00244318, 0, 0xC0);
    func_00453E20(D_L00_002443D8, 0, 0xC0);
}
