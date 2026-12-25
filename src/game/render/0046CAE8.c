#include "common.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
} Type1;

s32 func_00470878(s32);
void func_004E7B88(void);
extern s32 vram_alloc_ptr;
extern Type1 *D_00221404;
extern Type1 *display_list_cursor;

/* Splices the frame's object texture uploads into the display list with chain tags. */
void func_0046CAE8(void) {
    s32 *p;

    p = (s32 *)display_list_cursor++;
    ((s32 *)D_00221404)[0] = 0x20000000;
    ((s32 *)D_00221404)[1] = (s32)display_list_cursor;
    ((s32 *)D_00221404)[2] = 0;
    ((s32 *)D_00221404)[3] = 0;
    vram_alloc_ptr = func_00470878(vram_alloc_ptr);
    func_004E7B88();
    ((s32 *)display_list_cursor)[0] = 0x20000000;
    ((s32 *)display_list_cursor)[1] = (s32)(D_00221404 + 1);
    ((s32 *)display_list_cursor)[2] = 0;
    ((s32 *)display_list_cursor)[3] = 0;
    display_list_cursor++;
    p[0] = 0x20000000;
    p[1] = (s32)display_list_cursor;
    p[2] = 0;
    p[3] = 0;
}
