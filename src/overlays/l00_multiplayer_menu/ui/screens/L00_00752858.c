#include "common.h"

typedef void (*Fn)(u8 *);
extern s32 D_00171950[];
extern s32 D_0021DE80;
extern void func_L00_0069DCD8(s32);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
s32 D_gp_a = 0;

/* If the card type is 2, requests game state 0x10 with option 3, sets D_0021DE80 to 7 and calls
   the screen's method at vtable +0x140; always sets the word after it to 2. */
void func_L00_00752858(u8 *screen) {
    if (D_00171950[0] == 2) {
        func_L00_0069DCD8(10);
        func_0047F568(0x10, 1, 3, 0, 0);
        D_0021DE80 = 7;
        (*(Fn *)(*(u8 **)(screen + 0x58) + 0x140))(screen);
    }
    D_gp_a = 2;
}
