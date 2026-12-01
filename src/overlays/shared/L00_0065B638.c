#include "common.h"

extern void func_L00_005C87D0(s32, s32, s32);
extern s32 func_L00_005F5068(s32, s32, s32, u32, u32);
extern void func_L00_005F5268(s32, s32);
extern void func_L00_00675F78(void);
extern s32 D_004CAC00[];

// Dispatches a handler based on the current mode at offset 0x54.
void func_L00_0065B638(void) {
    switch (D_004CAC00[0x15]) {
    case 5:
        func_L00_00675F78();
        func_L00_005F5268(0, 0);
        break;
    case 3:
        func_L00_005F5068(4, 1, 10, 0, 0);
        break;
    case 1:
        func_L00_005C87D0(D_004CAC00[0x16], 0, -1);
        func_L00_005F5268(0, 0);
        break;
    case 6:
        func_L00_005F5268(0, 0);
        break;
    case 0:
    case 2:
    case 4:
        break;
    }
}
