#include "common.h"
#include "names/game.h"

extern s32 func_004983E8(s32 mode);
extern void func_004BD980(void);
extern void destination_menu_move_cursor(s32 backward);
extern void func_004BDA08(void);
extern void func_004BDD10(void);
extern void func_004BD9C0(void);

/* Handles the star map's buttons: dispatches the pressed menu button code to back, move cursor,
   confirm and close. */
void func_L00_00645760(void)
{
    s32 backward = 1;

    switch (func_004983E8(6)) {
    case 2:
        func_004BD980();
        break;
    case 5:
        backward = 0;
    case 6:
        destination_menu_move_cursor(backward);
        break;
    case 1:
        func_004BDA08();
        break;
    case 4:
        func_004BDD10();
        break;
    case 13:
        func_004BD9C0();
        break;
    }
}
