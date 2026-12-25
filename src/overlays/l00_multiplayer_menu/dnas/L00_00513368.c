/* cflags: @ee296 -O2 -G0 -falign-jumps=1 */
#include "common.h"
#include "names/levels.h"

extern s32 func_L00_004EFEC8(void *arg0);
extern s32 func_L00_004EFF08(void *arg0);
extern s32 func_L00_004F0420();
extern s32 dnas_build_device_report(u8 *arg0, u8 *arg1);
extern s32 func_L00_005096E8(void *arg0);
extern s32 func_L00_00509800(void *arg0);
extern s32 func_L00_00509A00();
extern u8 D_004889E4[];
extern s32 D_00498C68[];

// Writes several sections to the output buffer and returns the length or an error.
s32 func_L00_00513368(u8 *arg0) {
    u8 *p;
    u8 *src;
    u8 *base;
    u32 i;
    s32 n;
    char empty[1];

    p = arg0 + func_L00_004EFEC8(arg0);
    p += func_L00_004EFF08(p);
    base = D_004889E4;
    src = base + 0x10000;
    n = dnas_build_device_report(base, src);
    if (n < 0) {
        return n;
    }

    for (i = 0; i < 0x100; i++) {
        p[i] = src[i];
    }
    p += n;

    n = func_L00_00509A00();
    if (n < 0) {
        empty[0] = 0;
        return func_L00_004F0420(empty);
    }

    if (n > 0 && (D_00498C68[0] & 1) == 0) {
        n = func_L00_005096E8(p);
        if (n < 0) {
            return n;
        }
        p += n;
        n = func_L00_00509800(p);
        if (n < 0) {
            return n;
        }
        p += n;
    }
    return p - arg0;
}
