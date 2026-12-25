#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
extern char shop_menu[];
extern s32 func_004E21D8(s32, s32, void *);
extern void func_004E0858(void);
extern s32 D_00171B40[];
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void func_00497980(s32);
/* Plays a queued sound if asked, then eases the displayed bolt count toward the real one and
   writes it as text; when it arrives, stops the counting sound and clears dirty bit 4. */
void func_004D5550(void)
{
    char *p = shop_menu;
    if (*(u8 *)(p + 0x13B1)) {
        *(u8 *)(p + 0x13B1) = 0;
        *(s32 *)(p + 0x13AC) = func_004E21D8(30, 4, 0);
        func_004E0858();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(p + 0x1388), D_00171B40[0], 1)) {
        text_format_signed_number(p + 0x1378, *(s32 *)(p + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(p + 0x13B0)) {
            func_00497980(32);
            *(u8 *)(p + 0x13B0) = 0;
        }
        *(s32 *)(p + 4) &= ~4;
    }
}
