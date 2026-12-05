/* Not matching yet. BYTES 37/228 (16 words differ).
 * Differing instruction offsets include 0x58, 0x5C, 0x64, 0x6C and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_L00_00598D18 nonmatching/pal/shared/func_L00_00598D18.c --diff
 */
#include "common.h"

typedef struct CallbackRecord CallbackRecord;

extern s32 D_L00_002221B4;
extern s32 D_0021DE98;
extern u32 D_L00_0023BF70;
extern void *D_L00_0023C0F0[];
extern CallbackRecord *D_L00_002222DC;
extern void func_L00_00598E00(void *);
extern void func_00449A28(CallbackRecord **, void (*)(void *), void *);

void func_L00_00598D18(s32 enabled)
{
    if (enabled == 0)
        D_L00_002221B4 = 1;
    else
        D_L00_002221B4 = 0;

    switch (D_0021DE98) {
    case 1:
    case 21:
        if (D_L00_0023BF70 - 0x12u <= 1)
            enabled = 1;
        break;
    case 2:
    case 14:
    case 22:
    case 34:
        if (D_L00_0023BF70 - 1 <= 1)
            enabled = 1;
        break;
    case 4:
    case 7:
    case 8:
    case 10:
    case 11:
    case 13:
    case 24:
    case 27:
    case 28:
    case 30:
    case 31:
    case 33:
        if (D_L00_0023BF70 <= 1)
            enabled = 1;
        break;
    case 5:
    case 25:
        if (D_L00_0023BF70 - 2 <= 1)
            enabled = 1;
        break;
    case 6:
    case 15:
    case 26:
    case 35:
        if (D_L00_0023BF70 - 3 <= 1)
            enabled = 1;
        break;
    }
    if (enabled != 0)
        func_00449A28(&D_L00_002222DC, func_L00_00598E00, D_L00_0023C0F0[0]);
}
