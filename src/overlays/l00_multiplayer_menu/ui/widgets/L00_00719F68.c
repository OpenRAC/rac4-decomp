#include "common.h"

typedef struct Type1 Type1;
struct Type1 {
    char _p0[0x58];
    void *f58;
    char _p5C[0x4];
    s32 f60;
    char _p64[0xA4];
    s32 f108;
    char _p10C[0xC];
    s32 f118;
    s32 f11C;
    s32 f120;
};

s32 func_L00_00710750();
extern s32 D_004B9A28[];

/* Constructs the menu manager: sets its vtable, clears the 41 page pointers ending at +0x104 and
   marks every pending page as none. */
void *func_L00_00719F68(Type1 *menu) {
    s32 *page_slot;
    s32 i;

    func_L00_00710750();
    menu->f58 = D_004B9A28;
    i = 0x28;
    page_slot = (void *)((u8 *)menu + 0x104);
    menu->f60 = -1;
    menu->f118 = -1;
    menu->f11C = -1;
    menu->f120 = -1;
    do {
        *page_slot = 0;
        i -= 1;
        page_slot -= 1;
    } while (i >= 0);
    menu->f108 = 0;
    return menu;
}
