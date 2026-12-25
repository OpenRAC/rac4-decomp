#include "common.h"
extern s32 func_004983E8(s32 mode);
extern void func_004D57B8(void);
extern void func_004D5878(void);
extern void func_004D58D0(s32 next);
extern void func_004D59E0(void);

/* Reads the menu button and runs the confirm, back, list movement or exit action of the shop
   screen. */
void func_004D5950(void)
{
    s32 direction = 0;

    switch (func_004983E8(6)) {
    case 1:
        func_004D57B8();
        break;
    case 2:
        func_004D5878();
        break;
    case 5:
        direction = 1;
    case 6:
        func_004D58D0(direction);
        break;
    case 13:
        func_004D59E0();
        break;
    }
}
