#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

extern s32 main_pad_short_view[];
#define D_1EE600 (D_1EE600_[0])

/* Empties the input history of a pad, its head at +0x18E and its count at +0x190; the main pad's when the pointer
   is null. */
void pad_clear_history(u8 *arg0) {
    u8 *p = arg0;
    if (p == 0) {
        p = (u8 *)main_pad_short_view;
    }
    *(s16 *)(p + 0x18E) = 0;
    *(s32 *)(p + 0x190) = 0;
}
