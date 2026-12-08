/* Not matched: PAL SCES_532.85.
 * Exact, but only with func_003F1020 declared unprototyped and called with no argument.
 * Retail calls func_003F1020 with no argument, but src/game/003F1020.c defines it with eight,
 * so it stays out of src/ until the two agree.
 * Reproduce: python3 tools/check_func.py --version pal func_00469D70 nonmatching/pal/game/func_00469D70.c --diff
 */
#include "common.h"

typedef struct Save {
    s32 size;
    u32 sum;
    u8 data[1];
} Save;

extern u32 func_00468B78(u8 *arg0, s32 arg1);
extern s32 func_003F1000(void);
extern s32 func_003F1038(s32, u8 *, u32 *);
extern s32 func_003F1978(s32, u32, u8 *);
extern s32 func_003F1020();

/* Checks the checksum of the block at arg0, then hands its data to the
 * func_003F1000/func_003F1038/func_003F1978/func_003F1020 sequence; *arg2 gets
 * each step's result. On failure the arg1 bytes of the block are cleared and
 * an error code (1, 4, 5, 6, 7) is returned; 9 on a bad checksum. */
s32 func_00469D70(Save *arg0, u32 arg1, s32 *arg2)
{
    s32 ret = 0;
    u8 *data = arg0->data;
    s32 size = arg0->size;
    u32 len;
    u32 i;
    s32 v;

    if (arg0->sum != func_00468B78(data, size)) {
        *arg2 = 0;
        return 9;
    }
    *arg2 = func_003F1000();
    if (*arg2 == 0) {
        u32 err = 0x80000000;

        *arg2 = func_003F1038(size, data, &len);
        if (*arg2 & err) {
            ret = 4;
        } else if (arg1 - 8 < len) {
            *arg2 = len;
            ret = 7;
        } else {
            *arg2 = func_003F1978(size, len, data);
            if (*arg2 & err) {
                ret = 5;
            } else {
                *arg2 = len;
            }
        }
        v = func_003F1020();
        if (v < 0 && ret == 0) {
            *arg2 = v;
            ret = 6;
        }
    } else {
        ret = 1;
    }
    if (ret != 0) {
        for (i = 0; i < arg1; i++) {
            ((u8 *)arg0)[i] = 0;
        }
    }
    return ret;
}
