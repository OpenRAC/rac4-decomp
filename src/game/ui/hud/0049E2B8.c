#include "common.h"
#include "names/game.h"

extern u8 D_307074[];
extern u8 D_307220[];
extern s32 func_004983E8(s32);
extern void func_004E0858(void);
extern void func_0049E578(s32, s32);
extern void func_0049E5B0(s32, s32);
extern void func_0049E3E8(s32);
extern void index_step_previous(s32 *, s32, s32);
extern void func_00497628(s32 *, s32, s32);
extern void func_00497980(s32);

/* Handles a menu button for a message box: moves the selection between buttons or confirms or
   cancels, depending on which exits the box allows. */
void func_0049E2B8(s32 context) {
    u8 *box;

    if (context == 4) box = D_307074;
    else box = D_307220 + (context << 9);

    switch (func_004983E8(4)) {
    case 6:
    case 8:
        func_004E0858();
        func_004E0858();
        func_0049E578(context, *(s32 *)(box + 0x14));
        index_step_previous((s32 *)(box + 0x14), *(s32 *)(box + 0x10), 0);
        func_00497980(0);
        func_0049E5B0(context, *(s32 *)(box + 0x14));
        break;
    case 5:
    case 7:
        func_004E0858();
        func_004E0858();
        func_0049E578(context, *(s32 *)(box + 0x14));
        func_00497628((s32 *)(box + 0x14), *(s32 *)(box + 0x10), 0);
        func_00497980(0);
        func_0049E5B0(context, *(s32 *)(box + 0x14));
        break;
    case 2:
        *(s32 *)(box + 0x14) = 0;
        func_0049E3E8(context);
        break;
    case 1:
        if (box[0x30] == 0) func_0049E3E8(context);
        break;
    case 3:
        if (box[0x30] != 0) func_0049E3E8(context);
        break;
    case 4:
        break;
    }
}
