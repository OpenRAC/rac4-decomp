#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char vendor_menu[];
extern s32 func_004E21D8(s32, s32, void *);
extern void func_004E0858(void);
extern s32 D_00171B40[];
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void func_00497980(s32);
/* Moves the shown bolt count toward D_00171B40; a looping sound starts when requested and stops
   once the count arrives, after which flag bit 2 is cleared. */
void func_004C8EF8(void)
{
    char *menu = vendor_menu;
    if (*(u8 *)(menu + 0x13A9)) {
        *(u8 *)(menu + 0x13A9) = 0;
        *(s32 *)(menu + 0x13A4) = func_004E21D8(30, 4, 0);
        func_004E0858();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(menu + 0x1388), D_00171B40[0], 1)) {
        text_format_signed_number(menu + 0x1378, *(s32 *)(menu + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(menu + 0x13A8)) {
            func_00497980(32);
        }
        *(s32 *)(menu + 4) &= ~4;
    }
}
