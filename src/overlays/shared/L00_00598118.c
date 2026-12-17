#include "common.h"

#include "pal/object_callback.h"
#include "pal/l01_callback_head.h"
extern struct PalObjectCallbackNode *D_002221DC;
extern void func_004493E8(PalObjectCallbackNode **head, PalObjectCallback callback, void *object);

extern s32 D_L00_002220B4;
extern s32 D_0021DE10;
extern u32 D_L00_0023BE70[];
extern void *D_L00_0023BFF0[];
extern void func_L00_00598200(void *);

/* Remove the object callback when requested or when the level selects the matching state. */
void func_L00_00598118(s32 enabled)
{
    if (enabled == 0) {
        D_L00_002220B4 = 1;
    } else {
        D_L00_002220B4 = 0;
    }

    switch (D_0021DE10) {
    case 1:
    case 21:
        if (D_L00_0023BE70[0] - 0x12u <= 1) {
            enabled = 1;
        }
        break;
    case 2:
    case 14:
    case 22:
    case 34:
        if (D_L00_0023BE70[0] - 1 <= 1) {
            enabled = 1;
        }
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
        if (D_L00_0023BE70[0] <= 1) {
            enabled = 1;
        }
        break;
    case 5:
    case 25:
        if (D_L00_0023BE70[0] - 2 <= 1) {
            enabled = 1;
        }
        break;
    case 6:
    case 15:
    case 26:
    case 35:
        if (D_L00_0023BE70[0] - 3 <= 1) {
            enabled = 1;
        }
        break;
    }
    if (enabled != 0) {
        func_004493E8(&D_002221DC, func_L00_00598200, D_L00_0023BFF0[0]);
    }
}
