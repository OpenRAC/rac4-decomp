/* Ported from func_L01_00415C18 in OpenRAC rac3-uya-decomp-pal (src/levels/shared/L01_00415A58.c, GPL-3): the rac3 contributors' C, renamed to rac4's symbols. */
/* cflags: -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"
extern s32 func_00138FF0(void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_00126E20(s32);
extern s32 func_001392B0(void *, u8 *);
extern s32 D_001DFCF8[];
extern s32 screen_info;
/* from rac2-decomp's func_00285708 */
void func_L00_005C5428(s32 x, s32 y, s32 w, s32 h, u8 *dst) {
    u8 image[112];
    func_00138FF0(image, (D_001DFCF8[0] << 8) >> 16, (screen_info << 10) >> 16,
                  0x30, (s16)x, (s16)y, (s16)w, (s16)h);
    func_00126E20(0);
    func_001392B0(image, dst);
}
