#include "common.h"
#include "names/pal/game.h"
extern char D_00321B98[];
extern s32 func_004E3138(s32, s32, void *);
extern void func_004E17B8(void);
extern s32 func_004FD6C0(void);
extern s32 math_approach_fraction_int(f32, s32 *, s32, s32);
extern void text_format_signed_number(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern void func_004985F0(s32);
/* Plays a queued sound if asked, then eases the displayed points toward the unspent points and
   rewrites the counter text until it arrives. */
void func_004DB880(void)
{
    char *screen = D_00321B98;
    if (*(u8 *)(screen + 0x13BD)) {
        *(u8 *)(screen + 0x13BD) = 0;
        func_004E3138(30, 4, 0);
        func_004E17B8();
    }
    if (math_approach_fraction_int(0.1f, (s32 *)(screen + 0x1388), func_004FD6C0(), 1)) {
        text_format_signed_number(screen + 0x1378, *(s32 *)(screen + 0x1388), 0);
    } else {
        sound_stop_by_index(30, 0);
        if (*(u8 *)(screen + 0x13BC)) {
            func_004985F0(32);
            *(u8 *)(screen + 0x13BC) = 0;
        }
        *(s32 *)(screen + 4) &= ~4;
    }
}
