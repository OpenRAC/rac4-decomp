/* PAL near miss.
 * SIZE ours 164 / retail 136. The six scene parameters use PAL data symbols.
 * The compiler expands their retail GP-relative accesses.
 * Reproduce with:
 * python3 tools/check_func.py --version pal func_L01_00458438 nonmatching/pal/l01_dreadzone_station/func_L01_00458438.c --diff
 */
#include "common.h"

extern s32 D_00221818;
extern s32 D_0022181C;
extern s32 D_00221820;
extern f32 D_00221828[2];
extern f32 D_00221830[2];
extern f32 D_00221838[2];

extern void func_L01_0058CDE8(u8 *);
extern void func_L01_00516098(u8 *);

/* On the first visit, fill the object's parameter block, then always start it. */
void func_L01_00458438(u8 *obj) {
    u8 *vars;
    s32 one;

    one = 1;
    if (obj[0x20] == 0) {
        vars = *(u8 **)(obj + 0xAC);
        obj[0x20] = (u8)one;
        *(void **)(vars + 0x14) = D_00221828;
        *(void **)(vars + 0x10) = D_00221830;
        *(s32 *)(vars + 0x0C) = 2;
        *(s32 *)(vars + 0x04) = D_00221818;
        *(s32 *)(vars + 0x18) = D_0022181C;
        *(void **)(vars + 0x08) = D_00221838;
        *(s32 *)(vars + 0x1C) = D_00221820;
        *(s32 *)(vars + 0x00) = 0;
        *(s32 *)(vars + 0x20) = D_0022181C;
        func_L01_0058CDE8(obj);
    }
    func_L01_00516098(obj);
}
